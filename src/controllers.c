#define TEXT_SIZE 256
#define BUFFER_SIZE 2048

#include <malloc.h>
#include <stdbool.h>
#include <ctype.h>
#include "controllers.h"
#include "structures.h"
#include "string.h"

static bool is_digit(char c) {
    if (48 < c && c < 58) return true;
    return false;
}

static void trimText(char *text, size_t textSize) {
    // REMOVES ALL THE WHITE SPACES AND TABULATIONS AT THE END OF THE TEXT
    while (isspace(text[textSize - 1])) {
        strcpy(text + textSize - 1, text + textSize);
        textSize--;
    }
}

static void insert_master_structure(List *main_list) {
    // ALLOCATING MASTER STRUCTURE WITH NULL VALUES (aka initializing slotsTaken, selectors and attributes to 0)
    Master *master_structure = (Master *) calloc(1, sizeof(Master));
    // ASSIGNING IT TO THE MAIN LIST
    insert_last(main_list, master_structure, sizeof(Master));
    // CLEARING MEMORY
    free(master_structure);
}

static void css_controller(List *main_list, char *text, char comparator[]) {
    // BUFFER HOLDS THE TEXT OF A WHOLE CSS SECTION FOR PROCESSING
    static char buffer[BUFFER_SIZE];
    // SECTION_COUNTER HOLDS THE COUNT OF CREATED SECTIONS
    static int sectionCounter;


    /* LOADING */

    // SETTING A TEXT SIZE
    size_t textSize = strlen(text);
    // TRIMMING THE END OF THE TEXT
    trimText(text, textSize);
    // LOADING THE TEXT INTO THE BUFFER
    strcat(buffer, text);
    // UPDATING THE TEXT SIZE (to the text in the buffer)
    textSize = strlen(buffer);
    // CHECKING IF THE TEXT OF A WHOLE CSS SECTION IS IN THE BUFFER
    if (buffer[textSize - 1] != '}') return;

    /* LOADING FINISHED */


    // CREATING A NEW MASTER STRUCTURE (if needed)
    if (main_list->tail == NULL || sectionCounter % SECTION_ARRAY_SLOTS == 0) {
        insert_master_structure(main_list);
    } else {
        // Checking if there are empty slots for the next sections in the last master structure
        for (int i = sectionCounter % SECTION_ARRAY_SLOTS; i < SECTION_ARRAY_SLOTS; ++i) {
            if (memcmp(&((Master *) main_list->tail->data)->section_array[i], comparator, sizeof(Section)) != 0) {
                insert_master_structure(main_list);
                break;
            }
        }
    }
    // ADDING A NEW SECTION STRUCTURE
    sectionCounter++;
    ((Master *) main_list->tail->data)->slotsTaken++;
//    printf("SECTION NR %d\n", sectionCounter);



    /* TEXT PROCESSING */

    bool attributeProcessing = false;
    bool attributeProcessing_mem = false;
    // Considering global attributes
    if (buffer[0] == '{') {
        strcpy(buffer, buffer + 1);
        attributeProcessing_mem = true;
    }
    // REMOVING WHITE SPACES AND TABULATIONS
    while (isspace(buffer[0])) strcpy(buffer, buffer + 1);
    for (int i = 1; i < textSize - 1; ++i) {
        switch (buffer[i]) {
            case ',':
                if (attributeProcessing) continue;
                break;
            case '{':
                attributeProcessing = true;
                break;
            case ':':
                if (!attributeProcessing) continue;
            case ';':
            case '}':
                break;
            default:
                continue;
        }
        while (isspace(buffer[i - 1])) {
            strcpy(buffer + i - 1, buffer + i);
            i--;
        }
        while (isspace(buffer[i + 1])) strcpy(buffer + i + 1, buffer + i + 2);
    }
    attributeProcessing = attributeProcessing_mem;
//    printf("BUFFER: %s\n", buffer);

    // PARSING THE TEXT
    for (int i = 1; i < textSize; ++i) {
        // SEARCHING FOR FUNCTIONAL SIGNS AND CLASSIFYING THE TEXT AS A SELECTOR OR AN ATTRIBUTE
        // If sign is not found the loop is skipped
        // If sign is found text parsing takes places
        switch (buffer[i]) {
            case ',':
                // CHECKING IF COMMA IS A PART OF ATTRIBUTE'S VALUE
                if (attributeProcessing) continue;
                break;
            case '{':
                // Parsing the last selector
                attributeProcessing_mem = true;
                break;
            case ';':
            case '}':
                break;
            default:
                continue;
        }

        // PARSING THE FIRST ELEMENT IN THE BUFFER
        char processedText[TEXT_SIZE];
        strncpy(processedText, buffer, i);
        processedText[i] = '\0';
        // UPDATING THE BUFFER
        strcpy(buffer, buffer + i + 1);
        // UPDATING THE TEXT SIZE
        textSize = strlen(buffer);


        /* DATA MANAGEMENT */

        Node *duplicate_finder;
        bool isDuplicate = false;
        if (!attributeProcessing) {
            // SELECTOR
            // CHECKING IF IT'S A DUPLICATE
            duplicate_finder = ((Master *) main_list->tail->data)->section_array[(sectionCounter - 1) % SECTION_ARRAY_SLOTS].selectors.head;
            while (duplicate_finder != NULL) {
                if (strcmp(processedText, duplicate_finder->data) == 0) {
                    isDuplicate = true;
                    break;
                }
                duplicate_finder = duplicate_finder->next;
            }

            // ADDING A SELECTOR
            if (!isDuplicate) insert_last(&((Master *) main_list->tail->data)->section_array[(sectionCounter - 1) % SECTION_ARRAY_SLOTS].selectors, processedText, strlen(processedText) + 1);
//            printf("Selector: %s\n", processedText);
        } else {
            // ATTRIBUTE
            for (int j = 0; j < strlen(processedText); ++j) {
                if (processedText[j] != ':') continue;
                else {
                    Attribute *attribute = (Attribute *) malloc(sizeof(Attribute));
                    // ASSIGNING ATTRIBUTE'S NAME
                    attribute->name = (char *) malloc(j + 1);
                    strncpy(attribute->name, processedText, j);
                    attribute->name[j] = '\0';
                    // ASSIGNING ATTRIBUTE'S VALUE
                    attribute->value = (char *) malloc(strlen(processedText) - j);
                    strcpy(attribute->value, processedText + j + 1);
                    // CHECKING IF IT'S A DUPLICATE
                    duplicate_finder = ((Master *) main_list->tail->data)->section_array[(sectionCounter - 1) % SECTION_ARRAY_SLOTS].attributes.head;
                    while (duplicate_finder != NULL) {
                        if (strcmp(attribute->name, ((Attribute *) duplicate_finder->data)->name) == 0) {
                            ((Attribute *) duplicate_finder->data)->value = attribute->value;
                            isDuplicate = true;
                            break;
                        }
                        duplicate_finder = duplicate_finder->next;
                    }

                    // ADDING AN ATTRIBUTE
                    if (!isDuplicate) insert_last(&((Master *) main_list->tail->data)->section_array[(sectionCounter - 1) % SECTION_ARRAY_SLOTS].attributes, attribute, sizeof(Attribute));
//                    printf("Attribute_name: %s\n", attribute->name);
//                    printf("Attribute_value: %s\n", attribute->value);
                    free(attribute);
                }
            }
        }


        /* PREPARING FOR THE PROCESSING OF THE NEXT ELEMENT */

        attributeProcessing = attributeProcessing_mem;
        // CONSIDERING "}" BEING LEFT AS THE ONLY SIGN IN THE BUFFER
        if (buffer[0] == '}') {
            strcpy(buffer, "\0");
            return;
        }
        // RESETTING THE ITERATOR TO PROCESS THE NEXT ELEMENT IN THE BUFFER
        i = 0;
    }
}


static void command_controller(List *main_list, char *text, char comparator[]) {
    Node *node_ptr = main_list->head;
    size_t textSize = strlen(text);
    char elementName[TEXT_SIZE];
    int result = 0;
    // TRIMMING THE END OF THE TEXT
    trimText(text, textSize);

    // MAKING SURE COMMAND FORMAT IS CORRECT
    if (textSize > 6) {
        int commaCounter = 0;
        for (int i = 0; i < textSize; ++i) {
            if (text[i] == ',') commaCounter++;
        }
        if (commaCounter > 2) return;
    }

    // COMMANDS OF TYPE i
    if (is_digit(text[0])) {
        // ASSIGNING SECTION NUMBER
        int elementNumber = strtol(text, NULL, 10);
        // ASSIGNING NODE_PTR TO THE CORRECT MASTER STRUCTURE
        while (elementNumber > ((Master *) node_ptr->data)->slotsTaken) {
            elementNumber -= ((Master *) node_ptr->data)->slotsTaken;
            node_ptr = node_ptr->next;
            // Considering that structure doesn't exist
            if (node_ptr == NULL) return;
        }

        // SEARCHING FOR A COMMA
        for (int i = 0; i < textSize; ++i) {
            if (text[i] != ',') continue;

            // COMMANDS OF TYPE "i,S,."
            if (text[i + 1] == 'S') {
                // ASSIGNING NODE_PTR TO THE CORRECT SECTION
                for (int j = 0; j < SECTION_ARRAY_SLOTS; ++j) {
                    if (memcmp(&((Master *) node_ptr->data)->section_array[j], comparator, sizeof(Section)) == 0) continue;
                    elementNumber--;
                    if (elementNumber == 0) {
                        node_ptr = ((Master *) node_ptr->data)->section_array[j].selectors.head;
                        break;
                    }
                }

                if (text[i + 3] == '?') {
                    // "i,S,?" COMMAND
                    // COUNTING SELECTORS
                    while (node_ptr != NULL) {
                        node_ptr = node_ptr->next;
                        result++;
                    }
                    printf("%s == %d\n", text, result);
                    return;
                }
                else if (text[i + 2] == ',' && is_digit(text[i + 3])) {
                    // "i,S,j" COMMAND
                    // ASSIGNING SELECTOR NUMBER
                    elementNumber = strtol(text + i + 3, NULL, 10);
                    // Considering that there are no selectors in this section
                    if (node_ptr == NULL) return;
                    // ASSIGNING NODE_PTR TO THE CORRECT SELECTOR
                    while (elementNumber > 1) {
                        node_ptr = node_ptr->next;
                        // Considering that selector doesn't exist
                        if (node_ptr == NULL) return;
                        elementNumber--;
                    }
                    printf("%s == %s\n", text, (char *) node_ptr->data);
                    return;
                }
            }

            // COMMANDS OF TYPE "i,A,."
            else if (text[i + 1] == 'A') {
                // ASSIGNING NODE_PTR TO THE CORRECT SECTION
                for (int j = 0; j < SECTION_ARRAY_SLOTS; ++j) {
                    if (memcmp(&((Master *) node_ptr->data)->section_array[j], comparator, sizeof(Section)) == 0) continue;
                    elementNumber--;
                    if (elementNumber == 0) {
                        node_ptr = ((Master *) node_ptr->data)->section_array[j].attributes.head;
                        break;
                    }
                }

                if (text[i + 3] == '?') {
                    // "i,A,?" COMMAND
                    // COUNTING ATTRIBUTES
                    while (node_ptr != NULL) {
                        node_ptr = node_ptr->next;
                        result++;
                    }
                    printf("%s == %d\n", text, result);
                    return;
                }
                else if (text[i + 2] == ',') {
                    // "i,A,n" COMMAND
                    // ASSIGNING ATTRIBUTE'S NAME
                    strcpy(elementName, text + i + 3);
                    // SEARCHING FOR THE ATTRIBUTE
                    while (strcmp(elementName, ((Attribute *) node_ptr->data)->name) != 0) {
                        node_ptr = node_ptr->next;
                        // Considering that attribute doesn't exist
                        if (node_ptr == NULL) return;
                    }
                    printf("%s == %s\n", text, ((Attribute *) node_ptr->data)->value);
                    return;
                }
            }

            // COMMANDS OF TYPE "i,D,."
            else if (text[i + 1] == 'D') {
                // KEEPING THE MASTER STRUCTURE NODE
                Node *master_ptr = node_ptr;
                Section *section_ptr = NULL;
                // ASSIGNING SECTION_PTR TO THE CORRECT SECTION
                for (int j = 0; section_ptr == NULL; ++j) {
                    if (memcmp(&((Master *) node_ptr->data)->section_array[j], comparator, sizeof(Section)) == 0) continue;
                    elementNumber--;
                    if (elementNumber == 0) {
                        section_ptr = &((Master *) node_ptr->data)->section_array[j];
                        break;
                    }
                }

                if (text[i + 3] == '*') {
                    // "i,D,*" COMMAND
                    // DELETING THE SECTION
                    memset(section_ptr, 0, sizeof(Section));
                    // UPDATING INFO ABOUT SLOTS TAKEN (in a given master_structure)
                    ((Master *) master_ptr->data)->slotsTaken--;
                    printf("%s == deleted\n", text);
                }
                else if (text[i + 2] == ',') {
                    // "i,D,n" COMMAND
                    // ASSIGNING ATTRIBUTES LIST
                    List *attributes_list = &(section_ptr->attributes);
                    // ASSIGNING ATTRIBUTE'S NAME
                    strcpy(elementName, text + i + 3);
                    // SEARCHING FOR THE ATTRIBUTE
                    node_ptr = section_ptr->attributes.head;
                    while (strcmp(elementName, ((Attribute *) node_ptr->data)->name) != 0) {
                        node_ptr = node_ptr->next;
                        // Considering that attribute doesn't exist
                        if (node_ptr == NULL) return;
                    }
                    // DELETING THE ATTRIBUTE
                    remove_element(node_ptr, attributes_list);
                    // CHECKING IF THERE ARE NO MORE ATTRIBUTES IN THE SECTION
                    if (attributes_list->head == NULL) {
                        ((Master *) master_ptr->data)->slotsTaken--;
                        // DELETING THE SECTION
                        memset(section_ptr, 0, sizeof(Section));
                    }
                    printf("%s == deleted\n", text);
                }

                // CHECKING IF THE SECTION_ARRAY IS EMPTY
                if (((Master *) master_ptr->data)->slotsTaken == 0) {
                    // DELETING THE MASTER STRUCTURE
                    remove_element(master_ptr, main_list);
                    return;
                }
            }
        }
    }
    else if (text[0] == '?') {
        // "?" COMMAND
        // COUNTING SECTIONS
        while (node_ptr != NULL) {
            result += ((Master *) node_ptr->data)->slotsTaken;
            node_ptr = node_ptr->next;
        }
        printf("? == %d\n", result);
        return;
    }
    else if (text[textSize - 1] == '?') {
        // COMMANDS OF TYPE "n/z,.,?"
        // ASSIGNING ATTRIBUTE'S NAME
        strncpy(elementName, text, textSize - 4);
        elementName[textSize - 4] = '\0';
        // KEEPING THE MASTER STRUCTURE NODE
        Node *master_ptr = node_ptr;
        // ITERATING THROUGH MASTER STRUCTURES
        while (master_ptr != NULL) {
            // ITERATING THROUGH SECTIONS
            for (int i = 0; i < SECTION_ARRAY_SLOTS; ++i) {
                if (memcmp(&((Master *) master_ptr->data)->section_array[i], comparator, sizeof(Section)) == 0) continue;

                if (text[textSize - 3] == 'S') {
                    // "z,S,?" COMMAND
                    // ASSIGNING NODE_PTR TO THE THE FIRST SELECTOR IN THE SECTION
                    node_ptr = ((Master *) master_ptr->data)->section_array[i].selectors.head;
                    // COUNTING SELECTORS
                    while (node_ptr != NULL) {
                        if (strcmp(node_ptr->data, elementName) == 0) result++;
                        node_ptr = node_ptr->next;
                    }
                }
                else if (text[textSize - 3] == 'A') {
                    // "n,A,?" COMMAND
                    // ASSIGNING NODE_PTR TO THE THE FIRST ATTRIBUTE IN THE SECTION
                    node_ptr = ((Master *) master_ptr->data)->section_array[i].attributes.head;
                    // COUNTING ATTRIBUTES
                    while (node_ptr != NULL) {
                        if (strcmp(((Attribute *) node_ptr->data)->name, elementName) == 0) result++;
                        node_ptr = node_ptr->next;
                    }
                }
            }
            master_ptr = master_ptr->next;
        }
        printf("%s == %d\n", text, result);
        return;
    } else if (node_ptr != NULL) {
        // "z,E,n" COMMAND
        char selectorName[TEXT_SIZE];
        for (int i = 1; i < textSize - 2; ++i) {
            if (text[i] == ',' && text[i + 1] == 'E') {
                // ASSIGNING SELECTOR'S NAME
                strncpy(selectorName, text, i);
                selectorName[i] = '\0';
                // ASSIGNING ATTRIBUTE'S NAME
                strcpy(elementName, text + i + 3);
                // KEEPING THE MASTER STRUCTURE NODE
                Node *master_ptr = main_list->tail;
                // ITERATING THROUGH MASTER STRUCTURES
                while (master_ptr != NULL) {
                    // ITERATING THROUGH SECTIONS
                    for (int j = SECTION_ARRAY_SLOTS - 1; j > -1; --j) {
                        if (memcmp(&((Master *) master_ptr->data)->section_array[j], comparator, sizeof(Section)) == 0) continue;

                        // ASSIGNING NODE_PTR TO THE FIRST SELECTOR IN THE SECTION
                        node_ptr = ((Master *) master_ptr->data)->section_array[j].selectors.head;
                        // ITERATING THROUGH SELECTORS
                        while (node_ptr != NULL) {
                            if (strcmp(node_ptr->data, selectorName) == 0) {
                                // ASSIGNING NODE_PTR TO THE FIRST ATTRIBUTE IN THE SECTION
                                node_ptr = ((Master *) master_ptr->data)->section_array[j].attributes.head;
                                // ITERATING THROUGH ATTRIBUTES
                                while (node_ptr != NULL) {
                                    if (strcmp(((Attribute *) node_ptr->data)->name, elementName) == 0) {
                                        printf("%s == %s\n", text, ((Attribute *) node_ptr->data)->value);
                                        return;
                                    }
                                    node_ptr = node_ptr->next;
                                }
                                // NO MATCHING ATTRIBUTE
                                return;
                            }
                            node_ptr = node_ptr->next;
                        }
                    }
                    master_ptr = master_ptr->prev;
                }
            }
        }
    }
}

void main_controller(List *main_list) {
    char text[TEXT_SIZE];
    bool css_section = true;
    // Comparator is used to check if a section is empty
    char comparator[sizeof(Section)] = {0};
    // READING THE DATA UNTIL THE END OF FILE
    while (fgets(text, TEXT_SIZE, stdin)) {
        // IGNORING EMPTY LINES
        if (text[0] == '\n') continue;
        // REMOVING NEWLINES
        if (text[strlen(text) - 1] == '\n') text[strlen(text) - 1] = '\0';
        // CSS SECTION START
        if (strcmp(text, "****") == 0) css_section = true;
            // COMMANDS SECTION START
        else if (strcmp(text, "????") == 0) css_section = false;
            // CSS SECTION
        else if (css_section) css_controller(main_list, text, comparator);
            // COMMANDS SECTION
        else command_controller(main_list, text, comparator);
    }
}
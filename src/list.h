#ifndef AISD_CSSPROCESSOR_LIST_H
#define AISD_CSSPROCESSOR_LIST_H

#include <stdio.h>

typedef struct Node
{
    void *data;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List
{
    Node *head;
    Node *tail;
} List;

void insert_last(List *list, void *data_src, size_t dataSize);

void remove_element(Node *node, List *list);

#endif //AISD_CSSPROCESSOR_LIST_H
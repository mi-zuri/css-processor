#ifndef AISD_CSSPROCESSOR_STRUCTURES_H
#define AISD_CSSPROCESSOR_STRUCTURES_H

#define SECTION_ARRAY_SLOTS 8

#include "list.h"

typedef struct Attribute
{
    char *name;
    char *value;
} Attribute;

typedef struct Section
{
    List selectors;
    List attributes;
} Section;

typedef struct Master
{
    int slotsTaken;
    Section section_array[SECTION_ARRAY_SLOTS];
} Master;

#endif //AISD_CSSPROCESSOR_STRUCTURES_H
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include <stdlib.h>
#include <string.h>

#include "room.h"


struct item* create_item(char* name, char* description, unsigned int properties){
    if (!name||!description||strlen(name)<1||strlen(description)<1) return NULL;

    struct item* new_item = calloc(1,sizeof(struct item));
    new_item->name = malloc(strlen(name) + 1);
    new_item->description = malloc(strlen(description) + 1);

    if (!new_item->name || !new_item->description) {
         free(new_item->name);
         free(new_item->description);
         free(new_item);
         return NULL;
   }

    strcpy(new_item->name, name);
    strcpy(new_item->description, description);
    new_item->properties = properties;
    return new_item;
}



struct item* destroy_item(struct item* item) {
    if (item){
        free(item->name);
        free(item->description);
        free(item);}
   return NULL;

}

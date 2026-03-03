#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "container.h"


struct container* create_container(struct container* first, enum container_type type, void* entry){
     if (entry == NULL || (first != NULL && first->type != type)) {
        return NULL;
    }
    
    struct container *new_container = calloc(1, sizeof(struct container));

    // if(first!=NULL){
    
    //     while(first->next!=NULL){
    //         first=first->next;
    //     }
    
    //     first->next=new_container;
    // }

    new_container->type = type;

    if (type == ROOM) {
        new_container->room = entry;
    } else if (type == ITEM) {
        new_container->item = entry;
    } else if (type == COMMAND) {
        new_container->command = entry;
    } else if (type == TEXT) {
        new_container->text = entry;
    }
    if (!first) {
        first = new_container;
        return first;  // перший елемент
    } else {
        struct container* curr = first;
        while (curr->next) curr = curr->next;
        curr->next = new_container;
    }
    return new_container;
}





struct container* destroy_containers(struct container* first){
     while (first!=NULL){
          struct container* next_cont = first->next;
          if (first->type==COMMAND){
               first->command = destroy_command(first->command);
          }
          if (first->type==ROOM){
               first->room = destroy_room(first->room);
          }
          if (first->type==TEXT){
               free(first->text);
          }
          if (first->type==ITEM){
               first->item = destroy_item(first->item);
          }
          free(first);
          first =next_cont;
          }
     return NULL;
}


void* get_from_container_by_name(struct container *first, const char *name) {
    if (!name||!first) return NULL;
    while (first != NULL) {
        if (first->type == COMMAND && first->command && first->command->name) {
            if (strcmp(first->command->name, name) == 0) {
                return first->command; // знайшли
            }
        }
        if (first->type == ROOM && first->room && first->room->name) {
            if (strcmp(first->room->name, name) == 0) {
                return first->room; // знайшли
            }
        }
        if (first->type == ITEM && first->item && first->item->name) {
            if (strcmp(first->item->name, name) == 0) {
                return first->item; // знайшли
            }
        }
        if (first->type == TEXT) {
            if (strcmp(first->text, name) == 0) {
                return first->text; // знайшли
            }
        }
        first = first->next;
    }
    printf("Was not found\n");
    return NULL; 
}




struct container* remove_container(struct container *first, void *entry){
     if (!first) return NULL;
     struct container* prevs = NULL;
     struct container* curr = first;
     while (curr!=NULL){
          if (curr->room==entry||curr->command==entry||curr->item==entry||curr->text==entry){
               if (prevs==NULL){
                    first = curr->next;
               }
               else{
                    prevs->next = curr->next;}
               free(curr);
               return first;
          }
          prevs = curr;
          curr = curr->next;
     }
     return first;
}



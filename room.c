#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "room.h"


struct room* create_room(char *name, char *description){
     if (!name||!description||*name=='\0'||*description=='\0') return NULL;
     struct room *new_r = calloc(1,sizeof(struct room));
     new_r->name = malloc(strlen(name) + 1);
     new_r->description = malloc(strlen(description) + 1);

     if (!new_r->name || !new_r->description) {
        free(new_r->name);
        free(new_r->description);
        free(new_r);
        return NULL;
     }

     strcpy(new_r->name, name);
     strcpy(new_r->description, description);
     new_r->north = NULL;
     new_r->south = NULL;
     new_r->east = NULL;
     new_r->west = NULL;

     new_r->items = NULL;


     return new_r;

}



void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west){
     if(!room) return;
     room->north = north;
     room->west = west;
     room->east = east;
     room->south = south;
}

void show_room(const struct room* room){
     // if(!room) return;
     // printf("%s", room->description);
     // printf("Mozne vychody z miestnosti:\n   %s\n %s\n %s\n %s\n",(const char*)room->north,(const char*)room->south,(const char*)room->east,(const char*)room->west);
     // printf("Vidis: %s\n",(const char*) room->items);
         if (!room) return;

    printf("%s\n", room->description);
    printf("Mozne vychody z miestnosti:\n");

    printf("   %s\n", room->north ? room->north->name : "(ziadny vychod)");
    printf(" %s\n", room->south ? room->south->name : "(ziadny vychod)");
    printf(" %s\n", room->east  ? room->east->name  : "(ziadny vychod)");
    printf(" %s\n", room->west  ? room->west->name  : "(ziadny vychod)");

    // Predmety v miestnosti
    printf("Vidis:\n");
    struct container* c = room->items;
    int found = 0;
    while (c) {
        if (c->type == ITEM && c->item) {
            printf(" - %s: %s\n", c->item->name, c->item->description);
            found = 1;
        }
        c = c->next;
    }

    if (!found) {
        printf(" (nic)\n");
    }
}


struct room* destroy_room(struct room* room){
     if (!room) return NULL;
     if (room->items) destroy_containers(room->items);
     free(room->description);
     free(room->name);
     free(room);
     return NULL;
}


void add_item_to_room(struct room* room, struct item* item){
     if (!room||!item) return;
     room->items = create_container(room->items,ITEM,item);
}



struct item* get_item_from_room(const struct room* room, const char* name){
     if (!room||!name) return NULL;
     struct container* items = room->items;
     while(items){
          if (items->type == ITEM && items->item && items->item->name) {
               printf("[get_item_from_room] Porovnávam '%s' s '%s'\n", items->item->name, name);
               if (strcasecmp(items->item->name, name) == 0) {
                    printf("[get_item_from_room] Predmet nájdený.\n");
                    return items->item;
               }
          }
          items = items->next;
     }
     return NULL;
}


void delete_item_from_room(struct room* room, struct item* item){
     if (room!=NULL&&item!=NULL){
          room->items = remove_container(room->items, item);
     }
}

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "backpack.h"


struct backpack* create_backpack(const int capacity){
     struct backpack* new_bp = calloc(1, sizeof(struct backpack));
     new_bp->capacity = capacity;
     return new_bp;
}


struct backpack* destroy_backpack(struct backpack* backpack){
     if(!backpack) return NULL;
     free(backpack);
     return NULL;
}

bool add_item_to_backpack(struct backpack* backpack, struct item* item){
     if (!backpack||!item) return false;
     if (backpack->capacity==backpack->size||backpack->capacity<=0||!(item->properties&MOVABLE)){
          return false;
     }
     struct container* new = create_container(backpack->items, ITEM, item);
     if(!backpack->items){
          backpack->items = new;
     }
     backpack->size+=1;
          return true;
}

void delete_item_from_backpack(struct backpack* backpack, struct item* item){
     if (!backpack||!item) return;
     backpack->items = remove_container(backpack->items, item);
     backpack->size-=1;


}

struct item* get_item_from_backpack(const struct backpack* backpack, char* name){
     if (!backpack||!name||strlen(name)<1)return NULL;
     return get_from_container_by_name(backpack->items, name);

}

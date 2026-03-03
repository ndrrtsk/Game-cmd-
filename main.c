#include "container.h"
#include "stdio.h"
#include "room.h"
#include "item.h"
#include "world.h"
#include "backpack.h"
#include "command.h"
#include "parser.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "game.h"
#include <assert.h>

int main(){
    struct backpack* create_backpack(const int capacity);
    
    struct backpack* destroy_backpack(struct backpack* backpack);
    
    bool add_item_to_backpack(struct backpack* backpack, struct item* item);
    
    void delete_item_from_backpack(struct backpack* backpack, struct item* item);
    
    struct item* get_item_from_backpack(const struct backpack* backpack, char* name);

    struct command* create_command(char* name, char* description, char* pattern, size_t nmatch);

    struct command* destroy_command(struct command* command);

    struct container* create_container(struct container* first, enum container_type type, void* entry);

    struct container* destroy_containers(struct container* first);

    void* get_from_container_by_name(struct container *first, const char *name);

    struct container* remove_container(struct container *first, void *entry);

    void play_game(struct game* game);

    struct game* create_game();

    struct game* destroy_game(struct game* game);

    void execute_command(struct game* game, struct command* command);

    struct item* create_item(char* name, char* description, unsigned int properties);

    struct item* destroy_item(struct item* item);

    struct parser* create_parser();

    struct parser* destroy_parser(struct parser* parser);

    struct command* parse_input(struct parser* parser, char* input);

    struct room* create_room(char *name, char *description);

    struct room* destroy_room(struct room* room);

    void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west);

    void show_room(const struct room* room);

    void delete_item_from_room(struct room* room, struct item* item);

    void add_item_to_room(struct room* room, struct item* item);

    struct item* get_item_from_room(const struct room* room, const char* name);

    struct container* create_world();

    struct container* add_room_to_world(struct container* world, struct room* room);

    struct container* destroy_world(struct container* world);

    struct room* get_room(struct container* world, char* name);

    struct room *home = create_room("start", "Nachadzas sa v chyzi svarneho suhaja. Na vychode sa nachadzaju dvere veduce z chyze von.");


    set_exits_from_room(home, NULL, NULL, NULL, NULL);

    struct item *key = create_item("ZLATY KLUC",
                                   "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB",
                                   MOVABLE);

    add_item_to_room(home, key);
    delete_item_from_room(home, key);
    destroy_item(key);
    home = destroy_room(home);
    return 0;
    // int count_containers(const struct container* first) {
    //     int count = 0;
    //     while (first != NULL) {
    //         count++;
    //         first = first->next;
    //     }
    //     return count;
    // }

    // struct backpack* backpack = create_backpack(3);
    // struct item* item1 = create_item("OKNO", "Ked nic aspon sem vpustis cerstvy vzduch.", MOVABLE | USABLE | EXAMINABLE);
    // add_item_to_backpack(backpack, item1);
    // struct item* item2 = create_item("KLUC", "Touto vecou sa odomykaju ine veci.", MOVABLE | USABLE | EXAMINABLE);
    // add_item_to_backpack(backpack, item2);
    // struct item* item3 = create_item("SOCHA", "Vyobrazenie Bieleho plamena, ktory tancuje na mohylach svojich nepriatelov.", MOVABLE);
    // add_item_to_backpack(backpack, item3);
    // printf("%d\n", count_containers(backpack->items));
    // struct item* backpack_item2 = get_item_from_backpack(backpack, item2->name);
    // struct item* backpack_item3 = get_item_from_backpack(backpack, item3->name);
    // struct item* backpack_item1 = get_item_from_backpack(backpack, item1->name);
    // printf("%s\n", backpack_item2->name);
    // printf("%s\n", backpack_item3->name);
    // printf("%s\n", backpack_item1->name);



    // struct backpack* backpack = create_backpack(7);
    // struct item* item = create_item("NARADIE", "Mozno by sa s tym dalo nieco opravit.", MOVABLE | USABLE);
    // add_item_to_backpack(backpack, item);
    // struct item* backpack_item = get_item_from_backpack(backpack, item->name);
    // assert (backpack_item != NULL);
    // printf("%s", backpack_item->name);
    // struct container* world = create_world();
    // int count_items_in_world(struct container* world) {
    //     int count = 0;
    //     while (world) {
    //         if (world->type == ROOM) {
    //             struct room* room = world->room;
    //             struct container* item = room->items;
    //             while (item) {
    //                 if (item->type == ITEM) {
    //                     count++;
    //                 }
    //                 item = item->next;
    //             }
    //         }
    //         world = world->next;
    //     }
    //     return count;
    // }
    // printf("%d", count_items_in_world(world));
    // struct command* entry = create_command("ROZHLIADNI SA", "Zobrazi opis miestnosti.", NULL, 0);
    // struct container* first = create_container(NULL, COMMAND, entry);
    // printf("%s\n", first->text);
    // struct command* result_command = get_from_container_by_name(first, "ROZHLIADNI SA");
    // if(!result_command) printf("pica");
    // else{
    // printf("%s", result_command->description);
    // }
    
    // printf("=== Dobrodružná hra: Tajomstvo starovekého sveta ===\n");


    // struct container* world = create_world();

    // struct parser* parser = create_parser(); 

    // struct game* game = create_game(world, parser);

    // play_game(game);

    // destroy_game(game);

    // return 0;
}

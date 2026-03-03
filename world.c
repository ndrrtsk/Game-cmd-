#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "item.h"
#include "world.h"

struct container* create_world(){
    struct room* entrance_hall     = create_room("Vstupna hala", "Velka vstupna hala s vysokymi stropmi a majestatnymi dverami.");
    struct room* crystal_garden    = create_room("Kriztialova zahrada", "Zahrada plna ligotavych kriztialov a tajuplnych svetiel.");
    struct room* royal_library     = create_room("Kralovska kniznica", "Obrovska kniznica s nekonecnymi regalami plnymi knih.");
    struct room* shadow_corridor   = create_room("Chodba tienov", "Temna chodba, kde sa tiene pohybuju vlastnym zivotom.");
    struct room* hidden_laboratory = create_room("Skryte laboratorium", "Stara miestnost plna podivnych elixirov a zariadeni.");
    struct room* ancient_temple    = create_room("Staroveky chram", "Chram zasvateny davno zabudnutym bozstvam.");
    struct room* frozen_cave       = create_room("Zamrznuta jaskyna", "Chladna jaskyna plna ladovych stlpcov.");
    struct room* royal_throne      = create_room("Kralovsky tron", "Velka sala s kralovskym tronom obklopenym kvetinami.");
    struct room* underground_lake  = create_room("Podzemne jazero", "Temne jazero pod zemou, kde sa voda ani nepohne.");
    struct room* haunted_attic     = create_room("Strasidlo podkrovie", "Stare podkrovie plne zaprasenych predmetov.");
    struct room* windy_tower       = create_room("Veterny vez", "Vysoka vez, kde neustale fuka silny vietor.");
    struct room* sunken_ship       = create_room("Potopena lod", "Stara lod potopena na dne mora.");
    struct room* golden_vault      = create_room("Zlata pokladnica", "Miestnost plna zlata, drahokamov a pokladov.");
    struct room* misty_valley      = create_room("Hmlista dolina", "Dolina zahalena hustou hmlou, kde sa tazko orientuje.");
    struct room* forgotten_shrine  = create_room("Zabudnuta svatyna", "Mala svatyna schovana v hlbokom lese.");
    struct room* broken_bridge     = create_room("Zniceny most", "Stary kamenovy most, ktory sa rozpadol na dve casti.");

    // Додати предмети
    add_item_to_room(crystal_garden, create_item("Strieborny kluc", "Maly strieborny kluc lesknuci sa na slnku.", 1));
    add_item_to_room(royal_library, create_item("Starodavna kniha", "Hruba kniha so starobylou vazbou.", 8));
    add_item_to_room(hidden_laboratory, create_item("Kuzelny elixir", "Flaska naplnena svetielkujucou tekutinou.", 2));
    add_item_to_room(ancient_temple, create_item("Zlaty amulet", "Ziarivy amulet pokryty starymi runami.", 0));
    add_item_to_room(haunted_attic, create_item("Hrdzavy mec", "Stary mec pokryty hrdzou a prachom.", 1));

    // Встановлення зв'язків (приклад карти)
    entrance_hall->north = crystal_garden;
    crystal_garden->south = entrance_hall;

    crystal_garden->east = royal_library;
    royal_library->west = crystal_garden;

    entrance_hall->west = shadow_corridor;
    shadow_corridor->east = entrance_hall;

    shadow_corridor->south = hidden_laboratory;
    hidden_laboratory->north = shadow_corridor;

    hidden_laboratory->south = ancient_temple;
    ancient_temple->north = hidden_laboratory;

    ancient_temple->south = frozen_cave;
    frozen_cave->north = ancient_temple;

    // решта можна зʼєднати як тобі зручно

    // Створення світу
    struct container* world = NULL;
    struct container* tmp;
    tmp = create_container(world, ROOM, entrance_hall);
    if(world==NULL) world = tmp;
    tmp  = create_container(world, ROOM, crystal_garden);
    if(world==NULL) world = tmp;
    tmp =create_container(world, ROOM, royal_library);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, shadow_corridor);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, hidden_laboratory);
    if(world==NULL) world = tmp;
    tmp =create_container(world, ROOM, ancient_temple);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, frozen_cave);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, royal_throne);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, underground_lake);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, haunted_attic);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, windy_tower);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, sunken_ship);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, golden_vault);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, misty_valley);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, forgotten_shrine);
    if(world==NULL) world = tmp;
    tmp = create_container(world, ROOM, broken_bridge);
    if(world==NULL) world = tmp;
    return world;
}



struct container* destroy_world(struct container* world){
     if(world){
          return destroy_containers(world);
     }
     return NULL;
}



struct container* add_room_to_world(struct container* world, struct room* room){
     if (!room) return NULL;
     if(!world) return create_container(NULL, ROOM, room);
     if (get_room(world, room->name)==0){
          return create_container(world, ROOM, room);
     }
     return NULL;
}


struct room* get_room(struct container* world, char* name){
     if (!world||!name) return NULL;
     struct container* rooms = world;
     while(rooms){
          if (rooms->type==ROOM){
               if(strcmp(rooms->room->name, name)==0){
                    return rooms->room;
               }
          }
          rooms = rooms->next;
     }
     return NULL;
}

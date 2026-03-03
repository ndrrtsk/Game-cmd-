#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "world.h"
#include "game.h"

#define MAX_INPUT_LEN 128

void play_game(struct game* game) {
    if (!game || !game->parser) {
        printf("Гра не ініціалізована.\n");
        return;
    }

    game->state = 1;
    char input[128];

    printf("Ласкаво просимо до гри! Введіть команду.\n");

    while (game->state) {
        printf("\n> ");
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Помилка введення. Завершую гру.\n");
            break;
        }

        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') input[len - 1] = '\0';

        struct command* cmd = parse_input(game->parser, input);
        if (!cmd) {
            printf("Невідома команда: '%s'\n", input);
            continue;
        }

        execute_command(game, cmd);
        destroy_command(cmd);
    }

    printf("Дякуємо за гру!\n");
    // if(!game)return;
}




struct game* create_game(){
     struct game* new_game = calloc(1,sizeof(struct game));
     new_game->state = PLAYING;
     new_game->parser = create_parser();
     new_game->world = create_world();
     new_game->current_room = new_game->world->room;
     new_game->backpack = create_backpack(10);
     return new_game;

}


struct game* destroy_game(struct game* game){
     destroy_parser(game->parser);
     destroy_world(game->world);
     destroy_backpack(game->backpack);
     free(game);
     return NULL;
}

void execute_command(struct game* game, struct command* command){
    if (!game || !command || !command->name) {
        printf("Neplatné údaje pre vykonanie príkazu.\n");
        return;
    }

    char* cmd = command->name;

    if (strcmp(cmd, "KONIEC") == 0) {
        game->state = 0;
        // destroy_game(game)
        printf("Hra bola ukončená.\n");
    }

    else if (strcmp(cmd, "ROZHLIADNI SA") == 0) {
        show_room(game->current_room);
    }

    else if (strcmp(cmd, "INVENTAR") == 0) {
        struct container* c = game->backpack->items;
        int found = 0;

        while (c) {
            if (c->type == ITEM && c->item) {
                printf(" - %s\n", c->item->name);
                found = 1;
            }
            c = c->next;
        }

        if (!found) {
            printf("Tvoj batoh je prázdny.\n");
        }
    }

    else if (strcmp(cmd, "VEZMI") == 0) {
        if (command->nmatch < 2 || !command->groups[1]) {
            printf("Čo chceš zobrať?\n");
        } else {
            struct item* it = get_item_from_room(game->current_room, command->groups[1]);
            if (!it) {
                printf("V miestnosti sa taký predmet nenachádza.\n");
            } else {
                add_item_to_backpack(game->backpack, it);
                delete_item_from_room(game->current_room, it);
                printf("Predmet '%s' bol pridaný do batohu.\n", it->name);
            }
        }
    }

    else if (strcmp(cmd, "POLOZ") == 0) {
        if (command->nmatch < 2 || !command->groups[1]) {
            printf("Čo chceš položiť?\n");
        } else {
            struct item* it = get_item_from_backpack(game->backpack, command->groups[1]);
            if (!it) {
                printf("Nemáš taký predmet v batohu.\n");
            } else {
                add_item_to_room(game->current_room, it);
                delete_item_from_backpack(game->backpack, it);
                printf("Predmet '%s' bol položený do miestnosti.\n", it->name);
            }
        }
    }

        else if (strcmp(cmd, "SEVER") == 0) {
        if (game->current_room->north) {
            game->current_room = game->current_room->north;
            printf("Presunul si sa na sever.\n");
            show_room(game->current_room);
        } else {
            printf("Na severe nie je žiaden východ.\n");
        }
    }

    else if (strcmp(cmd, "JUH") == 0) {
        if (game->current_room->south) {
            game->current_room = game->current_room->south;
            printf("Presunul si sa na juh.\n");
            show_room(game->current_room);
        } else {
            printf("Na juh nie je žiaden východ.\n");
        }
    }

    else if (strcmp(cmd, "VYCHOD") == 0) {
        if (game->current_room->east) {
            game->current_room = game->current_room->east;
            printf("Presunul si sa na východ.\n");
            show_room(game->current_room);
        } else {
            printf("Na východ nie je žiaden východ.\n");
        }
    }

    else if (strcmp(cmd, "ZAPAD") == 0) {
        if (game->current_room->west) {
            game->current_room = game->current_room->west;
            printf("Presunul si sa na západ.\n");
            show_room(game->current_room);
        } else {
            printf("Na západ nie je žiaden východ.\n");
        }
    }
    else if (strcmp(cmd, "PRIKAZY") == 0) {
        printf("Dostupné príkazy:\n");
        printf(" - ROZHLIADNI SA       ... opíše miestnosť\n");
        printf(" - SEVER / JUH / VYCHOD / ZAPAD ... pohyb hráča\n");
        printf(" - VEZMI <názov>        ... zober predmet z miestnosti\n");
        printf(" - POLOZ <názov>        ... polož predmet z batohu\n");
        printf(" - INVENTAR             ... zobrazí batoh\n");
        printf(" - KONIEC               ... ukončí hru\n");
        printf(" - POMOC                ... zobrazí tento zoznam\n");
    }
    else if (strcmp(cmd, "VERZIA") == 0) {
    printf("Dobrodružná hra v1.0\nAutor: Tvoje Meno (andrii.rytskyi@email.sk)\n");
    }
    else if (strcmp(cmd, "RESTART") == 0) {
    game->state = RESTART;
    printf("Hra sa reštartuje...\n");
    }
    else if (strcmp(cmd, "O HRE") == 0) {
    printf("Kde bolo, tam bolo... v starovekom chráme sa ukrýva tajomstvo, ktoré čaká na objavenie.\n");
    }
    else if (strcmp(cmd, "POUZI") == 0) {
        if (command->nmatch < 2 || !command->groups[1]) {
            printf("Neviem, čo chceš použiť.\n");
        } else {
            struct item* it = get_item_from_backpack(game->backpack, command->groups[1]);
            if (!it) it = get_item_from_room(game->current_room, command->groups[1]);

            if (!it) {
                printf("Taký predmet sa nenachádza v batohu ani miestnosti.\n");
            } else {
                printf("Použil si predmet '%s'.\n", it->name);
                // tu môžeš pridať efekt použitia
            }
        }
    }
    else if (strcmp(cmd, "PRESKUMAJ") == 0) {
        if (command->nmatch < 2 || !command->groups[1]) {
            printf("Neviem, čo chceš preskúmať.\n");
        } else {
            struct item* it = get_item_from_backpack(game->backpack, command->groups[1]);
            if (!it) it = get_item_from_room(game->current_room, command->groups[1]);

            if (!it) {
                printf("Taký predmet sa nenachádza v batohu ani miestnosti.\n");
            } else {
                printf("Preskúmal si predmet '%s': %s\n", it->name, it->description);
            }
        }
    }
    else if (strcmp(cmd, "NAHRAJ") == 0) {
    printf("Načítanie pozície zatiaľ nie je implementované.\n");
    }

    else if (strcmp(cmd, "ULOZ") == 0) {
        printf("Ukladanie pozície zatiaľ nie je implementované.\n");
    }
    else {
        printf("Neznámy príkaz: %s\n", cmd);
    }
    // if(!game||!command)return;
}


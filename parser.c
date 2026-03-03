#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include <regex.h>


#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "parser.h"

#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include "command.h"
#include "container.h"
#include "parser.h"

struct command* parse_input(struct parser* parser, char* input) {
    if (!parser || !input || strlen(input) < 1) return NULL;

    regmatch_t matches[10];  // 10 груп для регулярки
    struct container* ptr = parser->commands;

    while (ptr != NULL) {
        if (regexec(&ptr->command->preg, input, 10, matches, 0) == 0) {
            struct command* c = calloc(1, sizeof(struct command));
            if (!c) return NULL;

            c->name = strdup(ptr->command->name);
            c->description = NULL;
            c->nmatch = 10;
            c->groups = calloc(c->nmatch, sizeof(char*));

            for (int i = 0; i < c->nmatch; ++i) {
                if (matches[i].rm_so == -1 || matches[i].rm_eo == -1) {
                    c->groups[i] = NULL;
                    continue;
                }

                int len = matches[i].rm_eo - matches[i].rm_so;
                c->groups[i] = malloc((size_t)len + 1);
                strncpy(c->groups[i], input + matches[i].rm_so, (size_t)len);
                c->groups[i][len] = '\0';
            }

            return c;  // готова команда
        }

        ptr = ptr->next;
    }

    return NULL;  // жоден шаблон не збігся
}



struct parser* destroy_parser(struct parser* parser){
    if (!parser) return NULL;
    struct container* cmd = parser->commands;
    while (cmd) {
        struct container* next = cmd->next;
        regfree(&cmd->command->preg);
        destroy_command(cmd->command);
        // free(cmd->text);
        free(cmd);
        cmd =next;
     }
     free(parser);
     return NULL;
}

struct parser* create_parser(){
     struct parser *new_pars = calloc(1,sizeof(struct parser));
     new_pars->commands = create_container(NULL, COMMAND, create_command("KONIEC","Príkaz ukončí rozohratú hru. Nastaví príslušný stav hry.", "(KONIEC)",1 ));
     new_pars->history = create_container(NULL, COMMAND, create_command("START", "zacina hru", "(START)",1));
     create_container(new_pars->commands, COMMAND, create_command("SEVER", "Presun do miestnosti nachádzajúcej sa na sever od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(SEVER)",1));
     create_container(new_pars->commands, COMMAND, create_command("JUH", "Presun do miestnosti nachádzajúcej sa na juh od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(JUH)",1));
     create_container(new_pars->commands, COMMAND, create_command("VYCHOD", "Presun do miestnosti nachádzajúcej sa na vychod od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(VYCHOD)",1));
     create_container(new_pars->commands, COMMAND, create_command("ZAPAD", "Presun do miestnosti nachádzajúcej sa na zapad od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(ZAPAD)",1));
     create_container(new_pars->commands, COMMAND, create_command("ROZHLIADNI SA", "Príkaz vypíše aktuálne informácie o miestnosti, v ktorej sa hráč práve nachádza.", "(ROZHLIADNI SA)",1));
     create_container(new_pars->commands, COMMAND, create_command("VERZIA", "Príkaz zobrazí číslo verzie hry, ľubovoľný sprievodný text a meno a priezvisko autora s kontaktom (e-mailová adresa, webová stránka).", "(VERZIA)",1));
     create_container(new_pars->commands, COMMAND, create_command("RESTART", "Znovu spustí hru od začiatku. Zmení stav hry na požadovaný.", "(RESTART)",1));
     create_container(new_pars->commands, COMMAND, create_command("O HRE", "Príkaz zobrazí krátky text, ktorý poslúži ako úvod do príbehu. Ako dobrý začiatok sa javí známy text: Kde bolo tam bolo, …", "(O HRE)",1));
     create_container(new_pars->commands, COMMAND, create_command("VEZMI", "Vloží predmet z miestnosti do batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš vziať.).", "VEZMI (.+)",2));
     create_container(new_pars->commands, COMMAND, create_command("POLOZ","Položí predmet z batohu do miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš položiť.)", "POLOZ (.+)",2));
     create_container(new_pars->commands, COMMAND, create_command("INVENTAR","Zobrazí obsah hráčovho batohu.", "(INVENTAR)",1));
     create_container(new_pars->commands, COMMAND, create_command("PRIKAZY","Príkaz vypíše na obrazovku zoznam všetkých príkazov, ktoré hra poskytuje.", "(PRIKAZY)",1));

     create_container(new_pars->commands, COMMAND, create_command("POUZI","Použije predmet z batohu alebo miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš použiť.).", "POUZI +)",2));
     create_container(new_pars->commands, COMMAND, create_command("PRESKUMAJ","Vypíše opis predmetu, ktorý sa musí nachádzať v miestnosti alebo batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný alebo sa nenájde v batohu alebo v miestnosti, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš preskúmať.).", "(PRESKUMAJ)",1));
     create_container(new_pars->commands, COMMAND, create_command("NAHRAJ","Príkaz zabezpečí nahratie uloženej pozície hry z disku. Voliteľným parametrom je cesta k súboru.", "(NAHRAJ)",1));
     create_container(new_pars->commands, COMMAND, create_command("ULOZ","Príkaz uloží stav rozohratej hry na disk. Voliteľným parametrom je cesta k súboru.", "(ULOZ)",1));
     return new_pars;
}

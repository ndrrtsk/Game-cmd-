#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <regex.h>

#include <stdlib.h>
#include <string.h>

#include "command.h"


struct command* create_command(char* name, char* description, char* pattern, size_t nmatch){
    if(name != NULL && description != NULL){
        if(strlen(name) > 0 && strlen(description) > 0){
            struct command* new = calloc(1, sizeof(struct command));
            if(!new) return NULL;

            new->name = strdup(name);
            new->description = strdup(description);
            new->nmatch = nmatch;

            

            if(pattern != NULL){
                if(regcomp(&new->preg, pattern, REG_ICASE | REG_EXTENDED) != 0){
                    free(new->name);
                    free(new->description);
                    free(new);
                    return NULL;
                }
            }
            return new;
        }
    }
    return NULL;
}

struct command* destroy_command(struct command* command){

    if(command != NULL){
        regfree(&command->preg);

        if(command->description != NULL){
            free(command->description);
        }
        if(command->name != NULL){
            free(command->name);
        }

        free(command);
    }
    return NULL;
}
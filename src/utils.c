#include "utils.h"

#include "type.h"

#include <stddef.h>

void tokens_to_argv(char *argv[], TokenList *tokens) {
    size_t count = tokens->count;

    for (size_t i = 0; i < count; i++) {
        argv[i] = tokens->list[i].lexeme;
    }    
    argv[count] = NULL;
}

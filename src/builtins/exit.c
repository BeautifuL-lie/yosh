#include "cmd.h"
#include "../type.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void cmd_exit(TokenList *tokens) {
    size_t count = tokens->count;

    for (size_t i = 0; i < count; i++) {
        free(tokens->list[i].lexeme);
    }
    free(tokens->list);
    exit(0);
}

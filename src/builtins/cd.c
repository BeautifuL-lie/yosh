#include "cmd.h"
#include "../type.h"
#include "../utils.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void cmd_cd(TokenList *tokens) {
    size_t count = tokens->count;
    char *argv[count + 1];

    if (count < 2) {
        fprintf(stderr, "cd: needs argument as a path!\n");    
        return;
    }

    tokens_to_argv(argv, tokens);
    
    if (chdir(argv[1]) == -1) {
        perror("cd");
        return;
    }
}

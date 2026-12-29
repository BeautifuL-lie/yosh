#include "exec.h"

#include "type.h"

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int check_builtin(TokenList *tokens, char *argv[]) {
    char *cmd = argv[0];
    size_t count = tokens->count;
    if (strcmp("exit", cmd) == 0) {
        for (size_t i = 0; i < count; i++) {
            free(tokens->list[i].lexeme);
        }
        free(tokens->list);
        exit(0);
    } else if(strcmp("cd", cmd) == 0) {
        if (count < 2) {
            fprintf(stderr, "cd: needs argument as a path!\n");
        } else {
            if (chdir(argv[1]) == -1) {
                perror("cd");
            }
        }
        return 0;
    } 
    return 1;
}

int run(TokenList *tokens) {
    char *argv[1024];
    size_t count = tokens->count;

    if (count == 0) {
        return 0;
    }

    for (size_t i = 0; i < count; i++) {
        argv[i] = tokens->list[i].lexeme;
    }
    argv[count] = NULL;

    if (check_builtin(tokens, argv) == 0) return 0;

    pid_t pid = fork();
    if (pid == -1) return -1;

    if (pid == 0) {
        execvp(argv[0], argv);

        if (errno == ENOENT) {
            fprintf(stderr, "yosh: %s: command not found\n", argv[0]);
            _exit(127);
        }

        if (errno == EACCES) {
            fprintf(stderr, "yosh: %s: permission denied\n", argv[0]);
            _exit(126);
        }

        perror("yosh");
        _exit(126);
    }

    wait(NULL);
    return 0;
}

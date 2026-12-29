#include "exec.h"

#include "type.h"

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void check_builtin(TokenList *tokens, char *argv[]) {
    char *cmd = argv[0];
    if (strcmp("exit", cmd) == 0) {
        size_t count = tokens->count;
        for (size_t i = 0; i < count; i++) {
            free(tokens->list[i].lexeme);
        }
        free(tokens->list);
        exit(0);
    }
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

    check_builtin(tokens, argv);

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

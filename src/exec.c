#include "exec.h"

#include "type.h"

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void check_builtin(char *argv[]) {
    char *cmd = argv[0];
    if (strcmp("exit", cmd) == 0) {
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

    check_builtin(argv);

    pid_t pid = fork();
    if (pid == -1) return -1;

    if (pid == 0) {
        execvp(argv[0], argv);
        perror("command not found");
        _exit(127);
    }

    wait(NULL);
    return 0;
}

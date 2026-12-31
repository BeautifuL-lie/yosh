#include "exec.h"

#include "type.h"
#include "utils.h"
#include "builtins/cmd.h"

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int check_builtin(TokenList *tokens) {
    size_t count = tokens->count;
    char *argv[count + 1]; 
    tokens_to_argv(argv, tokens);
    
    if (strcmp("exit", argv[0]) == 0) {
        cmd_exit(tokens);
        return 0;
    }

    if (strcmp("cd", argv[0]) == 0) {
        cmd_cd(tokens);
        return 0;
    }

    return 1;
}

int run(TokenList *tokens) {
    size_t count = tokens->count;
    char *argv[count + 1];

    if (count == 0) {
        return 0;
    }

    if (check_builtin(tokens) == 0) return 0;
    tokens_to_argv(argv, tokens);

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

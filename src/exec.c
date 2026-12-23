#include "exec.h"

#include "type.h"

#include <stdio.h>
#include <stddef.h>
#include <sys/wait.h>
#include <unistd.h>

int run(TokenList *tokens) {
    char *argv[1024];
    size_t count = tokens->_count;

    for (size_t i = 0; i < count; i++) {
        argv[i] = tokens->_list[i]._lexeme;
    }
    argv[count] = NULL;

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

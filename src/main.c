#define _GNU_SOURCE

#include "type.h"
#include "tokenizer.h"
#include "exec.h"

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define DEBUG_LOG(fmt, ...) \
    fprintf(stderr, fmt, ##__VA_ARGS__);

__attribute__((warn_unused_result))
static char *get_input(void) {
    char *buf = NULL;
    size_t len = 0;
    ssize_t nread = getline(&buf, &len, stdin);
        
    if (nread == -1) {
        free(buf);

        if (feof(stdin)) {
            exit(0);
        }
        
        return NULL;
    }
    buf[strcspn(buf, "\n")] = '\0';

    return buf;
}

const char *get_token_type(TokenType type) {
    switch (type) {
    case WORD:
        return "WORD";
    case DQ_WORD:
        return "DQ_WORD";
    case SQ_WORD:
        return "SQ_WORD";
    default:
        return "UNKNOWN";
    }
}

static void print_prompt(void) {
    char *cwd = getcwd(NULL, 0);

    if (cwd == NULL) {
        fprintf(stderr, "can't get current working directory\n");
    }

    printf("%s\n", cwd);
    printf("~> ");
    fflush(stdout);
    free(cwd);
    cwd = NULL;
}

int main(void) {
    while (1) {
        print_prompt();
        char *buf = get_input();
        if (buf == NULL) {
            perror("yosh");
            return 1;
        }

        #ifdef DEBUG
        DEBUG_LOG("[DEBUG] input is %s\n", buf);
        #endif

        TokenList tokens = {0};
        if (tokenize(&tokens, buf) == -1) {
            perror("tokenizer");
            continue;       
        }
        free(buf);
        buf = NULL;

        size_t count = tokens.count;

        #ifdef DEBUG
        if (count == 0) {
            DEBUG_LOG("[DEBUG] no tokens\n");
            continue;
        }

        DEBUG_LOG("[DEBUG] token list: \n");
        for (size_t i = 0; i < count; i++) {
            Token cur = tokens.list[i];
            const char *type = get_token_type(cur.type);
            const char *lexeme = cur.lexeme;
            DEBUG_LOG("[DEBUG]\t %zu) %s %s\n", i + 1, type, lexeme);
        }
        #endif

        int status = run(&tokens);        
        if (status == -1) {
            perror("yosh");
        }

        for (size_t i = 0; i < count; i++) {{
            free(tokens.list[i].lexeme);
        }}
        free(tokens.list);
    }

    return 0;
}

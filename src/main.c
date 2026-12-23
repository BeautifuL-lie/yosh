#include "type.h"
#include "tokenizer.h"
#include "exec.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define DEBUG_LOG(fmt, ...) \
    fprintf(stderr, fmt, ##__VA_ARGS__);

int get_input(char *buf) {
    if (fgets(buf, BUFFER_SIZE, stdin) == NULL) return -1;
    return 0;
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

int main() {
    char buf[BUFFER_SIZE];
    
    while (1) {
        printf("> ");
        fflush(stdout);
        
        if (get_input(buf) == -1) return 0;
        buf[strcspn(buf, "\n")] = '\0';

        #ifdef DEBUG
        DEBUG_LOG("[DEBUG] input is %s\n", buf);
        #endif

        TokenList tokens = tokenize(buf);

        #ifdef DEBUG
        size_t count = tokens._count;
        if (count == 0) {
            DEBUG_LOG("[DEBUG] no tokens\n");
            continue;
        }

        DEBUG_LOG("[DEBUG] token list: \n");
        for (size_t i = 0; i < count; i++) {
            Token cur = tokens._list[i];
            const char *type = get_token_type(cur._type);
            const char *lexeme = cur._lexeme;
            DEBUG_LOG("[DEBUG]\t %zu) %s %s\n", i + 1, type, lexeme);
        }
        #endif

        int status = run(&tokens);        
        if (status == -1) {
            perror("josh");
        }
    }

    return 0;
}

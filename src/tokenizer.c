#include "tokenizer.h"

#include "type.h"

#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    NORMAL,
    DOUBLE_QUOTE,
    SINGLE_QUOTE
} TokenizerState;

static void emit_token(TokenList *tokens,
                TokenType type,
                char *buf,
                size_t len)
{
    size_t i = tokens->count;
    tokens->list[i].type = type;
    tokens->list[i].lexeme = malloc(len);

    if (tokens->list[i].lexeme == NULL) {
        memcpy(tokens->list[i].lexeme, "\0", 1);
        perror("memmory allocation");
    } else {
        memcpy(tokens->list[i].lexeme, buf, len);
        tokens->list[i].lexeme[len] = '\0';    
    }
    tokens->count++;
}

TokenList tokenize(char *str) {
    TokenList tokens = {0};
    
    if (str[0] == '\0') {
        return tokens;
    }

    TokenizerState state = NORMAL;
    bool isRunning = false;

    char buf[1024] = {0};
    size_t len = 0;

    for (; *str != '\0'; str++) {
        unsigned char c = (unsigned char)*str;

        if (isspace(c)) {
            if (state == NORMAL) {
                if (isRunning) {
                    emit_token(&tokens, WORD, buf, len);
                    len = 0;
                    isRunning = false;
                }
            } else if (state == DOUBLE_QUOTE) {
                if (!isRunning) {
                    emit_token(&tokens, DQ_WORD, buf, len);
                    len = 0;
                }
                state = NORMAL;
            }
        } else if (c == '"') {
            if (state == DOUBLE_QUOTE && len == 0) {
                buf[0] = '\0';
                emit_token(&tokens, DQ_WORD, buf, len);
            }

            state = DOUBLE_QUOTE;
            isRunning = false;
            continue;
        } else {
            isRunning = true;
        }

        if (isRunning) {
            buf[len++] = c;
        }
    }

    // Buffer Leftover
    if (len > 0) {
        TokenType type;
        switch(state) {
            case NORMAL:
                type = WORD;
                break;
            case DOUBLE_QUOTE:
                type = DQ_WORD;
                break;
            case SINGLE_QUOTE:
                type = SQ_WORD;
                break;
        }
        emit_token(&tokens, type, buf, len);
    }
    
    return tokens;    
} 

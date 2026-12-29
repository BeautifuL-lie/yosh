#include "tokenizer.h"

#include "type.h"

#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define TOKEN_BUFFER_SIZE 16

typedef enum {
    NORMAL,
    DOUBLE_QUOTE,
    SINGLE_QUOTE
} TokenizerState;

static void emit_token(TokenList *tokens,
                TokenType type,
                char *buf,
                size_t len,
                size_t *token_buf)
{
    size_t i = tokens->count;

    if (i >= *token_buf) {
        size_t token_size = sizeof(*tokens->list);
        size_t current_available_buf = *token_buf;
        size_t next_size = (token_size * current_available_buf) * 2;

        Token *tmp = realloc(tokens->list, next_size);
        if (tmp == NULL) {
            perror("memory allocation");
            return;
        }

        tokens->list = tmp;
        *token_buf *= 2;
        tmp = NULL;
    }
    
    tokens->list[i].type = type;
    tokens->list[i].lexeme = malloc(len + 1);

    if (tokens->list[i].lexeme == NULL) {
        memcpy(tokens->list[i].lexeme, "\0", 1);
        perror("memory allocation");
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

    tokens.list = malloc(sizeof(*(tokens.list)) * TOKEN_BUFFER_SIZE);
    size_t token_buf = TOKEN_BUFFER_SIZE;

    TokenizerState state = NORMAL;
    bool isRunning = false;

    char buf[1024] = {0};
    size_t len = 0;

    for (; *str != '\0'; str++) {
        unsigned char c = (unsigned char)*str;

        if (isspace(c)) {
            if (state == NORMAL) {
                if (isRunning) {
                    emit_token(&tokens, WORD, buf, len, &token_buf);
                    len = 0;
                    isRunning = false;
                }
            } else if (state == DOUBLE_QUOTE) {
                if (!isRunning) {
                    emit_token(&tokens, DQ_WORD, buf, len, &token_buf);
                    len = 0;
                }
                state = NORMAL;
            }
        } else if (c == '"') {
            if (state == DOUBLE_QUOTE && len == 0) {
                buf[0] = '\0';
                emit_token(&tokens, DQ_WORD, buf, len, &token_buf);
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
        emit_token(&tokens, type, buf, len, &token_buf);
    }
    
    return tokens;    
} 

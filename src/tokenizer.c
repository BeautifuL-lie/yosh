#include "tokenizer.h"

#include "type.h"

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
    size_t i = tokens->_count;
    tokens->_list[i].type = type;
    memcpy(tokens->_list[i].lexeme, buf, len);
    tokens->_list[i].lexeme[len] = '\0';    
    tokens->_count++;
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

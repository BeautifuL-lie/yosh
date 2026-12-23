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
    tokens->_list[i]._type = type;
    memcpy(tokens->_list[i]._lexeme, buf, len);
    tokens->_list[i]._lexeme[len] = '\0';    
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
                buf[len++] = c;
            }
            continue;
        } else if (c == '"') {
            if (state == NORMAL) {
                state = DOUBLE_QUOTE;
            } else if (state == DOUBLE_QUOTE) {
                emit_token(&tokens, DQ_WORD, buf, len);
                len = 0;
                state = NORMAL;
                isRunning = false;
            }
            continue;
        }

        buf[len++] = c;
        isRunning = true;        
    }

    // Buffer Leftover
    if (isRunning && len > 0) {
        emit_token(&tokens, WORD, buf, len);
    }
    
    return tokens;    
} 

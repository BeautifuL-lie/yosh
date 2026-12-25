#pragma once

#include <stddef.h>

typedef enum {
    WORD,
    DQ_WORD,
    SQ_WORD
} TokenType;

typedef struct {
     TokenType type;
     char *lexeme;  
} Token;

typedef struct {
    size_t count;
    Token list[1024];    
} TokenList;

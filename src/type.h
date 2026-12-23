#pragma once

#include <stddef.h>

typedef enum {
    WORD,
    DQ_WORD,
    SQ_WORD
} TokenType;

typedef struct {
     TokenType _type;
     char _lexeme[1024];  
} Token;

typedef struct {
    size_t _count;
    Token _list[1024];    
} TokenList;

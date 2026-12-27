#pragma once
#include <string>

enum class TokenType {
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE, SEMICOLON,
    PLUS, MINUS, STAR, SLASH, PERCENT,
    BANG, BANG_EQUAL, EQUAL, EQUAL_EQUAL,
    LESS, LESS_EQUAL, GREATER, GREATER_EQUAL,
    IDENTIFIER, STRING, NUMBER,
    KW_AND, KW_OR, KW_TRUE, KW_FALSE, KW_NULL,
    KW_IF, KW_ELSE, KW_WHILE, KW_LET, KW_PRINT,
    END_OF_FILE
};

struct Token {
    TokenType type;    // what kind of thing it is
    std::string text;  // the characters from the source
    int line;          // used in error messages
};
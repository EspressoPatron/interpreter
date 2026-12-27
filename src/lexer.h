#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_map>
#include "token.h"

inline const std::unordered_map<std::string, TokenType> keywords = {
    {"and", TokenType::KW_AND},     {"or", TokenType::KW_OR},
    {"true", TokenType::KW_TRUE},   {"false", TokenType::KW_FALSE},
    {"null", TokenType::KW_NULL},   {"if", TokenType::KW_IF},
    {"else", TokenType::KW_ELSE},   {"while", TokenType::KW_WHILE},
    {"let", TokenType::KW_LET},     {"print", TokenType::KW_PRINT}
};

inline std::vector<Token> tokenize(const std::string& source) {
    std::vector<Token> tokens;
    int line = 1;

    for (size_t i = 0; i < source.size(); i++) {
        char c = source[i];
                size_t start = i;  // where this token begins

        auto add = [&](TokenType type) {
            tokens.push_back({type, source.substr(start, i - start + 1), line});
        };

        // if the next character is `expected`, consume it
        auto match = [&](char expected) {
            if (i + 1 < source.size() && source[i + 1] == expected) {
                i++;
                return true;
            }
            return false;
        };

        switch (c) {
            case '(': add(TokenType::LEFT_PAREN); break;
            case ')': add(TokenType::RIGHT_PAREN); break;
            case '{': add(TokenType::LEFT_BRACE); break;
            case '}': add(TokenType::RIGHT_BRACE); break;
            case ';': add(TokenType::SEMICOLON); break;
            case '+': add(TokenType::PLUS); break;
            case '-': add(TokenType::MINUS); break;
            case '*': add(TokenType::STAR); break;
            case '=': add(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
            case '!': add(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG); break;
            case '<': add(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
            case '>': add(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
            case '/':
                if (match('/')) {
                    // comment: skip to the end of the line
                    while (i + 1 < source.size() && source[i + 1] != '\n') i++;
                } else {
                    add(TokenType::SLASH);
                }
                break;
            case '%': add(TokenType::PERCENT); break;
            case ' ': case '\t': case '\r': break;  // skip spaces
            case '\n': line++; break;
                        case '"': {
                int startLine = line;
                while (i + 1 < source.size() && source[i + 1] != '"') {
                    if (source[++i] == '\n') line++;
                }
                if (i + 1 >= source.size()) {
                    std::cerr << "Line " << startLine << ": unterminated string\n";
                } else {
                    i++;  // consume the closing quote
                    tokens.push_back({TokenType::STRING,
                        source.substr(start + 1, i - start - 1), startLine});
                }
                break;
            }
            default: {
                auto digitAt = [&](size_t p) {
                    return p < source.size() && std::isdigit((unsigned char)source[p]);
                };
                auto wordCharAt = [&](size_t p) {
                    return p < source.size() &&
                        (std::isalnum((unsigned char)source[p]) || source[p] == '_');
                };

                if (digitAt(i)) {
                    while (digitAt(i + 1)) i++;
                    if (i + 1 < source.size() && source[i + 1] == '.' && digitAt(i + 2)) {
                        i++;  // the dot
                        while (digitAt(i + 1)) i++;
                    }
                    add(TokenType::NUMBER);
                } else if (wordCharAt(i)) {
                    while (wordCharAt(i + 1)) i++;
                    auto it = keywords.find(source.substr(start, i - start + 1));
                    add(it != keywords.end() ? it->second : TokenType::IDENTIFIER);
                } else {
                    std::cerr << "Line " << line
                              << ": unexpected character '" << c << "'\n";
                }
            }
        }
    }

    tokens.push_back({TokenType::END_OF_FILE, "", line});
    return tokens;
}
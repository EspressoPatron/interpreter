#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "token.h"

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
            default:
                std::cerr << "Line " << line
                          << ": unexpected character '" << c << "'\n";
        }
    }

    tokens.push_back({TokenType::END_OF_FILE, "", line});
    return tokens;
}
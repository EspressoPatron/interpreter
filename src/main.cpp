#include <iostream>
#include "lexer.h"

int main() {
    for (const Token& t : tokenize("= == ! != < <= > >=\n+ / // ignore @ this\n;")) {
        std::cout << "line " << t.line << "  [" << t.text << "]\n";
    }
}
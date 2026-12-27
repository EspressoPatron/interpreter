#include <fstream>
#include <iostream>
#include <sstream>
#include "lexer.h"

void run(const std::string& source) {
    for (const Token& t : tokenize(source)) {
        if (t.type == TokenType::END_OF_FILE) break;
        std::cout << "line " << t.line << "  [" << t.text << "]\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {  // a file name was given
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Could not open " << argv[1] << "\n";
            return 1;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        run(buffer.str());
    } else {         // no file: start the REPL
        std::string input;
        while (std::cout << "> " && std::getline(std::cin, input)) {
            run(input);
        }
    }
}
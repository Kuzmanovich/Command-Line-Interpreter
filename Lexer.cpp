//
// Created by darko on 28.8.2025..
//

#include "Lexer.h"
#include "Exceptions/LexicalException.h"

#include <vector>
#include <cctype>

void Lexer::analyze(const std::string& line) {
    std::vector<int> positions;
    bool inQuotes = false;

    for (int i = 0; i < line.length(); ++i) {
        const char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }

        if (inQuotes) {
            continue;
        }

        const bool isAllowed =
            std::isalnum(c) || std::isspace(c) ||
            c == '<' || c == '>' || c == '|' ||
            c == '-' || c == '_' || c == '.' || c == '/';

        if (!isAllowed) {
            positions.push_back(i);
        }
    }

    if (!positions.empty()) {
        throw LexicalException("unexpected characters", line, positions);
    }
}
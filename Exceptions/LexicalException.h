//
// Created by user on 24.8.2025..
//

#ifndef LEXICALEXCEPTION_H
#define LEXICALEXCEPTION_H

#include <stdexcept>
#include <string>
#include <vector>

#include "Exception.h"

class LexicalException : public Exception {
public:
    const std::string line;
    const std::vector<int> errorPositions;

    LexicalException(const std::string& msg, const std::string& line, const std::vector<int>& positions)
        : Exception(msg), line(line), errorPositions(positions) {}
};


#endif //LEXICALEXCEPTION_H

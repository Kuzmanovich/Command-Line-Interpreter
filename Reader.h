//
// Created by darko on 4.8.2025..
//

#ifndef READER_H
#define READER_H
#include <string>

#include "Interpreter.h"


class Reader {
public:

    void read();

    static std::string readCommandLine();

    static std::vector<std::string> splitString(const std::string& input);

    bool isOkay() const;

private:
    Interpreter interpreter;

    bool okay = true;
};



#endif //READER_H

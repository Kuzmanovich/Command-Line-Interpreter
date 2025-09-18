//
// Created by darko on 11.7.2025..
//

#ifndef COMMAND_H
#define COMMAND_H
#include <iosfwd>
#include <string>

#include "Parser.h"


class Command {
public:
    virtual ~Command() = default;
    virtual void execute(std::istream& in, std::ostream& out) = 0;
    virtual void init(const ParsedCommand& parsedCommand) = 0;

    static std::string readAllLines(std::istream& in);

protected:
    std::string option;
    std::string filename;
    std::string text;
    std::string other;
};



#endif //COMMAND_H

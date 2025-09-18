//
// Created by darko on 11.7.2025..
//

#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

struct ParsedCommand
{
    std::string commandName;
    std::string inputRedirection;
    std::string outputRedirection;
    bool appendMode;
    std::vector<std::string> arguments;
};

class Parser {
public:
    static ParsedCommand parse(const std::string& line);
};



#endif //PARSER_H

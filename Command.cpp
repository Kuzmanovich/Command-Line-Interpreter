//
// Created by darko on 11.7.2025..
//

#include "Command.h"
#include <iostream>

std::string Command::readAllLines(std::istream& in)
{
    std::string text;
    std::string line;

    while (std::getline(in, line))
    {
        text += line;
        text += '\n';
    }

    return text;
}

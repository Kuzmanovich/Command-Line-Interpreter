//
// Created by darko on 17.7.2025..
//

#include "WcWords.h"
#include <string>
#include <sstream>

int WcWords::count(std::istream& stream)
{
    int count = 0;
    std::string word;

    while (stream >> word)
    {
        count++;
    }

    return count;
}
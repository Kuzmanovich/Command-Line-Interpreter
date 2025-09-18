//
// Created by darko on 17.7.2025..
//

#include "WcCharacters.h"

#include <istream>
#include <string>

int WcCharacters::count(std::istream& stream)
{
    int count = 0;
    char c;

    while (stream.get(c)) {
        if (c != '\n') count++;
    }

    return count;
}
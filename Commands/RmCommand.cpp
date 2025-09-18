//
// Created by darko on 3.8.2025..
//

#include "RmCommand.h"
#include "../Exceptions/Exception.h"

#include <filesystem>
#include <iostream>

void RmCommand::init(const ParsedCommand& parsedCommand)
{
    const auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (argument.find('.') != std::string::npos)
        {
            filename = argument;
        }
    }

    if (filename.empty()){ throw Exception("rm: Enter filename"); }
}

void RmCommand::execute(std::istream& in, std::ostream& out)
{
    if (!std::filesystem::remove(filename))
    {
        throw Exception("rm: Could not delete file " + filename + ".");
    }
}
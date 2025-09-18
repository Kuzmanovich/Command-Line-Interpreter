//
// Created by darko on 17.7.2025..
//

#include "TouchCommand.h"
#include "../Exceptions/Exception.h"
#include <fstream>
#include <filesystem>

void TouchCommand::init(const ParsedCommand& parsedCommand)
{
    const auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (argument.find('.') != std::string::npos)
        {
            filename = argument;
        }
    }

    if (filename.empty()){ throw Exception("touch: Enter filename."); }
}

void TouchCommand::execute(std::istream& in, std::ostream& out)
{
    if (std::filesystem::exists(filename)) { throw Exception("touch: File" + filename + " already exists!"); }

    std::ofstream file(filename);

    if (file.is_open())
    {
        file.close();
    }
    else
    {
        throw Exception("touch: Unable to create file");
    }
}
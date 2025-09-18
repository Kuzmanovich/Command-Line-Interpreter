//
// Created by darko on 3.8.2025..
//

#include "TruncateCommand.h"
#include <fstream>

#include "../Exceptions/Exception.h"

void TruncateCommand::init(const ParsedCommand& parsedCommand)
{
    const auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (argument.find('.') != std::string::npos)
        {
            filename = argument;
        }
    }

    if (filename.empty()){ throw Exception("truncate: Enter filename"); }
}

void TruncateCommand::execute(std::istream& in, std::ostream& out)
{
    std::ifstream checkFile(filename);

    if (!checkFile.good()){ throw Exception("Error: File " + filename + " does not exist!"); }

    checkFile.close();

    std::ofstream file(filename, std::ios::out | std::ios::trunc);

    if (file.is_open())
    {
        file.close();
    }
    else
    {
        throw Exception("Error: Could not open " + filename);
    }

}
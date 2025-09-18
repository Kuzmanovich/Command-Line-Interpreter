//
// Created by darko on 4.8.2025..
//

#include "BatchCommand.h"
#include "../Exceptions/Exception.h"

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>

BatchCommand::BatchCommand(Interpreter* itp)
{
    interpreter = itp;
}

void BatchCommand::init(const ParsedCommand& parsedCommand)
{
    auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (argument.find('.') != std::string::npos)
        {
            filename = argument;
        }
        else
        {
            text = argument;
        }
    }

    if ((!filename.empty() || !text.empty()) && !parsedCommand.inputRedirection.empty()) {
        throw Exception("batch: Both argument and input redirection are specified.");
    }

    if (!filename.empty() && !text.empty()) {
        throw Exception("batch: Both text and file argument are specified.");
    }

}

void BatchCommand::execute(std::istream& in, std::ostream& out)
{
    std::istream* stream = &in;
    std::unique_ptr<std::istream> helperStream;

    if (!text.empty())
    {
        helperStream = std::make_unique<std::istringstream>(text);
        stream = helperStream.get();
    }

    if (!filename.empty())
    {
        helperStream = std::make_unique<std::ifstream>(filename);
        stream = helperStream.get();
    }

    std::string line;

    while (std::getline(*stream, line))
    {
        interpreter->run(line, std::cin, std::cout);
    }
}
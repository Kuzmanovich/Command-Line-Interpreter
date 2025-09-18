//
// Created by darko on 11.7.2025..
//

#include "EchoCommand.h"
#include "../Exceptions/Exception.h"

#include <fstream>
#include <iostream>
#include <memory>

void EchoCommand::init(const ParsedCommand& parsedCommand)
{
    const auto arguments = parsedCommand.arguments;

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
        throw Exception("echo: Both argument and input redirection are specified.");
    }

    if (!filename.empty() && !text.empty()) {
        throw Exception("echo: Both text and file argument are specified.");
    }
}

void EchoCommand::execute(std::istream& in, std::ostream& out)
{
    std::istream* stream = &in;
    std::unique_ptr<std::istream> helperStream;

    if (!text.empty())
    {
        out << text;
        return;
    }

    if (!filename.empty())
    {
        helperStream = std::make_unique<std::ifstream>(filename);
        stream = helperStream.get();

        if (!*stream) { throw Exception("echo: Could not read file."); }
    }

    std::string line;
    std::string text;

    while (std::getline(*stream, line))
    {
        text += line + '\n';
    }

    if (!text.empty()) {
        text.pop_back();
    }

    out << text;


}

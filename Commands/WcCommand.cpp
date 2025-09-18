//
// Created by darko on 12.7.2025..
//

#include "WcCommand.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include "WcOption/WcCharacters.h"
#include "WcOption/WcWords.h"

#include "../Exceptions/Exception.h"

WcCommand::WcCommand()
{
    options["-w"] = std::make_unique<WcWords>();
    options["-c"] = std::make_unique<WcCharacters>();
}

void WcCommand::init(const ParsedCommand& parsedCommand)
{
    const auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (argument.front() == '-')
        {
            option = argument;
        }
        else if (argument.find('.') != std::string::npos)
        {
            filename = argument;
        }
        else
        {
            text = argument;
        }
    }

    if ((!filename.empty() || !text.empty()) && !parsedCommand.inputRedirection.empty()) {
        throw Exception("wc: Both argument and input redirection are specified.");
    }

    if (!filename.empty() && !text.empty()) {
        throw Exception("wc: Both text and file argument are specified.");
    }
}

void WcCommand::execute(std::istream& in, std::ostream& out) {
    auto counter = options.find(option);

    if (counter == options.end()) { throw Exception("wc: Invalid option."); }

    if (!filename.empty()) {
        std::ifstream file_stream(filename);

        if (!file_stream) { throw Exception("wc: Cannot open file '" + filename + "'."); }

        out << counter->second->count(file_stream) << std::endl;
    }
    else if (!text.empty()) {

        std::stringstream text_stream(text);
        out << counter->second->count(text_stream) << std::endl;
    }
    else {
        out << counter->second->count(in) << std::endl;
    }
}

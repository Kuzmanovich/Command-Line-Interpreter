//
// Created by darko on 12.8.2025..
//

#include "TrCommand.h"
#include "../Exceptions/Exception.h"

#include <iostream>
#include <memory>
#include <sstream>
#include <fstream>

void TrCommand::init(const ParsedCommand& parsedCommand)
{
    auto arguments = parsedCommand.arguments;
    int numOfArgs = arguments.size();

    if (numOfArgs == 1)
    {
        what = arguments[0];
    }
    else if (numOfArgs == 2)
    {
        what = arguments[0];
        with = arguments[1];
    }
    else if (numOfArgs == 3)
    {
        if (arguments[0].find('.') != std::string::npos)
        {
            filename = arguments[0];
        }
        else
        {
            text = arguments[0];
        }

        what = arguments[1];
        with = arguments[2];
    }
    else
    {
        throw Exception("tr: Invalid number of arguments");
    }

    if ((!filename.empty() || !text.empty()) && !parsedCommand.inputRedirection.empty()) {
        throw Exception("tr: Both argument and input redirection are specified.");
    }

    if (!filename.empty() && !text.empty()) {
        throw Exception("tr: Both text and file argument are specified.");
    }
}

void TrCommand::execute(std::istream& in, std::ostream& out)
{
    std::istream* stream = &in;
    std::unique_ptr<std::istream> helperStream;

    if (!text.empty())
    {
        helperStream = std::make_unique<std::istringstream>(text);
        stream = helperStream.get();
    }
    else if (!filename.empty())
    {
        helperStream = std::make_unique<std::ifstream>(filename);
        stream = helperStream.get();
    }

    std::string line;
    std::string word;
    std::string output;
    std::string separator = (what == " ") ? "" : " ";

    while (std::getline(*stream, line))
    {
        std::stringstream ss(line);
        std::string line_output;

        while (ss >> word)
        {
            int position = word.find(what);

            if (position != std::string::npos)
            {
                word.replace(position, what.size(), with);
            }

            line_output += word + separator;
        }

        output += line_output + '\n';
    }

    out << output;
}
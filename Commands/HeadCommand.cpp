//
// Created by darko on 3.8.2025..
//

#include "HeadCommand.h"
#include "../Exceptions/Exception.h"

#include <sstream>
#include <fstream>
#include <memory>

bool starts_with(const std::string& str, const std::string& prefix) {
    if (str.length() <= prefix.length()) {
        return false;
    }

    return str.compare(0, prefix.length(), prefix) == 0;
}

void HeadCommand::init(const ParsedCommand& parsedCommand)
{
    auto arguments = parsedCommand.arguments;

    for (const auto & argument : arguments)
    {
        if (starts_with(argument, "-n"))
        {
            count = argument.substr(2);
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
        throw Exception("head: Both argument and input redirection are specified.");
    }

    if (!filename.empty() && !text.empty()) {
        throw Exception("head: Both text and file argument are specified.");
    }
}

void HeadCommand::execute(std::istream& in, std::ostream& out)
{
    std::istream* stream = &in;
    std::unique_ptr<std::istream> helperStream;

    if (count.empty()){ throw Exception("head: Enter number of lines"); }
    if (count.length() > 5) { throw Exception("head: Too many lines (n <= 99999) "); }

    int n = std::stoi(count);

    if (!text.empty())
    {
        helperStream = std::make_unique<std::istringstream>(text);
        stream = helperStream.get();

        if (!*stream) { throw Exception("head: std::istringstream error."); }
    }
    else if (!filename.empty())
    {
        helperStream = std::make_unique<std::ifstream>(filename);
        stream = helperStream.get();

        if (!*stream) { throw Exception("head: Could not read file."); }
    }

    std::string line;
    std::string output;

    for (int i = 0; i < n; i++)
    {
        if (std::getline(*stream, line))
        {
            output += line + '\n';
        }
        else
        {
            break;
        }
    }

    while (std::getline(*stream, line)) {}

    out << output;
}

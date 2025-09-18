//
// Created by darko on 1.8.2025..
//

#include "PromptCommand.h"
#include "../Interpreter.h"
#include "../Exceptions/Exception.h"

#include <iostream>

PromptCommand::PromptCommand(Interpreter* itp)
{
    interpreter = itp;
}

void PromptCommand::init(const ParsedCommand& parsedCommand)
{
    if (parsedCommand.arguments.empty()) { throw Exception("Error: Enter argument!"); }

    text = parsedCommand.arguments[0];

    if (text.empty()){ throw Exception("prompt: Enter prompt as a string"); }
}

void PromptCommand::execute(std::istream& in, std::ostream& out)
{
    if (!text.empty())
    {
        interpreter->setPrompt(text);
    }

}
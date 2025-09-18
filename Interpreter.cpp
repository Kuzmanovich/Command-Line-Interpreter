//
// Created by darko on 11.7.2025..
//

#include "Interpreter.h"

#include <fstream>

#include "Parser.h"
#include "Command.h"

#include <iostream>

#include "Exceptions/Exception.h"

#include "IOContext.h"
#include "Commands/EchoCommand.h"
#include "Commands/WcCommand.h"
#include "Commands/TimeCommand.h"
#include "Commands/DateCommand.h"
#include "Commands/HeadCommand.h"
#include "Commands/TouchCommand.h"
#include "Commands/PromptCommand.h"
#include "Commands/TruncateCommand.h"
#include "Commands/RmCommand.h"
#include "Commands/BatchCommand.h"
#include "Commands/TrCommand.h"

Interpreter::Interpreter()
{
    command_factories["echo"] = []() { return std::make_unique<EchoCommand>(); };
    command_factories["wc"] = []() { return std::make_unique<WcCommand>(); };
    command_factories["time"] = []() { return std::make_unique<TimeCommand>(); };
    command_factories["date"] = []() { return std::make_unique<DateCommand>(); };
    command_factories["touch"] = []() { return std::make_unique<TouchCommand>(); };
    command_factories["prompt"] = [this]() { return std::make_unique<PromptCommand>(this); };
    command_factories["truncate"] = [](){ return std::make_unique<TruncateCommand>(); };
    command_factories["rm"] = []() { return std::make_unique<RmCommand>(); };
    command_factories["head"] = []() {return std::make_unique<HeadCommand>(); };
    command_factories["batch"] = [this]() { return std::make_unique<BatchCommand>(this); };
    command_factories["tr"] = [](){ return std::make_unique<TrCommand>(); };
}

void Interpreter::run(const std::string& line, std::istream& in, std::ostream& out)
{
    if (line.empty()) { okay = true; return;}

    ParsedCommand parsedCommand = Parser::parse(line);

    if (parsedCommand.commandName == "exit"){ okay = false; return; }

    IOContext context(in, out);

    context.setupRedirection(parsedCommand);


    auto command = createCommand(parsedCommand);

    if (command)
    {
        command->execute(context.getInputStream(), context.getOutputStream());
    }
    else
    {
        throw Exception("Unknown command: " + parsedCommand.commandName);
    }

    std::cin.clear();
    okay = true;
}



bool Interpreter::isOkay() const {
    return okay;
}

std::unique_ptr<Command> Interpreter::createCommand(const ParsedCommand& parsedCommand)
{
    auto it = command_factories.find(parsedCommand.commandName);
    if (it == command_factories.end()){ return nullptr; }

    auto command = it->second();

    command->init(parsedCommand);
    return command;
}

void Interpreter::setPrompt(const std::string& p)
{
    prompt = p;
}

std::string Interpreter::getPrompt()
{
    return prompt;
}


std::string readCommandLine()
{
    std::string line;
    char c;

    for (int i = 0; i < 512; i++)
    {
        if (std::cin.get(c) && c != '\n')
        {
            line += c;
        }
        else
        {
            return line;
        }
    }

    while (std::cin.get(c) && c != '\n')
    {

    }

    return line;
}


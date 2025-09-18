//
// Created by user on 22.8.2025..
//

#include "Pipeline.h"
#include "Exceptions/Exception.h"

#include <fstream>
#include <iostream>

void Pipeline::execute() {
    if (commands.size() < 2) { return; }

    std::vector<ParsedCommand> parsedCommands;
    for (const auto& cmdStr : commands) {
        parsedCommands.push_back(Parser::parse(cmdStr));
    }

    std::string bufferFileName = "buffer.txt";

    // Prva komanda: čita sa std::cin, piše u buffer.txt
    {
        if (!parsedCommands[0].outputRedirection.empty()) {
            throw Exception("Command '" + parsedCommands[0].commandName + "' cannot have output redirection in a pipeline.");
        }

        std::ofstream outputFile(bufferFileName);
        interpreter.run(commands[0], std::cin, outputFile);
    }

    // Srednje komande: čitaju iz buffer.txt, pišu u buffer.txt.tmp
    for (int i = 1; i < commands.size() - 1; ++i)
    {
        if (!parsedCommands[i].outputRedirection.empty()) {
            throw Exception("Command '" + parsedCommands[i].commandName + "' cannot have output redirection in a pipeline.");
        }

        if (!parsedCommands[i].inputRedirection.empty()) {
            throw Exception("Command '" + parsedCommands[i].commandName + "' cannot have input redirection in a pipeline.");
        }

        std::string tempFileName = bufferFileName + ".tmp";

        {
            std::ifstream inputFile(bufferFileName);
            std::ofstream outputFile(tempFileName);
            interpreter.run(commands[i], inputFile, outputFile);
        }

        std::remove(bufferFileName.c_str());
        std::rename(tempFileName.c_str(), bufferFileName.c_str());
    }

    // Poslednja komanda: čita iz buffer.txt, piše na std::cout
    {
        if (!parsedCommands[commands.size() - 1].inputRedirection.empty()) {
            throw Exception("Command '" + parsedCommands[commands.size() - 1].commandName + "' cannot have input redirection in a pipeline.");
        }

        std::ifstream inputFile(bufferFileName);
        interpreter.run(commands.back(), inputFile, std::cout);
    }

    //Izbrisi buffer.txt
    std::remove(bufferFileName.c_str());
}

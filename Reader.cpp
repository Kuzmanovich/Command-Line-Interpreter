//
// Created by darko on 4.8.2025..
//

#include "Reader.h"
#include <string>
#include <iostream>
#include <sstream>

#include "Pipeline.h"
#include "Exceptions/Exception.h"
#include "Exceptions/LexicalException.h"
#include "Lexer.h"


void Reader::read()
{
    std::cout << interpreter.getPrompt();

    //Ucitavanje komandne linije
    std::string line;
    if (!std::getline(std::cin, line)) { okay = false; return; }

    try {
        Lexer::analyze(line);

        auto commands = splitString(line);

        if (commands.empty()) { return; }

        if (commands.size() == 1)
        {
            interpreter.run(commands[0], std::cin, std::cout);
        }
        else
        {
            Pipeline pipeline(interpreter, commands);
            pipeline.execute();
        }
    }
    catch (const LexicalException& e) {
        std::cerr << "Error - " << e.what() << ":" << std::endl;
        std::cerr << e.line << std::endl;


        std::string indicatorLine(e.line.length(), ' ');

        for (int pos : e.errorPositions) {
            if (pos < indicatorLine.length()) {
                indicatorLine[pos] = '^';
            }
        }

        std::cerr << indicatorLine;
    }
    catch (const Exception& e) {
        std::cerr << "Error: " << e.what();
    }

    std::cout << std::endl;
}

//Provera da li treba da se nastavi ucitavanje (da li je doslo do EOF)
bool Reader::isOkay() const { return okay && interpreter.isOkay(); }

std::string Reader::readCommandLine()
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

//Splitovanje komandi iz pipeline-a (po znaku '|')
std::vector<std::string> Reader::splitString(const std::string& input) {
    std::vector<std::string> result;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, '|')) {
        result.push_back(token);
    }

    return result;
}

//
// Created by darko on 11.7.2025..
//

#include "Parser.h"

#include <iostream>
#include <sstream>
#include <vector>

#include "Exceptions/Exception.h"

ParsedCommand Parser::parse(const std::string& line) {
    std::vector<std::string> tokens;
    std::string currentToken;
    ParsedCommand command;

    command.appendMode = false;

    for (int i = 0; i < line.length(); ++i) {

        if (currentToken.empty() && std::isspace(line[i])) {
            continue;
        }

        //Citanje ulazne redirekcije
        if (line[i] == '<')
        {
            if (!command.inputRedirection.empty()) { throw Exception("Syntax error: Multiple input redirections are not allowed."); }

            i++;
            while (std::isspace(line[i]) && i < line.length()){ i++; }
            while (!std::isspace(line[i]) && i < line.length()){ currentToken += line[i]; i++; }

            if (currentToken.empty()) { throw Exception("Syntax error: Missing filename for input redirection."); }

            command.inputRedirection = currentToken;
            currentToken.clear();
        }

        //Citanje izlazne redirekcije
        else if (line[i] == '>')
        {
            if (!command.outputRedirection.empty()) { throw Exception("Syntax error: Multiple output redirections are not allowed."); }

            i++;

            //Ukljuci append ako je sledeci znak isto '>'
            if (line[i] == '>'){ command.appendMode = true; i++; }

            while (std::isspace(line[i]) && i < line.length()){ i++; }
            while (!std::isspace(line[i]) && i < line.length()){ currentToken += line[i]; i++; }

            if (currentToken.empty()) { throw Exception("Syntax error: Missing filename for output redirection."); }

            command.outputRedirection = currentToken;
            currentToken.clear();
        }

        if (line[i] == '"') {
            i++;
            while (i < line.length() && line[i] != '"') {
                currentToken += line[i];
                i++;
            }

        }
        else {
            while (i < line.length() && !std::isspace(line[i])) {
                currentToken += line[i];
                i++;
            }
            i--;
        }

        if (!currentToken.empty()) {
            tokens.push_back(currentToken);
            currentToken.clear();
        }
    }

    command.commandName = tokens[0];
    tokens.erase(tokens.begin());
    command.arguments = tokens;

    return command;
}


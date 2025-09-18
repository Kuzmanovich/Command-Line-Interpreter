//
// Created by darko on 11.7.2025..
//

#ifndef INTERPRETER_H
#define INTERPRETER_H
#include <string>
#include <map>
#include <functional>
#include <fstream>
#include <memory>

#include "Command.h"
#include "Parser.h"


class Interpreter
{
public:
   Interpreter();
   void run(const std::string& line, std::istream& in, std::ostream& out);

   friend class Reader;
   friend class Pipeline;

   std::string getPrompt();
   void setPrompt(const std::string& p);

   bool isOkay() const;

private:
   std::string prompt = "$";

   bool okay = true;

   std::map<std::string, std::function<std::unique_ptr<Command>()>> command_factories;

   std::unique_ptr<Command> createCommand(const ParsedCommand& parsedCommand);
};

#endif //INTERPRETER_H

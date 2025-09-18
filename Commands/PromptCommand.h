//
// Created by darko on 1.8.2025..
//

#ifndef PROMPTCOMMAND_H
#define PROMPTCOMMAND_H

#include "../Command.h"
#include "../Interpreter.h"

class PromptCommand : public Command{
private:
    Interpreter* interpreter;
public:
    PromptCommand(Interpreter* itp);
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //PROMPTCOMMAND_H

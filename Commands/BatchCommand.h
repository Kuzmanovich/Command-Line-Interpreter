//
// Created by darko on 4.8.2025..
//

#ifndef BATCHCOMMAND_H
#define BATCHCOMMAND_H

#include "../Command.h"
#include "../Interpreter.h"

class BatchCommand : public Command{
public:
    BatchCommand(Interpreter* itp);
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
private:
    std::vector<std::string> commands;
    Interpreter* interpreter;
};



#endif //BATCHCOMMAND_H

//
// Created by darko on 3.8.2025..
//

#ifndef RMCOMMAND_H
#define RMCOMMAND_H

#include "../Command.h"

class RmCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //RMCOMMAND_H

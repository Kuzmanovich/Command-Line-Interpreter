//
// Created by darko on 17.7.2025..
//

#ifndef TOUCHCOMMAND_H
#define TOUCHCOMMAND_H

#include "../Command.h"

class TouchCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //TOUCHCOMMAND_H

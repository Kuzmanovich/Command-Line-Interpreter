//
// Created by darko on 17.7.2025..
//

#ifndef TIMECOMMAND_H
#define TIMECOMMAND_H

#include "../Command.h"

class TimeCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //TIMECOMMAND_H

//
// Created by darko on 17.7.2025..
//

#ifndef DATECOMMAND_H
#define DATECOMMAND_H

#include "../Command.h"

class DateCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //DATECOMMAND_H

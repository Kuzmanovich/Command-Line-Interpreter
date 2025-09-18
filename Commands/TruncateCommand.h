//
// Created by darko on 3.8.2025..
//

#ifndef TRUNCATECOMMAND_H
#define TRUNCATECOMMAND_H

#include "../Command.h"

class TruncateCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
};



#endif //TRUNCATECOMMAND_H

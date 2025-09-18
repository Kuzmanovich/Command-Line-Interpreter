//
// Created by darko on 3.8.2025..
//

#ifndef HEADCOMMAND_H
#define HEADCOMMAND_H

#include "../Command.h"

class HeadCommand : public Command {
public:
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
private:
    std::string count;
};



#endif //HEADCOMMAND_H

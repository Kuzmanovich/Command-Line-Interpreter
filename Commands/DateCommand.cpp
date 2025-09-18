//
// Created by darko on 17.7.2025..
//

#include "DateCommand.h"

#include <ctime>
#include <ostream>

void DateCommand::init(const ParsedCommand& parsedCommand)
{

}

void DateCommand::execute(std::istream& in, std::ostream& out)
{
    std::time_t now = std::time(nullptr);

    std::tm* local_time = std::localtime(&now);

    char buffer[12];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y.", local_time);

    out << std::string(buffer);
}

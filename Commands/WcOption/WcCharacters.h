//
// Created by darko on 17.7.2025..
//

#ifndef WCCHARACTERS_H
#define WCCHARACTERS_H

#include <string>

#include "WcOption.h"


class WcCharacters : public WcOption {
public:
    int count(std::istream&) override;
};



#endif //WCCHARACTERS_H

#include <iostream>
#pragma once

struct Position
{
    int x {0}; 
    int y {0}; 

    bool operator==(Position const& autre) const = default;
};

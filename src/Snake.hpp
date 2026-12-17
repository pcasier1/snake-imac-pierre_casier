#include <iostream>
#pragma once
#include <vector>
#include "Position.hpp"

enum class Direction
{
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

struct Snake
{
    std::vector<Position> body{};
    Direction direction{Direction::RIGHT};
    int score{0};
};

Snake creer_snake(Position const &depart, int const taille);

Position proch_tete(Snake const &snake);

void change_direction(Snake &snake, Direction const nouv_direction);

void avancer(Snake &snake, bool const grand= false);

bool mordre(Snake const &snake);
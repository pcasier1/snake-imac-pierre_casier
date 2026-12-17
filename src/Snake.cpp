#include "Snake.hpp"

Snake creer_snake(Position const& depart, int const taille)
{
    Snake snake {};
    for (int i {0}; i < taille; ++i)
    {
        snake.body.push_back({depart.x - i, depart.y});
    }
    return snake;
}

Position proch_tete(Snake const& snake)
{
    Position tete {snake.body[0]};

    if (snake.direction == Direction::UP)
    {
        tete.y -= 1;
    }
    else if (snake.direction == Direction::DOWN)
    {
        tete.y += 1;
    }
    else if (snake.direction == Direction::LEFT)
    {
        tete.x -= 1;
    }
    else
    {
        tete.x += 1;
    }
    return tete;
}

void change_direction(Snake& snake, Direction const nouv_direction)
{
    // pas de demi tour
    if (nouv_direction == Direction::UP && snake.direction == Direction::DOWN)
    {
        return;
    }
    if (nouv_direction == Direction::DOWN && snake.direction == Direction::UP)
    {
        return;
    }
    if (nouv_direction == Direction::LEFT && snake.direction == Direction::RIGHT)
    {
        return;
    }
    if (nouv_direction == Direction::RIGHT && snake.direction == Direction::LEFT)
    {
        return;
    }
    snake.direction = nouv_direction;
}

void avancer(Snake& snake, bool const grand)
{
    //ajoute
    snake.body.insert(snake.body.begin(), proch_tete(snake));
    //retire
    if (!grand)
    {
        snake.body.pop_back();
    }
}

bool mordre(Snake const& snake)
{
    for (int i {1}; i < snake.body.size(); ++i)
    {
        if (snake.body[i] == snake.body[0])
        {
            return true;
        }
    }
    return false;
}
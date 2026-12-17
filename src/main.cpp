#include <chrono>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Position.hpp"
#include "Snake.hpp"

struct Plateau
{
    int width{0};
    int height{0};
    int niv{1};

    bool mur(Position const &position) const
    {
        // niveau base

        // LEFT
        if (position.x <= 0)
        {
            return true;
        }
        // droit
        if (position.x >= width - 1)
        {
            return true;
        }
        // UP
        if (position.y <= 0)
        {
            return true;
        }
        // DOWN
        if (position.y >= height - 1)
        {
            return true;
        }
        //2murs
        if (niv == 2)
        {
            if (position.x == width / 2 && position.y == height / 2 - 2)
            {
                return true;
            }
            if (position.x == width / 2 && position.y == height / 2 + 2)
            {
                return true;
            }
        }

        // 2 barres de murs
        if (niv == 3)
        {
            if (position.y == height / 4 && position.x >= width / 4 && position.x <= 3 * width / 4)
            {
                return true;
            }
            if (position.y == 3 * height / 4 && position.x >= width / 4 && position.x <= 3 * width / 4)
            {
                return true;
            }
        }
        return false;
    }
};

bool sur_snake(Snake const &snake, Position const &position)
{
    for (int i{0}; i < snake.body.size(); ++i)
    {
        if (snake.body[i] == position)
        {
            return true;
        }
    }
    return false;
}

Position spawn_food(Plateau const &plateau, Snake const &snake)
{
    static std::mt19937 genere{std::random_device{}()};
    std::uniform_int_distribution<int> random_x{0, plateau.width - 1};
    std::uniform_int_distribution<int> random_y{0, plateau.height - 1};

    Position food{random_x(genere), random_y(genere)};
    while (plateau.mur(food) || sur_snake(snake, food))
    {
        food = {random_x(genere), random_y(genere)};
    }
    return food;
}

void draw(Plateau const &plateau, Snake const &snake, Position const &food)
{
    terminal_ctrl::set_cursor_position(1, 1);

    std::string image{};
    for (int ligne{0}; ligne < plateau.height; ++ligne)
    {
        for (int col{0}; col < plateau.width; ++col)
        {
            Position const case_actu{col, ligne};

            if (case_actu == snake.body[0])
            {
                image += "O";
            }
            else if (sur_snake(snake, case_actu))
            {
                image += "o";
            }
            else if (case_actu == food)
            {
                image += ".";
            }
            else if (plateau.mur(case_actu))
            {
                image += "#";
            }
            else
            {
                image += " ";
            }
        }
        image += "\n";
    }
    image += "Score : " + std::to_string(snake.score) + "\n";

    std::cout << image << std::flush;
}

int main()
{
    std::cout << "Avant de jouer quels sont tes touches ?\n"
                 "1) ZQSD\n"
                 "2) WASD\n"
                 "3) Les fleches\n";
    ;

    int diff_touche{0};
    while (true)
    {
        std::string write{};
        if (!std::getline(std::cin, write))
        {
            break;
        }
        if (write == "1")
        {
            diff_touche = 0;
            break;
        }
        if (write == "2")
        {
            diff_touche = 1;
            break;
        }
        if (write == "3")
        {
            diff_touche = 2;
            break;
        }
        std::cout << "Entrez 1, 2 ou 3 : ";
    }

    std::cout << "Snake\n"
                 "Choisissez la taille du plateau :\n"
                 "1) Petit (15x15)\n"
                 "2) Moyen (20x20)\n"
                 "3) Grand (30x20)\n";

    Plateau plateau{20, 20};
    while (true)
    {
        std::string write{};
        if (!std::getline(std::cin, write))
        {
            break;
        }

        if (write == "1")
        {
            plateau = {15, 15};
            break;
        }
        if (write == "2")
        {
            plateau = {20, 20};
            break;
        }
        if (write == "3")
        {
            plateau = {30, 20};
            break;
        }
        std::cout << "Entrez 1, 2 ou 3 : ";
    }
    std::cout << "Choisissez le niveau :\n"
                 "Niveau 1 : plateau vide\n"
                 "Niveau 2 : deux murs\n"
                 "Niveau 3 : deux barres\n";

    while (true)
    {
        std::string write{};
        if (!std::getline(std::cin, write))
        {
            break;
        }
        if (write == "1")
        {
            plateau.niv = 1;
            break;
        }
        if (write == "2")
        {
            plateau.niv = 2;
            break;
        }
        if (write == "3")
        {
            plateau.niv = 3;
            break;
        }
        std::cout << "Entrez 1, 2 ou 3 : ";
    }

    // Game
    Snake snake{creer_snake({plateau.width / 2, plateau.height / 2}, 3)};
    Position food{spawn_food(plateau, snake)};

    terminal_ctrl::set_cursor_visibility(false);
    terminal_ctrl::clear_screen();

    bool end{false};
    while (!end)
    {
        // clavier mouveme,t
        while (std::optional<terminal_ctrl::KeyCode> const touche{terminal_ctrl::get_key_non_blocking()})
        {
            using Touche = terminal_ctrl::KeyCode;
            // amélioration
            bool UP{false};
            bool DOWN{false};
            bool LEFT{false};
            bool RIGHT{false};

            if (diff_touche == 0) // ZQSD
            {
                UP = (*touche == Touche::KEY_z);
                DOWN = (*touche == Touche::KEY_s);
                LEFT = (*touche == Touche::KEY_q);
                RIGHT = (*touche == Touche::KEY_d);
            }
            else if (diff_touche == 1) // WASD
            {
                UP = (*touche == Touche::KEY_w);
                DOWN = (*touche == Touche::KEY_s);
                LEFT = (*touche == Touche::KEY_a);
                RIGHT = (*touche == Touche::KEY_d);
            }
            else // fleches
            {
                UP = (*touche == Touche::KEY_UP);
                DOWN = (*touche == Touche::KEY_DOWN);
                LEFT = (*touche == Touche::KEY_LEFT);
                RIGHT = (*touche == Touche::KEY_RIGHT);
            }

            if (*touche == Touche::KEY_ESCAPE)
            {
                end = true;
            }
            // ancienne condition (*touche == Touche::KEY_UP)
            else if (UP)
            {
                change_direction(snake, Direction::UP);
                break;
            }
            // ancienne condition (*touche == Touche::KEY_DOWN)
            else if (DOWN)
            {
                change_direction(snake, Direction::DOWN);
                break;
            }
            // ancienne (*touche == Touche::KEY_LEFT)
            else if (LEFT)
            {
                change_direction(snake, Direction::LEFT);
                break;
            } //(*touche == Touche::KEY_RIGHT)
            else if (RIGHT)
            {
                change_direction(snake, Direction::RIGHT);
                break;
            }
        }
 
        // mouvement avance
        Position const proch_case{proch_tete(snake)};

        if (plateau.mur(proch_case))
        {
            end = true;
        }
        else
        {
            bool const mange{proch_case == food};
            avancer(snake, mange);

            if (mordre(snake))
            {
                end = true;
            }
            else if (mange)
            {
                snake.score += 1;
                food = spawn_food(plateau, snake);
            }
        }
        draw(plateau, snake, food);

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::set_cursor_visibility(true);
    std::cout << "Partie finie ton score final est : " << snake.score << std::endl;
    if (snake.score == 0)
    {
        std::cout << "La honte un peu..." << std::endl;
    }
    else if (snake.score > 5)
    {
        std::cout << "Un peu choqué de la perf sans mentir" << std::endl;
    }
    else
    {
        std::cout << "Ouais pas mal" << std::endl;
    }
}

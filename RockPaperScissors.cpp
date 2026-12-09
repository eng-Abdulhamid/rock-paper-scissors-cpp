#include <iostream>
#include <random>
#include <sstream>
#include <string>

enum class Choice
{
    Rock = 1,
    Paper,
    Scissors
};

enum class Winner
{
    Player,
    Computer,
    Draw
};

struct RoundResult
{
    int roundNumber;
    Choice playerChoice;
    Choice computerChoice;
    Winner winner;
};

struct GameResult
{
    int rounds = 0;
    int playerWins = 0;
    int computerWins = 0;
    int draws = 0;
};

constexpr int MinRounds = 1;
constexpr int MaxRounds = 10;

bool readNumber(const std::string& prompt, int min, int max, int& number)
{
    std::string input;

    while (true)
    {
        std::cout << prompt;

        if (!std::getline(std::cin, input))
            return false;

        std::istringstream stream(input);
        char extra;

        if (stream >> number && !(stream >> extra) && number >= min && number <= max)
            return true;

        std::cout << "Invalid input. Enter a number between "
                  << min << " and " << max << ".\n";
    }
}

Choice getComputerChoice(std::mt19937& generator)
{
    std::uniform_int_distribution<int> distribution(1, 3);
    return static_cast<Choice>(distribution(generator));
}

Winner getRoundWinner(Choice player, Choice computer)
{
    if (player == computer)
        return Winner::Draw;

    if ((player == Choice::Rock && computer == Choice::Scissors) ||
        (player == Choice::Paper && computer == Choice::Rock) ||
        (player == Choice::Scissors && computer == Choice::Paper))
        return Winner::Player;

    return Winner::Computer;
}

Winner getGameWinner(const GameResult& result)
{
    if (result.playerWins > result.computerWins)
        return Winner::Player;

    if (result.computerWins > result.playerWins)
        return Winner::Computer;

    return Winner::Draw;
}

std::string getChoiceName(Choice choice)
{
    switch (choice)
    {
        case Choice::Rock:     return "Rock";
        case Choice::Paper:    return "Paper";
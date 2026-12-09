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
        case Choice::Scissors: return "Scissors";
    }

    return "Unknown";
}

std::string getWinnerName(Winner winner)
{
    switch (winner)
    {
        case Winner::Player:   return "Player";
        case Winner::Computer: return "Computer";
        case Winner::Draw:     return "Draw";
    }

    return "Unknown";
}

void updateScore(GameResult& result, Winner winner)
{
    ++result.rounds;

    switch (winner)
    {
        case Winner::Player:
            ++result.playerWins;
            break;
        case Winner::Computer:
            ++result.computerWins;
            break;
        case Winner::Draw:
            ++result.draws;
            break;
    }
}

void printRoundResult(const RoundResult& round, const GameResult& score)
{
    std::cout << "\n----------------------------------------\n"
              << "Round " << round.roundNumber << " Result\n"
              << "----------------------------------------\n"
              << "Player choice   : " << getChoiceName(round.playerChoice) << '\n'
              << "Computer choice : " << getChoiceName(round.computerChoice) << '\n'
              << "Round winner    : " << getWinnerName(round.winner) << '\n'
              << "Score           : Player " << score.playerWins
              << " | Computer " << score.computerWins
              << " | Draws " << score.draws << '\n'
              << "----------------------------------------\n";
}

void printGameResult(const GameResult& result)
{
    std::cout << "\n========================================\n"
              << "              GAME RESULTS\n"
              << "========================================\n"
              << "Rounds played : " << result.rounds << '\n'
              << "Player wins   : " << result.playerWins << '\n'
              << "Computer wins : " << result.computerWins << '\n'
              << "Draws         : " << result.draws << '\n'
              << "Final winner  : " << getWinnerName(getGameWinner(result)) << '\n'
              << "========================================\n";
}

bool playGame(int totalRounds, std::mt19937& generator)
{
    GameResult result;

    for (int roundNumber = 1; roundNumber <= totalRounds; ++roundNumber)
    {
        std::cout << "\nRound " << roundNumber << " of " << totalRounds << '\n';

        int selection = 0;

        if (!readNumber("Your choice [1] Rock [2] Paper [3] Scissors: ", 1, 3, selection))
            return false;

        const Choice player = static_cast<Choice>(selection);
        const Choice computer = getComputerChoice(generator);
        const Winner winner = getRoundWinner(player, computer);
        const RoundResult round{roundNumber, player, computer, winner};

        updateScore(result, winner);
        printRoundResult(round, result);
    }

    printGameResult(result);
    return true;
}

bool playAgain()
{
    std::string input;

    while (true)
    {
        std::cout << "\nPlay again? (Y/N): ";

        if (!std::getline(std::cin, input))
            return false;

        std::istringstream stream(input);
        char answer;
        char extra;

        if (stream >> answer && !(stream >> extra))
        {
            if (answer == 'Y' || answer == 'y')
                return true;

            if (answer == 'N' || answer == 'n')
                return false;
        }

        std::cout << "Invalid input. Enter Y or N.\n";
    }
}

void startGame(std::mt19937& generator)
{
    do
    {
        std::cout << "\n========================================\n"
                  << "          ROCK PAPER SCISSORS\n"
                  << "========================================\n";

        int rounds = 0;

        if (!readNumber("How many rounds (1-10)? ", MinRounds, MaxRounds, rounds))
            break;

        if (!playGame(rounds, generator))
            break;

    } while (playAgain());

    std::cout << "\nThanks for playing!\n";
}

int main()
{
    std::random_device seed;
    std::mt19937 generator(seed());

    startGame(generator);

    return 0;
}

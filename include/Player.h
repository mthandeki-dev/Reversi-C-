#ifndef REVERSI_PLAYER_H
#define REVERSI_PLAYER_H

#include <optional>
#include <random>
#include <string>

#include "Board.h"

// Abstract base class: anything that can choose a move for one colour.
// Game only talks to players through this interface (polymorphism).
class Player {
public:
    Player(std::string name, Disc colour);
    virtual ~Player() = default;

    // Returns the chosen move, or std::nullopt if the player wants to quit.
    // Only called when the player has at least one legal move.
    virtual std::optional<Move> chooseMove(const Board& board) = 0;
    virtual bool isHuman() const = 0;

    const std::string& name() const { return name_; }
    Disc colour() const { return colour_; }

protected:
    std::string name_;
    Disc colour_;
};

// Reads moves from the keyboard, e.g. "D3", "d3" or "3d".
class HumanPlayer : public Player {
public:
    HumanPlayer(std::string name, Disc colour);

    std::optional<Move> chooseMove(const Board& board) override;
    bool isHuman() const override { return true; }

    // Parses text such as "D3" or "3d" into a Move. Returns an invalid Move on failure.
    static Move parseMove(const std::string& text);
};

enum class Difficulty { Easy, Medium, Hard };
std::string difficultyName(Difficulty d);

// Computer opponent using negamax search with alpha-beta pruning.
// Mid-game it scores positions by square value, mobility and corner control;
// near the end it searches to the final position and plays perfectly.
class AIPlayer : public Player {
public:
    AIPlayer(std::string name, Disc colour, Difficulty difficulty);

    std::optional<Move> chooseMove(const Board& board) override;
    bool isHuman() const override { return false; }

    Difficulty difficulty() const { return difficulty_; }

private:
    Difficulty difficulty_;
    int searchDepth_;    // plies searched during the mid-game
    int endgameEmpties_; // solve exactly when this many squares (or fewer) are empty
    std::mt19937 rng_;

    int negamax(const Board& board, Disc toMove, int depth,
                int alpha, int beta, bool previousPassed, bool exact);
    int evaluate(const Board& board, Disc perspective) const;
    static int finalScore(const Board& board, Disc perspective);
    static int squareWeight(const Board& board, int row, int col);
    void orderMoves(const Board& board, std::vector<Move>& moves) const;
};

#endif

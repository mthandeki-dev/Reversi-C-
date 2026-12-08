#ifndef REVERSI_BOARD_H
#define REVERSI_BOARD_H

#include <array>
#include <string>
#include <utility>
#include <vector>

// The state of a single square on the board.
enum class Disc { Empty, Black, White };

// Returns the opposing colour (Empty stays Empty).
Disc opponent(Disc d);

// Human-readable name of a colour, e.g. "Black".
std::string discName(Disc d);

// A board coordinate. row and col are 0-based (row 0 = "1", col 0 = "A").
struct Move {
    int row = -1;
    int col = -1;

    Move() = default;
    Move(int r, int c) : row(r), col(c) {}

    bool isValid() const { return row >= 0 && col >= 0; }
    bool operator==(const Move& other) const { return row == other.row && col == other.col; }

    // Converts to standard notation such as "D3".
    std::string toString() const;
};

// Owns the 8x8 grid and enforces all Reversi rules:
// move validation, disc flipping in eight directions, scoring and game-over detection.
class Board {
public:
    static constexpr int SIZE = 8;

    Board();

    // Restores the standard opening position (four discs in the centre).
    void reset();

    Disc at(int row, int col) const;
    static bool isOnBoard(int row, int col);

    // A move is legal if the square is empty and it brackets at least one
    // line of opponent discs in any of the eight directions.
    bool isValidMove(int row, int col, Disc player) const;
    std::vector<Move> validMoves(Disc player) const;
    bool hasValidMove(Disc player) const;

    // Places a disc and flips every bracketed opponent disc.
    // Returns the number of discs flipped, or 0 if the move was illegal (board unchanged).
    int applyMove(const Move& move, Disc player);

    int count(Disc d) const;
    int emptyCount() const;

    // The game ends when neither player can move.
    bool isGameOver() const;

    // Black, White or Empty (draw). Only meaningful once the game is over.
    Disc winner() const;

private:
    std::array<std::array<Disc, SIZE>, SIZE> grid_;

    // The eight compass directions as (row delta, column delta).
    static const std::array<std::pair<int, int>, 8> DIRECTIONS;

    // How many opponent discs would be flipped walking from (row, col) in one direction.
    int flipsInDirection(int row, int col, int dRow, int dCol, Disc player) const;
};

#endif

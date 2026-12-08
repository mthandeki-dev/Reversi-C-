#include "Board.h"

Disc opponent(Disc d) {
    if (d == Disc::Black) return Disc::White;
    if (d == Disc::White) return Disc::Black;
    return Disc::Empty;
}

std::string discName(Disc d) {
    switch (d) {
        case Disc::Black: return "Black";
        case Disc::White: return "White";
        default:          return "Empty";
    }
}

std::string Move::toString() const {
    if (!isValid()) return "--";
    std::string s;
    s += static_cast<char>('A' + col);
    s += std::to_string(row + 1);
    return s;
}

const std::array<std::pair<int, int>, 8> Board::DIRECTIONS = {{
    {-1, -1}, {-1, 0}, {-1, 1},
    { 0, -1},          { 0, 1},
    { 1, -1}, { 1, 0}, { 1, 1}
}};

Board::Board() { reset(); }

void Board::reset() {
    for (auto& row : grid_) row.fill(Disc::Empty);
    grid_[3][3] = Disc::White;
    grid_[3][4] = Disc::Black;
    grid_[4][3] = Disc::Black;
    grid_[4][4] = Disc::White;
}

Disc Board::at(int row, int col) const {
    return isOnBoard(row, col) ? grid_[row][col] : Disc::Empty;
}

bool Board::isOnBoard(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

int Board::flipsInDirection(int row, int col, int dRow, int dCol, Disc player) const {
    const Disc enemy = opponent(player);
    int r = row + dRow;
    int c = col + dCol;
    int run = 0;

    // Walk over a continuous line of opponent discs...
    while (isOnBoard(r, c) && grid_[r][c] == enemy) {
        ++run;
        r += dRow;
        c += dCol;
    }
    // ...which only counts if it is capped by one of our own discs.
    if (run > 0 && isOnBoard(r, c) && grid_[r][c] == player) return run;
    return 0;
}

bool Board::isValidMove(int row, int col, Disc player) const {
    if (player == Disc::Empty || !isOnBoard(row, col) || grid_[row][col] != Disc::Empty)
        return false;
    for (const auto& d : DIRECTIONS)
        if (flipsInDirection(row, col, d.first, d.second, player) > 0) return true;
    return false;
}

std::vector<Move> Board::validMoves(Disc player) const {
    std::vector<Move> moves;
    for (int r = 0; r < SIZE; ++r)
        for (int c = 0; c < SIZE; ++c)
            if (isValidMove(r, c, player)) moves.emplace_back(r, c);
    return moves;
}

bool Board::hasValidMove(Disc player) const {
    for (int r = 0; r < SIZE; ++r)
        for (int c = 0; c < SIZE; ++c)
            if (isValidMove(r, c, player)) return true;
    return false;
}

int Board::applyMove(const Move& move, Disc player) {
    if (!isValidMove(move.row, move.col, player)) return 0;

    int totalFlipped = 0;
    for (const auto& d : DIRECTIONS) {
        const int n = flipsInDirection(move.row, move.col, d.first, d.second, player);
        for (int i = 1; i <= n; ++i)
            grid_[move.row + d.first * i][move.col + d.second * i] = player;
        totalFlipped += n;
    }
    grid_[move.row][move.col] = player;
    return totalFlipped;
}

int Board::count(Disc d) const {
    int n = 0;
    for (const auto& row : grid_)
        for (Disc cell : row)
            if (cell == d) ++n;
    return n;
}

int Board::emptyCount() const { return count(Disc::Empty); }

bool Board::isGameOver() const {
    return !hasValidMove(Disc::Black) && !hasValidMove(Disc::White);
}

Disc Board::winner() const {
    const int b = count(Disc::Black);
    const int w = count(Disc::White);
    if (b > w) return Disc::Black;
    if (w > b) return Disc::White;
    return Disc::Empty;
}

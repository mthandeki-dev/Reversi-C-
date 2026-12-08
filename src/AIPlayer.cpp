#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdlib>

#include "Player.h"

namespace {

// Classic Reversi square values: corners are gold, the squares touching
// an empty corner (X- and C-squares) are dangerous, edges are good.
const int BASE_WEIGHTS[Board::SIZE][Board::SIZE] = {
    { 100, -20,  10,   5,   5,  10, -20, 100},
    { -20, -50,  -2,  -2,  -2,  -2, -50, -20},
    {  10,  -2,   1,   1,   1,   1,  -2,  10},
    {   5,  -2,   1,   0,   0,   1,  -2,   5},
    {   5,  -2,   1,   0,   0,   1,  -2,   5},
    {  10,  -2,   1,   1,   1,   1,  -2,  10},
    { -20, -50,  -2,  -2,  -2,  -2, -50, -20},
    { 100, -20,  10,   5,   5,  10, -20, 100},
};

const int WIN_SCORE = 100000; // final positions dwarf any heuristic score
const int INF = INT_MAX / 2;

} // namespace

std::string difficultyName(Difficulty d) {
    switch (d) {
        case Difficulty::Easy:   return "Easy";
        case Difficulty::Medium: return "Medium";
        default:                 return "Hard";
    }
}

AIPlayer::AIPlayer(std::string name, Disc colour, Difficulty difficulty)
    : Player(std::move(name), colour),
      difficulty_(difficulty),
      rng_(static_cast<unsigned>(
          std::chrono::steady_clock::now().time_since_epoch().count())) {
    switch (difficulty) {
        case Difficulty::Easy:   searchDepth_ = 1; endgameEmpties_ = 0;  break;
        case Difficulty::Medium: searchDepth_ = 3; endgameEmpties_ = 8;  break;
        case Difficulty::Hard:   searchDepth_ = 6; endgameEmpties_ = 12; break;
    }
}

int AIPlayer::squareWeight(const Board& board, int row, int col) {
    // Once a corner is taken, the squares next to it are no longer a liability.
    const int cornerRow = (row < 4) ? 0 : 7;
    const int cornerCol = (col < 4) ? 0 : 7;
    const bool nearCorner = std::abs(row - cornerRow) <= 1 && std::abs(col - cornerCol) <= 1;
    if (nearCorner && !(row == cornerRow && col == cornerCol) &&
        board.at(cornerRow, cornerCol) != Disc::Empty)
        return 5;
    return BASE_WEIGHTS[row][col];
}

int AIPlayer::finalScore(const Board& board, Disc perspective) {
    const int diff = board.count(perspective) - board.count(opponent(perspective));
    if (diff > 0) return WIN_SCORE + diff;
    if (diff < 0) return -WIN_SCORE + diff;
    return 0;
}

int AIPlayer::evaluate(const Board& board, Disc perspective) const {
    const Disc enemy = opponent(perspective);

    // 1. Positional value of every occupied square.
    int positional = 0;
    for (int r = 0; r < Board::SIZE; ++r)
        for (int c = 0; c < Board::SIZE; ++c) {
            const Disc d = board.at(r, c);
            if (d == perspective)  positional += squareWeight(board, r, c);
            else if (d == enemy)   positional -= squareWeight(board, r, c);
        }

    // 2. Mobility: having more options than the opponent is a big advantage.
    const int myMoves = static_cast<int>(board.validMoves(perspective).size());
    const int theirMoves = static_cast<int>(board.validMoves(enemy).size());
    int mobility = 0;
    if (myMoves + theirMoves > 0)
        mobility = 100 * (myMoves - theirMoves) / (myMoves + theirMoves);

    // 3. Disc count only matters late in the game.
    const int discDiff = board.count(perspective) - board.count(enemy);
    const int discWeight = (board.emptyCount() < 16) ? 4 : 0;

    return positional + mobility + discWeight * discDiff;
}

void AIPlayer::orderMoves(const Board& board, std::vector<Move>& moves) const {
    // Try the best-looking squares first so alpha-beta prunes more.
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
        return squareWeight(board, a.row, a.col) > squareWeight(board, b.row, b.col);
    });
}

int AIPlayer::negamax(const Board& board, Disc toMove, int depth,
                      int alpha, int beta, bool previousPassed, bool exact) {
    if (!exact && depth == 0) return evaluate(board, toMove);

    std::vector<Move> moves = board.validMoves(toMove);
    if (moves.empty()) {
        if (previousPassed) return finalScore(board, toMove); // neither side can move
        return -negamax(board, opponent(toMove), depth, -beta, -alpha, true, exact);
    }

    orderMoves(board, moves);
    int best = -INF;
    for (const Move& m : moves) {
        Board child = board;
        child.applyMove(m, toMove);
        const int score = -negamax(child, opponent(toMove), depth - 1, -beta, -alpha, false, exact);
        best = std::max(best, score);
        alpha = std::max(alpha, score);
        if (alpha >= beta) break; // opponent will never allow this line
    }
    return best;
}

std::optional<Move> AIPlayer::chooseMove(const Board& board) {
    std::vector<Move> moves = board.validMoves(colour_);
    if (moves.empty()) return std::nullopt;

    // Shuffle first so equally good moves vary from game to game.
    std::shuffle(moves.begin(), moves.end(), rng_);
    std::stable_sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
        return squareWeight(board, a.row, a.col) > squareWeight(board, b.row, b.col);
    });

    // Easy bot: sometimes just plays a random legal move.
    if (difficulty_ == Difficulty::Easy) {
        std::uniform_int_distribution<int> chance(0, 99);
        if (chance(rng_) < 35) {
            std::uniform_int_distribution<std::size_t> pick(0, moves.size() - 1);
            return moves[pick(rng_)];
        }
    }

    const bool exact = board.emptyCount() <= endgameEmpties_;
    Move bestMove = moves.front();
    int bestScore = -INF;
    int alpha = -INF;
    const int beta = INF;

    for (const Move& m : moves) {
        Board child = board;
        child.applyMove(m, colour_);
        const int score = -negamax(child, opponent(colour_), searchDepth_ - 1,
                                   -beta, -alpha, false, exact);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
        alpha = std::max(alpha, score);
    }
    return bestMove;
}

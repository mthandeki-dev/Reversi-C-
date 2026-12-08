#include <chrono>
#include <iostream>
#include <thread>

#include "Game.h"

Game::Game(std::unique_ptr<Player> black, std::unique_ptr<Player> white, const Renderer& renderer)
    : black_(std::move(black)), white_(std::move(white)), renderer_(renderer) {}

Player& Game::playerFor(Disc colour) {
    return colour == Disc::Black ? *black_ : *white_;
}

void Game::render() {
    renderer_.draw(board_, current_, lastMove_, black_->name(), white_->name(), status_);
}

bool Game::play() {
    board_.reset();
    current_ = Disc::Black;
    lastMove_ = Move();
    status_ = black_->name() + " (Black) goes first.";

    while (!board_.isGameOver()) {
        Player& player = playerFor(current_);

        // A player with no legal move must pass.
        if (!board_.hasValidMove(current_)) {
            status_ += (status_.empty() ? "" : "  ") + player.name() + " has no legal moves and passes.";
            current_ = opponent(current_);
            continue;
        }

        render();

        const auto start = std::chrono::steady_clock::now();
        if (!player.isHuman()) std::cout << "  " << player.name() << " is thinking..." << std::flush;

        std::optional<Move> move = player.chooseMove(board_);
        if (!move) return false; // player quit

        if (!player.isHuman()) {
            // Short pause so a human can follow what the bot did.
            const auto elapsed = std::chrono::steady_clock::now() - start;
            if (elapsed < std::chrono::milliseconds(600))
                std::this_thread::sleep_for(std::chrono::milliseconds(600) - elapsed);
        }

        const int flipped = board_.applyMove(*move, current_);
        lastMove_ = *move;
        status_ = player.name() + " played " + move->toString() + " and flipped " +
                  std::to_string(flipped) + (flipped == 1 ? " disc." : " discs.");

        current_ = opponent(current_);
    }

    announceResult();
    return true;
}

void Game::announceResult() {
    status_ += "  Game over!";
    renderer_.draw(board_, Disc::Empty, lastMove_, black_->name(), white_->name(), status_);

    const int b = board_.count(Disc::Black);
    const int w = board_.count(Disc::White);
    std::cout << "  Final score: " << black_->name() << " " << b << " - " << w << " " << white_->name() << "\n";

    const Disc winner = board_.winner();
    if (winner == Disc::Empty) std::cout << "  It's a draw!\n";
    else std::cout << "  " << playerFor(winner).name() << " (" << discName(winner) << ") wins!\n";
    std::cout << std::endl;
}

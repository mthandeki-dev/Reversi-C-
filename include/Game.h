#ifndef REVERSI_GAME_H
#define REVERSI_GAME_H

#include <memory>
#include <string>

#include "Board.h"
#include "Player.h"
#include "Renderer.h"

// Runs one match: alternates turns, handles passes, and announces the result.
// It works with any two Player objects, so human-vs-bot and human-vs-human
// use exactly the same game loop.
class Game {
public:
    Game(std::unique_ptr<Player> black, std::unique_ptr<Player> white, const Renderer& renderer);

    // Plays until the game ends or a player quits.
    // Returns true if the game finished normally, false if someone quit.
    bool play();

private:
    Board board_;
    std::unique_ptr<Player> black_;
    std::unique_ptr<Player> white_;
    const Renderer& renderer_;
    Disc current_ = Disc::Black; // Black always moves first
    Move lastMove_;
    std::string status_;

    Player& playerFor(Disc colour);
    void render();
    void announceResult();
};

#endif

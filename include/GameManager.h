#pragma once
#include "CircularLinkedList.h"
#include "EliminationHistory.h"
#include <cstdint>
#include <random>

enum class GameState { Setup, Running, Completed };
class GameManager {
    CircularLinkedList players;
    EliminationHistory history;
    GameState state = GameState::Setup;
    std::size_t initialCount = 0;
    std::uint64_t pointerAdvances = 0;
    std::mt19937 generator;
public:
    explicit GameManager(unsigned seed = std::random_device{}()) : generator(seed) {}
    int addPlayer(const std::string& name);
    bool removePlayer(int id);
    bool start();
    bool playRound(int dice, std::ostream* out = nullptr);
    int rollDice();
    void runAutomatic(std::ostream* out = nullptr);
    void results(std::ostream& out) const;
    void reset() noexcept;
    const CircularLinkedList& active() const { return players; }
    const EliminationHistory& eliminations() const { return history; }
    GameState getState() const { return state; }
    const PlayerNode* champion() const;
    std::size_t initialPlayers() const { return initialCount; }
    std::uint64_t advances() const { return pointerAdvances; }
};
void runDemonstration(std::ostream& out);

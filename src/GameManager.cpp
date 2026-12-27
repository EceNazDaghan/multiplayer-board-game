#include "GameManager.h"
#include <ostream>
#include <stdexcept>

int GameManager::addPlayer(const std::string& name) {
    if (state != GameState::Setup) throw std::logic_error("Reset before editing a started game.");
    return players.add(name);
}
bool GameManager::removePlayer(int id) {
    if (state != GameState::Setup) throw std::logic_error("Reset before editing a started game.");
    return players.remove(id);
}
bool GameManager::start() {
    if (state != GameState::Setup || players.empty()) return false;
    initialCount = players.size();
    players.restart();
    state = initialCount == 1 ? GameState::Completed : GameState::Running;
    return true;
}
int GameManager::rollDice() { return std::uniform_int_distribution<int>(1, 6)(generator); }
bool GameManager::playRound(int dice, std::ostream* out) {
    if (state != GameState::Running || dice < 1 || dice > 6) return false;
    const auto round = history.size() + 1;
    const PlayerNode* victim = players.getCurrent();
    if (out) *out << "\n====================================================\nROUND " << round
                  << "\nStarting Player: " << victim->name << "\nDice Roll: " << dice << "\nCounting: ";
    // Preview without changing ring state. Allocation failure cannot lose a player.
    for (int position = 1; position <= dice; ++position) {
        if (out) *out << victim->name << '(' << position << ')' << (position == dice ? "\n" : " -> ");
        if (position < dice) victim = victim->next;
    }
    history.append(victim->id, victim->name, round, dice);
    if (out) *out << "Eliminated Player: " << victim->name << " (#" << victim->id << ")\n";
    players.advance(static_cast<unsigned>(dice - 1));
    pointerAdvances += static_cast<unsigned>(dice - 1);
    players.eliminateCurrent();
    if (players.size() == 1) state = GameState::Completed;
    if (out) {
        *out << "Remaining Players: " << players.size() << "\nActive circular list (from current):\n";
        players.display(*out);
        *out << (state == GameState::Completed ? "Final survivor: " : "Next Starting Player: ")
             << players.getCurrent()->name << '\n';
    }
    return true;
}
void GameManager::runAutomatic(std::ostream* out) {
    if (state == GameState::Setup && !start()) return;
    while (state == GameState::Running) playRound(rollDice(), out);
}
const PlayerNode* GameManager::champion() const {
    return state == GameState::Completed ? players.getCurrent() : nullptr;
}
void GameManager::results(std::ostream& out) const {
    if (!champion()) { out << "No champion yet.\n"; return; }
    out << "\n==================== GAME OVER ====================\nInitial Players: " << initialCount
        << "\nTotal Rounds: " << history.size() << "\nEliminated: " << history.size() << '\n';
    history.display(out);
    out << "****************************************************\nCHAMPION: " << champion()->name
        << " (#" << champion()->id << ")\n****************************************************\n";
}
void GameManager::reset() noexcept {
    players.clear(); history.clear(); state = GameState::Setup;
    initialCount = 0; pointerAdvances = 0;
    // Generator is intentionally not reseeded; benchmark creates a new seeded game.
}
void runDemonstration(std::ostream& out) {
    GameManager demo(34);
    for (const char* name : {"Ali", "Ayse", "Mehmet", "Zeynep", "Can"}) demo.addPlayer(name);
    demo.start();
    for (int dice : {3, 2, 4, 1}) demo.playRound(dice, &out);
    demo.results(out);
}

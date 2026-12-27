#include "EliminationHistory.h"
#include <iomanip>
#include <ostream>

EliminationHistory::~EliminationHistory() { clear(); }
void EliminationHistory::append(int id, const std::string& name, std::size_t round, int dice) {
    auto* record = new EliminationRecord{id, name, round, dice, nullptr};
    if (tail) tail->next = record;
    else head = record;
    tail = record;
    ++count;
}
void EliminationHistory::display(std::ostream& out) const {
    out << "ELIMINATION HISTORY (chronological order, not finishing rank)\n";
    out << "Order  Round  ID    Dice  Player\n";
    std::size_t order = 0;
    for (const auto* record = head; record; record = record->next)
        out << std::left << std::setw(7) << ++order << std::setw(7) << record->round
            << std::setw(6) << record->id << std::setw(6) << record->dice << record->name << '\n';
    if (!head) out << "[No eliminations recorded]\n";
}
void EliminationHistory::clear() noexcept {
    while (head) { auto* successor = head->next; delete head; head = successor; }
    tail = nullptr;
    count = 0;
}

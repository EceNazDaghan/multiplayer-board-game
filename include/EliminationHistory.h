#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>

struct EliminationRecord {
    int id;
    std::string name;
    std::size_t round;
    int dice;
    EliminationRecord* next;
};
class EliminationHistory {
    EliminationRecord* head = nullptr;
    EliminationRecord* tail = nullptr;
    std::size_t count = 0;
public:
    EliminationHistory() = default;
    ~EliminationHistory();
    EliminationHistory(const EliminationHistory&) = delete;
    EliminationHistory& operator=(const EliminationHistory&) = delete;
    void append(int id, const std::string& name, std::size_t round, int dice);
    const EliminationRecord* first() const { return head; }
    std::size_t size() const { return count; }
    void display(std::ostream& out) const;
    void clear() noexcept;
};

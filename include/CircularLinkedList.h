#pragma once
#include "PlayerNode.h"
#include <cstddef>
#include <iosfwd>

// Sole owner of all active nodes. Observers must not retain deleted nodes.
class CircularLinkedList {
    PlayerNode* head = nullptr;
    PlayerNode* tail = nullptr;
    PlayerNode* current = nullptr;
    PlayerNode* previous = nullptr;
    std::size_t playerCount = 0;
    int nextId = 1;
public:
    CircularLinkedList() = default;
    ~CircularLinkedList();
    CircularLinkedList(const CircularLinkedList&) = delete;
    CircularLinkedList& operator=(const CircularLinkedList&) = delete;
    int add(const std::string& name);
    bool remove(int id);
    const PlayerNode* search(int id) const;
    const PlayerNode* getCurrent() const { return current; }
    const PlayerNode* getHead() const { return head; }
    std::size_t size() const { return playerCount; }
    bool empty() const { return playerCount == 0; }
    void restart() noexcept;
    void advance(unsigned steps) noexcept;
    void eliminateCurrent() noexcept;
    void display(std::ostream& out, bool fromCurrent = true) const;
    bool validate() const noexcept;
    void clear() noexcept;
};

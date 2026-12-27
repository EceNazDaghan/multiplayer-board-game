#include "CircularLinkedList.h"
#include "InputUtils.h"
#include <climits>
#include <ostream>
#include <stdexcept>

CircularLinkedList::~CircularLinkedList() { clear(); }
int CircularLinkedList::add(const std::string& rawName) {
    const std::string name = InputUtils::trim(rawName);
    if (!InputUtils::validName(name)) throw std::invalid_argument("Name must contain 1-80 bytes and no control characters.");
    if (nextId == INT_MAX) throw std::overflow_error("ID capacity reached; reset the game.");
    PlayerNode* node = new PlayerNode{nextId, name, nullptr};
    if (!head) {
        head = tail = current = previous = node;
        node->next = node;
    } else {
        node->next = head;
        tail->next = node;
        if (current == head) previous = node;
        tail = node;
    }
    ++playerCount;
    return nextId++; // IDs are never reused until clear; no duplicate scan.
}
const PlayerNode* CircularLinkedList::search(int id) const {
    const PlayerNode* node = head;
    for (std::size_t i = 0; i < playerCount; ++i, node = node->next)
        if (node->id == id) return node;
    return nullptr;
}
bool CircularLinkedList::remove(int id) {
    PlayerNode* node = head;
    PlayerNode* predecessor = tail;
    for (std::size_t i = 0; i < playerCount; ++i) {
        if (node->id == id) {
            // Reuse the single deletion routine; setup edits restart at head.
            current = node;
            previous = predecessor;
            eliminateCurrent();
            restart();
            return true;
        }
        predecessor = node;
        node = node->next;
    }
    return false;
}
void CircularLinkedList::restart() noexcept { current = head; previous = tail; }
void CircularLinkedList::advance(unsigned steps) noexcept {
    if (!current) return;
    for (unsigned i = 0; i < steps; ++i) {
        previous = current;
        current = current->next;
    }
}
void CircularLinkedList::eliminateCurrent() noexcept {
    if (!current) return;
    PlayerNode* victim = current;
    if (playerCount == 1) {
        head = tail = current = previous = nullptr;
    } else {
        PlayerNode* successor = victim->next;
        previous->next = successor;
        if (victim == head) head = successor;
        if (victim == tail) tail = previous;
        current = successor;
        tail->next = head;
    }
    --playerCount;
    delete victim; // No pointer is read through victim after this line.
}
void CircularLinkedList::display(std::ostream& out, bool fromCurrent) const {
    if (empty()) { out << "[empty]\n"; return; }
    const PlayerNode* start = fromCurrent ? current : head;
    const PlayerNode* node = start;
    for (std::size_t i = 0; i < playerCount; ++i, node = node->next)
        out << node->name << " (#" << node->id << ") -> ";
    out << "[Back to " << start->name << "]\n";
}
bool CircularLinkedList::validate() const noexcept {
    if (!playerCount) return !head && !tail && !current && !previous;
    if (!head || !tail || !current || !previous || tail->next != head) return false;
    const PlayerNode* node = head;
    bool foundCurrent = false, foundPrevious = false;
    for (std::size_t i = 0; i < playerCount; ++i) {
        if (!node || (i > 0 && node == head)) return false;
        foundCurrent |= node == current;
        foundPrevious |= node == previous;
        if (i == playerCount - 1 && node != tail) return false;
        node = node->next;
    }
    return node == head && foundCurrent && foundPrevious && previous->next == current;
}
void CircularLinkedList::clear() noexcept {
    // Break the circle once; ordinary linear destruction cannot loop forever.
    if (tail) tail->next = nullptr;
    while (head) {
        PlayerNode* successor = head->next;
        delete head;
        head = successor;
    }
    tail = current = previous = nullptr;
    playerCount = 0;
    nextId = 1;
}

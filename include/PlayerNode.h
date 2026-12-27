#pragma once
#include <string>

struct PlayerNode {
    int id;
    std::string name;
    PlayerNode* next;
};

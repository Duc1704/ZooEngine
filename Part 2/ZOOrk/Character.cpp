#include "Character.h"

Character::Character(const std::string &n, const std::string &d) : GameObject(n, d) {}

std::string Character::talk() const {
    return getName() + " has nothing to say.";
}

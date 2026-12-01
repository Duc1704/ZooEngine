#include "Player.h"

#include <algorithm>
#include <sstream>
#include <utility>

Player *Player::playerInstance = nullptr;

void Player::setCurrentRoom(Room* room) {
    currentRoom = room;
}

Room* Player::getCurrentRoom() const {
    return currentRoom;
}

void Player::addItem(std::shared_ptr<Item> item) {
    if (item != nullptr) {
        inventory.push_back(std::move(item));
    }
}

void Player::removeItem(const std::string &itemName) {
    inventory.erase(std::remove_if(inventory.begin(), inventory.end(),
                                   [&itemName](const std::shared_ptr<Item> &item) {
                                       return item->getName() == itemName;
                                   }),
                    inventory.end());
}

std::shared_ptr<Item> Player::getItem(const std::string &itemName) {
    for (const auto &item: inventory) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}

std::shared_ptr<Item> Player::retrieveItem(const std::string &itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> item = *it;
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}

bool Player::hasItem(const std::string &itemName) {
    return getItem(itemName) != nullptr;
}

std::string Player::listInventory() const {
    if (inventory.empty()) {
        return "Your inventory is empty.";
    }

    std::stringstream output;
    output << "You are carrying: ";
    for (size_t i = 0; i < inventory.size(); ++i) {
        output << inventory[i]->getName();
        if (i < inventory.size() - 1) {
            output << ", ";
        }
    }
    return output.str();
}

#include "NullPassage.h"
#include "Room.h"

#include <algorithm>
#include <sstream>
#include <utility>

Room::Room(const std::string &n, const std::string &d) : Location(n, d) {
    enterCommand = std::make_shared<RoomDefaultEnterCommand>(this);
}

Room::Room(const std::string &n, const std::string &d, std::shared_ptr<Command> c) : Location(n, d, std::move(c)) {}

void Room::addItem(std::shared_ptr<Item> item) {
    if (item != nullptr) {
        items.push_back(std::move(item));
    }
}

void Room::removeItem(const std::string &itemName) {
    items.erase(std::remove_if(items.begin(), items.end(),
                               [&itemName](const std::shared_ptr<Item> &item) {
                                   return item->getName() == itemName;
                               }),
                items.end());
}

std::shared_ptr<Item> Room::getItem(const std::string &itemName) {
    for (const auto &item: items) {
        if (item->getName() == itemName) {
            return item;
        }
    }
    return nullptr;
}

std::shared_ptr<Item> Room::retrieveItem(const std::string &itemName) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getName() == itemName) {
            std::shared_ptr<Item> item = *it;
            items.erase(it);
            return item;
        }
    }
    return nullptr;
}

std::string Room::listItems() const {
    if (items.empty()) {
        return "There are no items here.";
    }

    std::stringstream output;
    output << "Items here: ";
    for (size_t i = 0; i < items.size(); ++i) {
        output << items[i]->getName();
        if (i < items.size() - 1) {
            output << ", ";
        }
    }
    return output.str();
}

void Room::addCharacter(std::shared_ptr<Character> character) {
    if (character != nullptr) {
        characters.push_back(std::move(character));
    }
}

void Room::removeCharacter(const std::string &characterName) {
    characters.erase(std::remove_if(characters.begin(), characters.end(),
                                    [&characterName](const std::shared_ptr<Character> &character) {
                                        return character->getName() == characterName;
                                    }),
                     characters.end());
}

std::shared_ptr<Character> Room::getCharacter(const std::string &characterName) {
    for (const auto &character: characters) {
        if (character->getName() == characterName) {
            return character;
        }
    }
    return nullptr;
}


std::string Room::listCharacters() const {
    if (characters.empty()) {
        return "There is no one else here.";
    }

    std::stringstream output;
    output << "Characters here: ";
    for (size_t i = 0; i < characters.size(); ++i) {
        output << characters[i]->getName();
        if (i < characters.size() - 1) {
            output << ", ";
        }
    }
    return output.str();
}

void Room::addPassage(const std::string &direction, std::shared_ptr<Passage> p) {
    passageMap[direction] = std::move(p);
}

void Room::removePassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        passageMap.erase(direction);
    }
}

std::shared_ptr<Passage> Room::getPassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        return passageMap[direction];
    } else {
        std::cout << "It is impossible to go " << direction << "!\n";
        return std::make_shared<NullPassage>(this);
    }
}

std::string Room::listExits() const {
    if (passageMap.empty()) {
        return "There are no obvious exits.";
    }

    std::stringstream output;
    output << "Exits: ";
    size_t count = 0;
    for (const auto &passage: passageMap) {
        output << passage.first;
        if (count < passageMap.size() - 1) {
            output << ", ";
        }
        ++count;
    }
    return output.str();
}

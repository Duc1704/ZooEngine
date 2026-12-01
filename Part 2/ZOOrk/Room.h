#ifndef ZOORK_ROOM_H
#define ZOORK_ROOM_H

#include "Character.h"
#include "RoomDefaultEnterCommand.h"
#include "Item.h"
#include "Location.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class Passage;

class Room : public Location {
public:
    Room(const std::string &, const std::string &);

    Room(const std::string &, const std::string &, std::shared_ptr<Command>);

    void addItem(std::shared_ptr<Item> item);

    void removeItem(const std::string &itemName);

    std::shared_ptr<Item> getItem(const std::string &itemName);

    std::shared_ptr<Item> retrieveItem(const std::string &itemName);

    std::string listItems() const;

    void addCharacter(std::shared_ptr<Character> character);

    void removeCharacter(const std::string &characterName);

    std::shared_ptr<Character> getCharacter(const std::string &characterName);

    std::string listCharacters() const;

    void addPassage(const std::string &, std::shared_ptr<Passage>);

    void removePassage(const std::string &);

    std::shared_ptr<Passage> getPassage(const std::string &);

    std::string listExits() const;

protected:
    std::vector<std::shared_ptr<Item>> items;
    std::vector<std::shared_ptr<Character>> characters;
    std::map<std::string, std::shared_ptr<Passage>> passageMap;
};


#endif 

#include "RoomDefaultEnterCommand.h"
#include "Passage.h"
#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "ZOOrkEngine.h"

int main() {
    std::shared_ptr<Room> start = std::make_shared<Room>("start-room",
                           "You are standing in an open field west of a white house, with a boarded front door.\n");

    std::shared_ptr<Room> south_of_house = std::make_shared<Room>("south-of-house",
                                    "You are facing the south side of a white house. There is no door here, and all the windows are barred.\n");

    std::shared_ptr<Room> behind_house = std::make_shared<Room>("behind-house",
                                  "You are behind the white house. A path leads into the forest to the east. A small window is slightly ajar.\n");

    std::shared_ptr<Room> kitchen = std::make_shared<Room>("kitchen",
                                  "You are in a dusty kitchen. Broken plates cover the floor and a cold fireplace sits in the corner.\n");

    std::shared_ptr<Room> living_room = std::make_shared<Room>("living-room",
                                  "You are in the living room. Old furniture is covered with white sheets.\n");

    std::shared_ptr<Room> library = std::make_shared<Room>("library",
                                  "You are in a quiet library. Tall shelves of old books reach almost to the ceiling.\n");

    std::shared_ptr<Room> cellar = std::make_shared<Room>("cellar",
                                  "You are in a dark cellar. The air smells damp and the stone walls are cold.\n");

    std::shared_ptr<Room> attic = std::make_shared<Room>("attic",
                                  "You are in a cramped attic filled with dusty boxes and spider webs.\n");

    std::shared_ptr<Room> forest_path = std::make_shared<Room>("forest-path",
                                  "You are on a narrow forest path. Trees crowd around you and the house is west.\n");

    std::shared_ptr<Room> garden = std::make_shared<Room>("garden",
                                  "You are in an overgrown garden. Wild flowers and weeds cover the ground.\n");

    // Items for look, take, drop, and inventory testing.
    start->addItem(std::make_shared<Item>("map", "A faded map showing the rooms around the old house."));
    south_of_house->addItem(std::make_shared<Item>("stone", "A small smooth stone. It feels strangely warm."));
    behind_house->addItem(std::make_shared<Item>("key", "A rusty key. It looks like it might open something old."));
    kitchen->addItem(std::make_shared<Item>("apple", "A surprisingly fresh red apple."));
    living_room->addItem(std::make_shared<Item>("lamp", "An old brass lamp. It might be useful in dark places."));
    library->addItem(std::make_shared<Item>("book", "A heavy book about forgotten adventures."));
    cellar->addItem(std::make_shared<Item>("rope", "A strong rope coiled neatly on the floor."));
    attic->addItem(std::make_shared<Item>("coin", "A tarnished silver coin."));
    forest_path->addItem(std::make_shared<Item>("stick", "A sturdy walking stick from the forest floor."));
    garden->addItem(std::make_shared<Item>("flower", "A bright blue flower growing among the weeds."));

    // Ten-room map.
    Passage::createBasicPassage(start.get(), south_of_house.get(), "south", true);
    Passage::createBasicPassage(south_of_house.get(), behind_house.get(), "east", true);
    Passage::createBasicPassage(behind_house.get(), kitchen.get(), "in", true);
    Passage::createBasicPassage(kitchen.get(), living_room.get(), "west", true);
    Passage::createBasicPassage(living_room.get(), library.get(), "north", true);
    Passage::createBasicPassage(living_room.get(), cellar.get(), "down", true);
    Passage::createBasicPassage(living_room.get(), attic.get(), "up", true);
    Passage::createBasicPassage(behind_house.get(), forest_path.get(), "east", true);
    Passage::createBasicPassage(forest_path.get(), garden.get(), "south", true);
    Passage::createBasicPassage(garden.get(), south_of_house.get(), "west", true);

    ZOOrkEngine zoork(start);

    zoork.run();

    return 0;
}

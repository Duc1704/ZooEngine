#include "ZOOrkEngine.h"

#include <algorithm>
#include <cctype>
#include <utility>

ZOOrkEngine::ZOOrkEngine(std::shared_ptr<Room> start) {
    player = Player::instance();
    player->setCurrentRoom(start.get());
    player->getCurrentRoom()->enter();
}

void ZOOrkEngine::run() {
    while (!gameOver) {
        std::cout << "> ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            gameOver = true;
            break;
        }

        std::vector<std::string> words = tokenizeString(input);
        if (words.empty()) {
            continue;
        }

        std::string command = words[0];
        std::vector<std::string> arguments(words.begin() + 1, words.end());

        if (command == "go") {
            handleGoCommand(arguments);
        } else if ((command == "look") || (command == "inspect")) {
            handleLookCommand(arguments);
        } else if ((command == "take") || (command == "get")) {
            handleTakeCommand(arguments);
        } else if (command == "drop") {
            handleDropCommand(arguments);
        } else if ((command == "inventory") || (command == "inv") || (command == "i")) {
            handleInventoryCommand(arguments);
        } else if (command == "talk") {
            handleTalkCommand(arguments);
        } else if (command == "quit") {
            handleQuitCommand(arguments);
        } else {
            std::cout << "I don't understand that command.\n";
        }
    }
}

void ZOOrkEngine::handleGoCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Go where?\n";
        return;
    }

    std::string direction;
    if (arguments[0] == "n" || arguments[0] == "north") {
        direction = "north";
    } else if (arguments[0] == "s" || arguments[0] == "south") {
        direction = "south";
    } else if (arguments[0] == "e" || arguments[0] == "east") {
        direction = "east";
    } else if (arguments[0] == "w" || arguments[0] == "west") {
        direction = "west";
    } else if (arguments[0] == "u" || arguments[0] == "up") {
        direction = "up";
    } else if (arguments[0] == "d" || arguments[0] == "down") {
        direction = "down";
    } else {
        direction = arguments[0];
    }

    Room* currentRoom = player->getCurrentRoom();
    auto passage = currentRoom->getPassage(direction);
    if (dynamic_cast<NullPassage*>(passage.get())) {
        return;
    }
    player->setCurrentRoom(passage->getTo());
    passage->enter();
}

void ZOOrkEngine::handleLookCommand(std::vector<std::string> arguments) {
    Room* currentRoom = player->getCurrentRoom();

    if (arguments.empty()) {
        std::cout << currentRoom->getDescription();
        if (!currentRoom->getDescription().empty() && currentRoom->getDescription().back() != '\n') {
            std::cout << "\n";
        }
        std::cout << currentRoom->listItems() << "\n";
        std::cout << currentRoom->listCharacters() << "\n";
        std::cout << currentRoom->listExits() << "\n";
        return;
    }

    std::string target = combineArguments(arguments);

    std::shared_ptr<Item> roomItem = currentRoom->getItem(target);
    if (roomItem != nullptr) {
        std::cout << roomItem->getDescription() << "\n";
        return;
    }

    std::shared_ptr<Item> carriedItem = player->getItem(target);
    if (carriedItem != nullptr) {
        std::cout << carriedItem->getDescription() << "\n";
        return;
    }

    std::shared_ptr<Character> character = currentRoom->getCharacter(target);
    if (character != nullptr) {
        std::cout << character->getDescription() << "\n";
        return;
    }

    std::cout << "You do not see a " << target << " here.\n";
}

void ZOOrkEngine::handleTakeCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Take what?\n";
        return;
    }

    std::string itemName = combineArguments(arguments);
    Room* currentRoom = player->getCurrentRoom();
    std::shared_ptr<Item> item = currentRoom->retrieveItem(itemName);

    if (item == nullptr) {
        std::cout << "There is no " << itemName << " here to take.\n";
        return;
    }

    player->addItem(item);
    std::cout << "You take the " << itemName << ".\n";
}

void ZOOrkEngine::handleDropCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Drop what?\n";
        return;
    }

    std::string itemName = combineArguments(arguments);
    std::shared_ptr<Item> item = player->retrieveItem(itemName);

    if (item == nullptr) {
        std::cout << "You are not carrying a " << itemName << ".\n";
        return;
    }

    player->getCurrentRoom()->addItem(item);
    std::cout << "You drop the " << itemName << ".\n";
}

void ZOOrkEngine::handleInventoryCommand(std::vector<std::string> arguments) {
    std::cout << player->listInventory() << "\n";
}


void ZOOrkEngine::handleTalkCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Talk to whom?\n";
        return;
    }

    if (!arguments.empty() && arguments[0] == "to") {
        arguments.erase(arguments.begin());
    }
    if (arguments.empty()) {
        std::cout << "Talk to whom?\n";
        return;
    }
    std::string characterName = combineArguments(arguments);
    Room* currentRoom = player->getCurrentRoom();
    std::shared_ptr<Character> character = currentRoom->getCharacter(characterName);

    if (character == nullptr) {
        std::cout << "There is no " << characterName << " here to talk to.\n";
        return;
    }

    std::cout << character->talk() << "\n";
}

void ZOOrkEngine::handleQuitCommand(std::vector<std::string> arguments) {
    std::string input;
    std::cout << "Are you sure you want to QUIT?\n> ";
    std::getline(std::cin, input);
    std::string quitStr = makeLowercase(input);

    if (quitStr == "y" || quitStr == "yes") {
        gameOver = true;
    }
}

std::vector<std::string> ZOOrkEngine::tokenizeString(const std::string &input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ' ')) {
        if (!token.empty()) {
            tokens.push_back(makeLowercase(token));
        }
    }

    return tokens;
}

std::string ZOOrkEngine::makeLowercase(std::string input) {
    std::string output = std::move(input);
    std::transform(output.begin(), output.end(), output.begin(), ::tolower);

    return output;
}

std::string ZOOrkEngine::combineArguments(const std::vector<std::string> &arguments) {
    std::stringstream output;
    for (size_t i = 0; i < arguments.size(); ++i) {
        output << arguments[i];
        if (i < arguments.size() - 1) {
            output << " ";
        }
    }
    return output.str();
}

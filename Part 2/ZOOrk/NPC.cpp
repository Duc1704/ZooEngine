#include "NPC.h"

NPC::NPC(const std::string &name, const std::string &description, const std::string &dialogue)
        : Character(name, description), dialogue(dialogue) {}

std::string NPC::talk() const {
    return getName() + " says: \"" + dialogue + "\"";
}

std::string NPC::getDialogue() const {
    return dialogue;
}

void NPC::setDialogue(const std::string &newDialogue) {
    dialogue = newDialogue;
}

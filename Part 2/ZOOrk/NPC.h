#ifndef ZOORK_NPC_H
#define ZOORK_NPC_H

#include "Character.h"
#include <string>

class NPC : public Character {
public:
    NPC(const std::string &name, const std::string &description, const std::string &dialogue);

    std::string talk() const override;

    std::string getDialogue() const;

    void setDialogue(const std::string &dialogue);

private:
    std::string dialogue;
};

#endif //ZOORK_NPC_H

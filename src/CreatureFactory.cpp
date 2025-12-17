#include "CreatureFactory.h"
#include "Warrior.h"
#include "Mage.h"
#include "Beast.h"
#include <stdexcept>

std::unique_ptr<Creature> CreatureFactory::createCreature(CreatureClass c, const std::string& name, int hp, int atk, int def) {
    if (name.empty()) throw std::invalid_argument("Name cannot be empty.");
    if (hp <= 0 || hp > 200) throw std::invalid_argument("HP must be between 1 and 200.");
    if (atk <= 0 || atk > 50) throw std::invalid_argument("ATK must be between 1 and 50.");
    if (def < 0 || def > 40) throw std::invalid_argument("DEF must be between 0 and 40.");

    switch (c) {
        case CreatureClass::Warrior: return std::make_unique<Warrior>(name, hp, atk, def);
        case CreatureClass::Mage: return std::make_unique<Mage>(name, hp, atk, def);
        case CreatureClass::Beast: return std::make_unique<Beast>(name, hp, atk, def);
        default: throw std::invalid_argument("Unknown creature class.");
    }
}

#include "Warrior.h"
#include <iostream>

Warrior::Warrior(const std::string& name, int hp, int atk, int def)
    : Creature(name, hp, atk, def, CreatureClass::Warrior, AbilityType::PowerStrike),
      armor_(def / 2) {}

int Warrior::useAbility(int turn, bool verbose) {
    // Every 3rd turn: PowerStrike (big hit). Otherwise sometimes Shield (reduces next hit via defense buff simulation).
    if (turn % 3 == 0) {
        if (verbose) std::cout << name_ << " uses PowerStrike!\n";
        return atk_ + 8; // extra damage
    }
    // Shield: represented as a small self-heal (morale) + minor defense effect (not persisted, but gives small benefit).
    if (turn % 2 == 0) {
        if (verbose) std::cout << name_ << " raises Shield!\n";
        hp_ = std::min(maxHp_, hp_ + 6);
        return 0;
    }
    return 0;
}

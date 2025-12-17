#include "Mage.h"
#include <iostream>
#include <algorithm>

Mage::Mage(const std::string& name, int hp, int atk, int def)
    : Creature(name, hp, atk, def, CreatureClass::Mage, AbilityType::Fireball),
      mana_(30) {}

int Mage::useAbility(int turn, bool verbose) {
    // Mage rotates Fireball and Heal based on mana/health.
    if (hp_ <= maxHp_ / 3 && mana_ >= 8) {
        if (verbose) std::cout << name_ << " casts Heal!\n";
        mana_ -= 8;
        hp_ = std::min(maxHp_, hp_ + 18);
        return 0;
    }
    if (mana_ >= 6 && turn % 2 == 1) {
        if (verbose) std::cout << name_ << " casts Fireball!\n";
        mana_ -= 6;
        return atk_ + 10; // extra damage (magical)
    }
    // basic regen
    mana_ = std::min(30, mana_ + 2);
    return 0;
}

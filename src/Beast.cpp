#include "Beast.h"
#include <iostream>
#include <algorithm>

Beast::Beast(const std::string& name, int hp, int atk, int def)
    : Creature(name, hp, atk, def, CreatureClass::Beast, AbilityType::Rage),
      rage_(0) {}

int Beast::useAbility(int turn, bool verbose) {
    // Rage increases as HP drops; every 2 turns Beast may burst.
    int missing = maxHp_ - hp_;
    rage_ = std::min(50, rage_ + missing / 10);

    if (turn % 2 == 0 && rage_ >= 10) {
        int bonus = std::min(20, rage_ / 2);
        rage_ -= 10;
        if (verbose) std::cout << name_ << " unleashes Rage burst!\n";
        return atk_ + bonus;
    }
    return 0;
}

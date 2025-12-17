#ifndef WARRIOR_H
#define WARRIOR_H

#include "Creature.h"

class Warrior : public Creature {
    int armor_; // extra mitigation on certain turns
public:
    Warrior(const std::string& name, int hp, int atk, int def);

    DamageType basicAttackType() const override { return DamageType::Physical; }
    int useAbility(int turn, bool verbose) override; // PowerStrike or Shield
};

#endif

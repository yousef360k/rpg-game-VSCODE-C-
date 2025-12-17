#ifndef MAGE_H
#define MAGE_H

#include "Creature.h"

class Mage : public Creature {
    int mana_;
public:
    Mage(const std::string& name, int hp, int atk, int def);

    DamageType basicAttackType() const override { return DamageType::Magical; }
    int useAbility(int turn, bool verbose) override; // Fireball or Heal
};

#endif

#ifndef BEAST_H
#define BEAST_H

#include "Creature.h"

class Beast : public Creature {
    int rage_; // builds as HP drops
public:
    Beast(const std::string& name, int hp, int atk, int def);

    DamageType basicAttackType() const override { return DamageType::Physical; }
    int useAbility(int turn, bool verbose) override; // Rage burst
};

#endif

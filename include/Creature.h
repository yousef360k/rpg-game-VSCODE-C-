#ifndef CREATURE_H
#define CREATURE_H

#include <string>
#include <ostream>
#include "Enums.h"

class Creature {
protected:
    std::string name_;
    int maxHp_;
    int hp_;
    int atk_;
    int def_;
    CreatureClass class_;
    AbilityType ability_;

public:
    Creature(std::string name, int hp, int atk, int def, CreatureClass c, AbilityType a);
    virtual ~Creature() = default;

    // getters
    const std::string& name() const { return name_; }
    int hp() const { return hp_; }
    int maxHp() const { return maxHp_; }
    int atk() const { return atk_; }
    int def() const { return def_; }
    CreatureClass creatureClass() const { return class_; }
    AbilityType abilityType() const { return ability_; }

    bool isAlive() const { return hp_ > 0; }

    // core behavior
    virtual DamageType basicAttackType() const = 0;
    virtual int useAbility(int turn, bool verbose) = 0; // returns extra damage (or negative for healing)
    virtual void takeDamage(int dmg, DamageType type, bool verbose);

    // utility
    virtual int powerRating() const; // used for comparisons

    friend std::ostream& operator<<(std::ostream& os, const Creature& c);
    friend bool operator>(const Creature& a, const Creature& b) { return a.powerRating() > b.powerRating(); }
    friend bool operator<(const Creature& a, const Creature& b) { return a.powerRating() < b.powerRating(); }
};

#endif

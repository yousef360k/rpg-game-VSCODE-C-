#include "Creature.h"
#include <algorithm>
#include <cmath>
#include <iostream>

Creature::Creature(std::string name, int hp, int atk, int def, CreatureClass c, AbilityType a)
    : name_(std::move(name)), maxHp_(hp), hp_(hp), atk_(atk), def_(def), class_(c), ability_(a) {}

void Creature::takeDamage(int dmg, DamageType type, bool verbose) {
    // Simple mitigation: defense reduces physical more than magical.
    double mitigation = 0.0;
    if (type == DamageType::Physical) mitigation = def_ * 0.7;
    else if (type == DamageType::Magical) mitigation = def_ * 0.3;
    else mitigation = 0.0; // True damage ignores defense.

    int finalDmg = std::max(0, (int)std::round(dmg - mitigation));
    hp_ = std::max(0, hp_ - finalDmg);

    if (verbose) {
        std::cout << name_ << " takes " << finalDmg << " " << toString(type) << " damage. (HP " << hp_ << "/" << maxHp_ << ")\n";
    }
}

int Creature::powerRating() const {
    // A simple rating for display/comparison.
    return (maxHp_ * 2) + (atk_ * 5) + (def_ * 3);
}

std::ostream& operator<<(std::ostream& os, const Creature& c) {
    os << c.name_ << " [" << toString(c.class_) << "] "
       << "HP " << c.hp_ << "/" << c.maxHp_
       << " | ATK " << c.atk_
       << " | DEF " << c.def_
       << " | Ability " << toString(c.ability_);
    return os;
}

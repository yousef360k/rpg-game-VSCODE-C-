#ifndef ENUMS_H
#define ENUMS_H

#include <string>

enum class CreatureClass { Warrior = 1, Mage = 2, Beast = 3 };
enum class AbilityType { PowerStrike = 1, Fireball = 2, Rage = 3, Heal = 4, Shield = 5 };
enum class DamageType { Physical = 1, Magical = 2, TrueDamage = 3 };

inline std::string toString(CreatureClass c) {
    switch (c) {
        case CreatureClass::Warrior: return "Warrior";
        case CreatureClass::Mage: return "Mage";
        case CreatureClass::Beast: return "Beast";
        default: return "Unknown";
    }
}

inline std::string toString(AbilityType a) {
    switch (a) {
        case AbilityType::PowerStrike: return "PowerStrike";
        case AbilityType::Fireball: return "Fireball";
        case AbilityType::Rage: return "Rage";
        case AbilityType::Heal: return "Heal";
        case AbilityType::Shield: return "Shield";
        default: return "Unknown";
    }
}

inline std::string toString(DamageType d) {
    switch (d) {
        case DamageType::Physical: return "Physical";
        case DamageType::Magical: return "Magical";
        case DamageType::TrueDamage: return "TrueDamage";
        default: return "Unknown";
    }
}

#endif

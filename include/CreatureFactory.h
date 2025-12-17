#ifndef CREATURE_FACTORY_H
#define CREATURE_FACTORY_H

#include <memory>
#include <string>
#include "Creature.h"

class CreatureFactory {
public:
    // Throws std::invalid_argument on invalid stats.
    static std::unique_ptr<Creature> createCreature(CreatureClass c, const std::string& name, int hp, int atk, int def);
};

#endif

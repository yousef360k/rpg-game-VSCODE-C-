#ifndef BATTLE_SYSTEM_H
#define BATTLE_SYSTEM_H

#include <string>
#include "Creature.h"

struct BattleResult {
    std::string winnerName;
    std::string loserName;
    int turns;
};

class BattleSystem {
public:
    static BattleResult battle(Creature& a, Creature& b, bool verbose, const std::string& logFile);
};

#endif

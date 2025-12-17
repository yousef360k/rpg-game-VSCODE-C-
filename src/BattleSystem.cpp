#include "BattleSystem.h"
#include "FileManager.h"
#include <iostream>
#include <random>
#include <sstream>

static int roll(int lo, int hi) {
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(rng);
}

BattleResult BattleSystem::battle(Creature& a, Creature& b, bool verbose, const std::string& logFile) {
    int turn = 1;
    if (verbose) {
        std::cout << "\n=== BATTLE START ===\n";
        std::cout << a << "\n" << b << "\n\n";
    }
    FileManager::appendBattleLog(logFile, "=== BATTLE START: " + a.name() + " vs " + b.name() + " ===");

    while (a.isAlive() && b.isAlive() && turn <= 50) {
        // A attacks B
        int bonusA = a.useAbility(turn, verbose);
        int dmgA = std::max(1, a.atk() + roll(0, 4) + bonusA);
        DamageType typeA = (bonusA > 0 && a.creatureClass() == CreatureClass::Mage) ? DamageType::Magical : a.basicAttackType();
        if (verbose) std::cout << "\nTurn " << turn << ": " << a.name() << " attacks!\n";
        b.takeDamage(dmgA, typeA, verbose);

        // log line
        {
            std::ostringstream oss;
            oss << "Turn " << turn << ": " << a.name() << " -> " << b.name()
                << " for " << dmgA << " (" << toString(typeA) << ")"
                << " | " << b.name() << " HP " << b.hp() << "/" << b.maxHp();
            FileManager::appendBattleLog(logFile, oss.str());
        }

        if (!b.isAlive()) break;

        // B attacks A
        int bonusB = b.useAbility(turn, verbose);
        int dmgB = std::max(1, b.atk() + roll(0, 4) + bonusB);
        DamageType typeB = (bonusB > 0 && b.creatureClass() == CreatureClass::Mage) ? DamageType::Magical : b.basicAttackType();
        if (verbose) std::cout << "\nTurn " << turn << ": " << b.name() << " attacks!\n";
        a.takeDamage(dmgB, typeB, verbose);

        {
            std::ostringstream oss;
            oss << "Turn " << turn << ": " << b.name() << " -> " << a.name()
                << " for " << dmgB << " (" << toString(typeB) << ")"
                << " | " << a.name() << " HP " << a.hp() << "/" << a.maxHp();
            FileManager::appendBattleLog(logFile, oss.str());
        }

        ++turn;
    }

    std::string winner = a.isAlive() ? a.name() : b.name();
    std::string loser  = a.isAlive() ? b.name() : a.name();

    FileManager::appendBattleLog(logFile, "=== BATTLE END: Winner=" + winner + " Turns=" + std::to_string(turn-1) + " ===");

    if (verbose) {
        std::cout << "\n=== BATTLE END ===\nWinner: " << winner << "\nTurns: " << (turn-1) << "\n";
    }

    return {winner, loser, turn-1};
}

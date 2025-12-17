/*
Program Name: RPG Creature Battle Simulator
Author: yousef kanas
Date last updated: 12/13/2025
Purpose: A turn-based console RPG battle simulator demonstrating OOP, inheritance, polymorphism,
operator overloading, exception handling, STL containers, enums, and file I/O.
*/

#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <stdexcept>
#include <algorithm>

#include "Enums.h"
#include "Creature.h"
#include "CreatureFactory.h"
#include "FileManager.h"
#include "BattleSystem.h"
#include "Validation.h"

static const std::string CREATURE_FILE = "data/creatures.csv";
static const std::string LOG_FILE = "data/battle_log.txt";

static void printMenu() {
    std::cout << "\n==== RPG Creature Battle Simulator ====\n"
              << "1) Create Creature\n"
              << "2) List Creatures\n"
              << "3) Battle Two Creatures\n"
              << "4) Save Creatures to File\n"
              << "5) Load Creatures from File\n"
              << "6) Exit\n";
}

static void listCreatures(const std::vector<std::unique_ptr<Creature>>& creatures) {
    if (creatures.empty()) {
        std::cout << "No creatures created yet.\n";
        return;
    }
    std::cout << "\n-- Creature List --\n";
    for (size_t i = 0; i < creatures.size(); ++i) {
        std::cout << (i + 1) << ") " << *creatures[i] << " | Power=" << creatures[i]->powerRating() << "\n";
    }
}

static CreatureClass askClass() {
    std::cout << "\nChoose class:\n1) Warrior\n2) Mage\n3) Beast\n";
    int c = readIntInRange("Selection: ", 1, 3);
    return static_cast<CreatureClass>(c);
}

int main() {
    std::vector<std::unique_ptr<Creature>> creatures;      // Data Structure #1: vector (collection)
    std::map<std::string, size_t> indexByName;             // Data Structure #2: map (fast lookup)

    while (true) {
        printMenu();
        int choice = readIntInRange("Select: ", 1, 6);

        try {
            if (choice == 1) {
                CreatureClass cls = askClass();
                std::string name = readNonEmptyLine("Creature name: ");
                int hp  = readIntInRange("HP (1-200): ", 1, 200);
                int atk = readIntInRange("ATK (1-50): ", 1, 50);
                int def = readIntInRange("DEF (0-40): ", 0, 40);

                if (indexByName.count(name)) {
                    throw std::invalid_argument("A creature with that name already exists.");
                }

                auto c = CreatureFactory::createCreature(cls, name, hp, atk, def);
                creatures.push_back(std::move(c));
                indexByName[name] = creatures.size() - 1;

                std::cout << "Creature created!\n";
            }
            else if (choice == 2) {
                listCreatures(creatures);
            }
            else if (choice == 3) {
                if (creatures.size() < 2) {
                    throw std::runtime_error("Create at least two creatures first.");
                }
                listCreatures(creatures);
                int a = readIntInRange("Choose creature A (number): ", 1, (int)creatures.size()) - 1;
                int b = readIntInRange("Choose creature B (number): ", 1, (int)creatures.size()) - 1;
                if (a == b) throw std::invalid_argument("Choose two different creatures.");

                // For fairness, we battle copies so stored creatures aren't permanently damaged.
                // (Demonstrates re-loading from file is consistent; also keeps navigation clear.)
                // We'll do a quick save/load style copy by writing stats and recreating.
                auto A = CreatureFactory::createCreature(creatures[a]->creatureClass(), creatures[a]->name(),
                                                        creatures[a]->maxHp(), creatures[a]->atk(), creatures[a]->def());
                auto B = CreatureFactory::createCreature(creatures[b]->creatureClass(), creatures[b]->name(),
                                                        creatures[b]->maxHp(), creatures[b]->atk(), creatures[b]->def());

                std::cout << "\nVerbose battle output?\n1) Yes\n2) No\n";
                int vb = readIntInRange("Selection: ", 1, 2);
                bool verbose = (vb == 1);

                BattleResult result = BattleSystem::battle(*A, *B, verbose, LOG_FILE);
                std::cout << "Winner: " << result.winnerName << " | Loser: " << result.loserName
                          << " | Turns: " << result.turns << "\n";
                std::cout << "Battle saved to: " << LOG_FILE << "\n";
            }
            else if (choice == 4) {
                FileManager::saveCreatures(CREATURE_FILE, creatures);
                std::cout << "Saved to: " << CREATURE_FILE << "\n";
            }
            else if (choice == 5) {
                creatures = FileManager::loadCreatures(CREATURE_FILE);
                indexByName.clear();
                for (size_t i = 0; i < creatures.size(); ++i) {
                    indexByName[creatures[i]->name()] = i;
                }
                std::cout << "Loaded from: " << CREATURE_FILE << "\n";
            }
            else if (choice == 6) {
                std::cout << "Goodbye!\n";
                break;
            }
        }
        catch (const std::exception& ex) {
            std::cout << "ERROR: " << ex.what() << "\n";
        }
    }

    return 0;
}

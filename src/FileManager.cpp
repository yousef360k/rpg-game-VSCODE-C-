#include "FileManager.h"
#include "CreatureFactory.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

void FileManager::saveCreatures(const std::string& filename, const std::vector<std::unique_ptr<Creature>>& creatures) {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Could not open file for writing: " + filename);

    out << "class,name,hp,atk,def\n";
    for (const auto& c : creatures) {
        out << (int)c->creatureClass() << ","
            << c->name() << ","
            << c->maxHp() << ","
            << c->atk() << ","
            << c->def() << "\n";
    }
}

std::vector<std::unique_ptr<Creature>> FileManager::loadCreatures(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw std::runtime_error("Could not open file for reading: " + filename);

    std::vector<std::unique_ptr<Creature>> creatures;
    std::string line;
    std::getline(in, line); // header

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;

        std::getline(ss, token, ','); int cls = std::stoi(token);
        std::getline(ss, token, ','); std::string name = token;
        std::getline(ss, token, ','); int hp = std::stoi(token);
        std::getline(ss, token, ','); int atk = std::stoi(token);
        std::getline(ss, token, ','); int def = std::stoi(token);

        creatures.push_back(CreatureFactory::createCreature((CreatureClass)cls, name, hp, atk, def));
    }
    return creatures;
}

void FileManager::appendBattleLog(const std::string& filename, const std::string& logLine) {
    std::ofstream out(filename, std::ios::app);
    if (!out) throw std::runtime_error("Could not open log file: " + filename);
    out << logLine << "\n";
}

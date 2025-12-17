#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include "Creature.h"

class FileManager {
public:
    // Creature file format: class,name,hp,atk,def
    static void saveCreatures(const std::string& filename, const std::vector<std::unique_ptr<Creature>>& creatures);
    static std::vector<std::unique_ptr<Creature>> loadCreatures(const std::string& filename);
    static void appendBattleLog(const std::string& filename, const std::string& logLine);
};

#endif

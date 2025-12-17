# RPG Creature Battle Simulator (CSCI 201 Final Project)

## How to build (VS Code / g++)
From the project root folder:

```bash
g++ -std=c++17 -I include src/*.cpp -o RPGSim
```

## How to run
```bash
./RPGSim
```

## Files created
- `data/creatures.csv` (when you save creatures)
- `data/battle_log.txt` (battle log appended each battle)

## Requirements checklist
- 4+ classes: Creature, Warrior, Mage, Beast, CreatureFactory, FileManager, BattleSystem (+Validation)
- OOP: inheritance + polymorphism (virtual methods)
- Operator overloading: `<<`, `<`, `>` on Creature
- Exceptions: invalid input, file errors, duplicate names, battle errors
- File I/O: save/load creatures + battle log
- Enumerations: CreatureClass, AbilityType, DamageType
- Data Structures: `vector` and `map`
- Modular approach: separate headers and .cpp files
- Clear navigation: menu-driven console UI

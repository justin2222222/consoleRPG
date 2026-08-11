// functies.h
#pragma once

#ifndef consoleGame_HPP
#define consoleGame_HPP
#define PDC_NCMOUSE

#include <iostream>

#include <nlohmann/json.hpp>
#include <curses.h>

#include <fstream>
#include <array>
#include <vector>
#include <cctype>
#include <string>
#include <limits>
#include <stdlib.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <random>
#include <iomanip>
#include <chrono>
#include <thread>
#include <unordered_map>
#include <functional>
#include <memory>
#include <variant>
#include <map>
#include <filesystem>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

struct structSearcher;
extern std::vector<std::unique_ptr<structSearcher>> gamedataBase;

inline void wait(int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

using json = nlohmann::json;

struct structSearcher
{
    virtual ~structSearcher() = default;
    virtual bool matches(const std::string& searchItem) const = 0;  
};

struct character:public structSearcher
{
    std::string name;
    int hpMax;
    int attack;
    std::optional<std::string> startingAbility;

    bool matches(const std::string& searchItem) const override {
        return name == searchItem;
    }
};

struct enemy:public structSearcher
{
    std::string name;
    int hpMax;
    int attack;
    int goldReward;
    int difficultyIndicator;
    std::string faction;
    std::string region;

    bool matches(const std::string& searchItem) const override {
        return name == searchItem;
    }
};

struct action
{
    std::string nameOfAction;
    std::string resultOfAction;
};

struct location:public structSearcher
{
    std::string name;
    std::string description;
    std::vector<action> possibleActions;
    int rarity;
    int proximity;
    bool beenHere;

    bool matches(const std::string& searchItem) const override {
        return name == searchItem;
    }
};

struct ability :public structSearcher
{
    std::string name;
    std::string effect;
    int amount;
    std::string special;
    int specialAmount;

    bool matches(const std::string& searchItem) const override {
        return name == searchItem;
    }
};

struct item :public structSearcher
{
    std::string name;
    std::string bonus;
    int value;
    int price;
    bool rebuyable;
    std::optional<bool> bought;

    bool matches(const std::string& searchItem) const override {
        return name == searchItem;
    }
};

struct quest
{
    std::string name;
    std::string description;
    std::string type;
    int targetAmount;
    bool completed;
    std::string rewardType;
    int rewardAmount;
};

inline void from_json(const nlohmann::json& j, enemy& c) {
    c.name = j.at("name").get<std::string>();
    c.hpMax = j.at("hpMax").get<int>();
    c.attack = j.at("attack").get<int>();
    c.goldReward = j.at("goldReward").get<int>();
    c.difficultyIndicator = j.at("difficultyIndicator").get<int>();
    c.faction = j.at("faction").get<std::string>();
    c.region = j.at("region").get<std::string>();
}
//JSON custom loader
inline void from_json(const nlohmann::json& j, character& c) {
    c.name = j.at("name").get<std::string>();
    c.hpMax = j.at("hpMax").get<int>();
    c.attack = j.at("attack").get<int>();

    if (j.contains("startingAbility") && !j["startingAbility"].is_null()) {
        c.startingAbility = j.at("startingAbility").get<std::string>();
    }
    else {
        c.startingAbility = std::nullopt;
    }
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(action, nameOfAction, resultOfAction)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(location, name, description, possibleActions, rarity, proximity, beenHere)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ability, name, effect, amount, special, specialAmount)
inline void from_json(const nlohmann::json& j, item& c) {
    c.name = j.at("name").get<std::string>();
    c.bonus = j.at("bonus").get<std::string>();
    c.value = j.at("value").get<int>();
    c.price = j.at("price").get<int>();
    c.rebuyable = j.at("rebuyable").get<bool>();

    if (j.contains("bought") && !j["bought"].is_null()) {
        c.bought = j.at("bought").get<bool>();
    }
    else {
        c.bought = std::nullopt;
    }
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(quest, name, description, type, targetAmount, completed, rewardType, rewardAmount)

extern character player;

extern int shopChoiceInt;

static std::vector<std::string> yesOrNo =
{
    "Yes",
    "No"
};

extern std::map<std::string, int*> valueAndStatConnector;
extern std::map<std::string, std::function<void()>> abilityAttributeAssigner;
//extern std::map<std::string, int*> factionAssigner;
//extern std::map<std::string, int*> regionAssigner;

struct colorPixel {
    short fgColor = -1;
    short bgColor = -1;
    bool transparent = true;
};

struct sprite {
    int width = 0;
    int height = 0;
    std::vector<std::vector<colorPixel>> pixels;
};

struct ColorRGB { int r; int g; int b; short ncursesId; };

const ColorRGB ANSI_PALETTE[16] = {
    {0, 0, 0, COLOR_BLACK},          // 0: Zwart
    {128, 0, 0, COLOR_RED},          // 1: Rood
    {0, 128, 0, COLOR_GREEN},        // 2: Groen
    {128, 128, 0, COLOR_YELLOW},      // 3: Geel
    {0, 0, 128, COLOR_BLUE},         // 4: Blauw
    {128, 0, 128, COLOR_MAGENTA},    // 5: Magenta
    {0, 128, 128, COLOR_CYAN},       // 6: Cyaan
    {192, 192, 192, COLOR_WHITE},    // 7: Lichtgrijs
    {128, 128, 128, COLOR_BLACK},    // 8: Donkergrijs (Bright Black)
    {255, 0, 0, COLOR_RED},          // 9: Felrood
    {0, 255, 0, COLOR_GREEN},        // 10: Felgroen
    {255, 255, 0, COLOR_YELLOW},     // 11: Felgeel
    {0, 0, 255, COLOR_BLUE},         // 12: Felblauw
    {255, 0, 255, COLOR_MAGENTA},   // 13: Felmagenta
    {0, 255, 255, COLOR_CYAN},      // 14: Felcyaan
    {255, 255, 255, COLOR_WHITE}     // 15: Wit
};

class gameManager
{
public:
    void startGame();
    uint32_t seedValue;
    std::vector<char> charPossibilities;

    std::vector<enemy> enemies;
    std::vector<character> characters;
    std::vector<location> locations;
    int proximityCounter;

    std::map<std::string, std::function<void()>> locationActions;
    std::vector<item> items;

    std::vector<quest> quests;
    std::vector<quest> activeQuests;
    quest currentLocationQuests;

    std::vector<ability> abilities;
    std::vector<ability> knownAbilities;
    std::vector<ability> equippedAbilities;

    int currentAbilityAmount;
    int currentAbilitySpecialAmount;
    ability newAbility;

    std::string currentRegion;
    std::vector<enemy*> availableEnemies;
    enemy currentCombatEnemy;

    int playerCurrentHP = 1;
    int playerCurrentGold = 0;
    int currentCombatEnemyCurrentHP = 1;


    float soulCounter = 0;

    bool leaving = false;
private:

};

class setupAndUtility
{ 
public:
    setupAndUtility(gameManager& manager) : gm(manager) {}

    void vectorCreation(size_t);
    char correctInput(int menuStartY, std::function<void()> onRender = nullptr, std::optional<int> answerLength = 1);
    void printAscii(const std::string& fileName);
    void yesOrNoFunction();
    int seedIteration(int divisionAmount);
    void unlockAbility(ability ewAbility);
    void setConsoleOutputUTF8();

    template <typename T, typename storage>
    void addToDataBase(storage& source)
    {
        for (const auto& stuff : source)
        {
            gamedataBase.push_back(std::make_unique<T>(stuff));
        }
    }

    template <typename T>
    std::vector<T*> filterGameData(const std::vector<std::unique_ptr<structSearcher>>& source,
        std::function<bool(const T*)> predicate)
    {
        std::vector<T*> results;
        for (const auto& item : source) {
            // typecast to T
            if (T* derived = dynamic_cast<T*>(item.get())) {
                // matching type
                if (predicate(derived)) {
                    results.push_back(derived);
                }
            }
        }
        return results;
    }

private:
    gameManager& gm;
};

class mainGameLoop
{
public:
    mainGameLoop(gameManager& manager) : gm(manager) {}

    void mainLoop();
    int multipleWaySplit(int);
    void splitOptions(int);
    std::vector<location*> createLocationSample();
private:
    gameManager& gm;

    void locationSampler();
};

class gameDataCreation
{
public:
    gameDataCreation(gameManager& manager) : gm(manager) {}

    void gameDataGenerator();
    void loadEnemies();
    void loadCharacters();
    void loadLocations();
    void loadAbilities();
    void loadItems();
    void loadQuests();
    void setseed();
    void setClass();
    void locationAction();
    void unorderedMapMaker();

private:
    gameManager& gm;
};

class combat 
{
public:
    combat(gameManager& manager) : gm(manager) {}

    void basicCombat();
    std::vector<enemy*> createEnemySample();
    void abilityDamage(int damageOfAbility);
    void abilitySoulScream(int soulScreamAmount);
    void abilityDoT(int duration);
private:
    gameManager& gm;

    void selectEnemy();
    void combatTurn();
    void playerCombatTurn(bool& playerBlocking);
    void enemyIntent();
    void enemyCombatTurn();
    void endTurnEffects();
};

class activities
{
public:
    activities(gameManager& manager) : gm(manager) {}

    void shopEntry();
    void canPlayerBuy(int shopChoice, const std::vector<item*>& buyableItems);
    void leaveFunction();
    void getQuest(quest questName);
private:
    gameManager& gm;
};

class drawing
{
public:
    short getClosestColor(unsigned char r, unsigned char g, unsigned char b);
    void drawSprite(int startX, int startY, const sprite& sprite);
    sprite loadPNG(const std::string& filePath, int frameX, int frameY, int frameWidth, int frameHeight);
    void clearArea(int startX, int startY, int width, int height);
private:

};
#endif
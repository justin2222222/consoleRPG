#include "consoleGame.hpp"

std::vector<std::unique_ptr<structSearcher>> gamedataBase;

uint32_t seedStart;

std::vector<action> actions;
character player;

std::map<std::string, int*> valueAndStatConnector;
std::map < std::string, std::function<void()>> abilityAttributeAssigner;
std::map<std::string, ability*> abilityAssigner;
std::map<std::string, quest*> questAssigner;
std::map<std::string, int*> factionAssigner;
std::map<std::string, int*> regionAssigner;

std::string region;
std::string faction;

void gameDataCreation::gameDataGenerator()
{
    setupAndUtility util(gm);
    gamedataBase.reserve(gamedataBase.size() + gm.characters.size()+gm.enemies.size()+gm.locations.size()+gm.items.size());

    util.addToDataBase<character>(gm.characters);
    util.addToDataBase<enemy>(gm.enemies);
    util.addToDataBase<location>(gm.locations);
    util.addToDataBase<item>(gm.items);

    printw("succesfully loaded %zu items to database. \n", gamedataBase.size());
    refresh();
}

void gameDataCreation::loadEnemies()
{
    std::ifstream file("JSON/enemies.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");
    }
    json j;
    file >> j;

    gm.enemies = j.get<std::vector<enemy>>();

    for (const auto& c : gm.enemies) {
        printw("Succesfully loaded enemies: %s (max HP: %d) \n",c.name.c_str(), c.hpMax);
        refresh();
        wait(20);
    }
    clear();
    refresh();
}

void gameDataCreation::loadCharacters()
{
    setupAndUtility util(gm);

    std::ifstream file("JSON/characters.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");;
    }

    json j;
    file >> j;

    gm.characters = j.get<std::vector<character>>();
    size_t amountOfCharacters = gm.characters.size();

    util.vectorCreation(amountOfCharacters);

    for (const auto& c : gm.characters) {
        printw("Succesfully loaded characters: %s", c.name.c_str());
        attron(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));
        printw("(max HP : % d) \n", c.hpMax);
        attroff(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));
        wait(20);
        refresh();
    }
    clear();
    refresh();
}

void gameDataCreation::loadLocations()
{
    setupAndUtility util(gm);

    std::ifstream file("JSON/locations.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");;
    }

    json j;
    file >> j;

    gm.locations = j.get<std::vector<location>>();
    size_t amountOfLocations = gm.locations.size();

    util.vectorCreation(amountOfLocations);

    for (const auto& c : gm.locations) {
        printw("Succesfully loaded locations: %s\n",c.name.c_str());
        wait(20);
    }
    clear();
    refresh();
}

void gameDataCreation::loadAbilities()
{
    setupAndUtility util(gm);

    std::ifstream file("JSON/abilities.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");;
    }

    json j;
    file >> j;

    gm.abilities = j.get<std::vector<ability>>();
    size_t amountOfAbilities = gm.abilities.size();

    util.vectorCreation(amountOfAbilities);

    for (const auto& c : gm.abilities) {
        printw("Succesfully loaded abilities: %s\n", c.name.c_str());
        wait(40);
        refresh();
    }
    for (auto& ab : gm.abilities) {
        abilityAssigner[ab.name] = &ab;
    }
    clear();
    refresh();
}

void gameDataCreation::loadItems()
{
    std::ifstream file("JSON/items.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");;
    }
    json j;
    file >> j;

    gm.items = j.get<std::vector<item>>();

    for (const auto& c : gm.items) {
        printw("Succesfully loaded items : %s (bonus type : %i) \n", c.name.c_str(), c.bonus.c_str());
        wait(40);
        refresh();
    }
    clear();
    refresh();
}

void gameDataCreation::loadQuests()
{
    std::ifstream file("JSON/quests.json");

    if (!file.is_open()) {
        throw std::runtime_error("Can't find JSON file!");;
    }
    json j;
    file >> j;

    gm.quests = j.get<std::vector<quest>>();

    for (const auto& c : gm.quests) {
        printw("Succesfully loaded quests: %s (quest type: %s) \n", c.name.c_str(), c.type.c_str());
        wait(40);
        refresh();
    }
    for (auto& ab : gm.quests) {
        questAssigner[ab.name] = &ab;
    }
    clear();
    refresh();
}


void gameDataCreation::setseed()
{
    setupAndUtility util(gm);

    printw("custom seed?\n");
    refresh();

    int menuStartY, dummyX;
    getyx(stdscr, menuStartY, dummyX);

    util.yesOrNoFunction();

    drawing spriteDraw;

    std::vector<sprite> walkAnimation;
    for (int x = 0; x < 8; ++x) {
        walkAnimation.push_back(
            spriteDraw.loadPNG("graphics/WizardFrames.png", x, 0, 16, 16)
        );
    }
    refresh();

    bool running = true;
    int currentFrame = 0;

    auto lastFrameTime = std::chrono::steady_clock::now();
    const std::chrono::milliseconds frameDelay(500);
    auto renderStep = [&]() {
        // 1. Update animatie-frame
        auto currentTime = std::chrono::steady_clock::now();
        if (currentTime - lastFrameTime >= frameDelay) {
            currentFrame = (currentFrame + 1) % walkAnimation.size();
            lastFrameTime = currentTime;
        }

        // 2. Teken scherm
        spriteDraw.clearArea(10, 10, 16, 16);
        spriteDraw.drawSprite(10, 10, walkAnimation[currentFrame]);
        refresh();
        };

        if (util.correctInput(menuStartY, renderStep) == 'A')
        {
            printw("Enter seed (8 numbers)\n");
            refresh();
            echo();
            scanw("%d", &gm.seedValue);
            noecho();
        }
        else {
            std::random_device dev;
            std::mt19937 rng(dev());
            std::uniform_int_distribution<std::mt19937::result_type> dist6(1, 99999999);

            gm.seedValue = dist6(rng);
        }

        auto currentTime = std::chrono::steady_clock::now();
        if (currentTime - lastFrameTime >= frameDelay) {
            currentFrame = (currentFrame + 1) % walkAnimation.size();
            lastFrameTime = currentTime;
        }

        spriteDraw.drawSprite(10, 10, walkAnimation[currentFrame]);
        refresh();
        napms(16);

    printw("Seed:%08d\n", gm.seedValue);
    refresh();

    if(gm.seedValue==11111111)
    {
        gm.playerCurrentGold = 100000;
    }
    seedStart = gm.seedValue;
    clear();
    refresh();
}

void gameDataCreation::setClass()
{
    setupAndUtility util(gm);

    util.vectorCreation(gm.characters.size());
    printw("Choose a character:\n");

    int menuStartY, menuStartX;
    getyx(stdscr, menuStartY, menuStartX);

    std::vector<int> currentMenuYposition{ 0 };

    drawing spriteDraw;

    for (int i = 0; i < gm.charPossibilities.size(); i++)
    {
        int currentY, currentX;
        getyx(stdscr, currentY, currentX);
        printw("%i", currentY);
        currentMenuYposition.push_back(currentY);

        printw("%c. %s", gm.charPossibilities[i], gm.characters[i].name.c_str());

        attron(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));
        printw(" [ max HP: %d", gm.characters[i].hpMax);
        attroff(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));

        attron(COLOR_PAIR((COLOR_BLUE * 16) + COLOR_BLACK + 1));
        printw(" | ATK: %d", gm.characters[i].attack);

        printw("]\n");
        attroff(COLOR_PAIR((COLOR_BLUE * 16) + COLOR_BLACK + 1));

        std::string currentCharacter = "graphics/" + gm.characters[i].name + "Frames.png";

        if (std::filesystem::exists(currentCharacter))
        {
            spriteDraw.drawSprite( 0, currentY + 1, spriteDraw.loadPNG(currentCharacter, 0, 0, 16, 16));
            printw("\n");
        }
        else
        {
            for (int i = 0; i < 8; i++)
            {
                printw("\n");
            }
        }
    }
    refresh();
    char playerChoice = util.correctInput(menuStartY, {}, 9);

    int characterChoiceInt = static_cast<int>(playerChoice) - 'A';

    printw("You chose: %s \n", gm.characters[characterChoiceInt].name.c_str());
    refresh();

    player = gm.characters[characterChoiceInt];

    if (player.startingAbility.has_value())
    {
        util.unlockAbility(*abilityAssigner[player.startingAbility.value()]);
    }

    gm.playerCurrentHP = player.hpMax;
}

void gameDataCreation::locationAction()
{  
    gm.locationActions = 
    {
        {"basicCombat", [=]() {combat currentFight(gm); currentFight.basicCombat(); }},
        { "shopEntry", [=]() {activities activity(gm); activity.shopEntry(); }},
        {"leave", [=]() {activities activity(gm); activity.leaveFunction(); }},
        {"getQuest", [=]() {activities activity(gm); activity.getQuest(gm.currentLocationQuests); }}
    };
}

void gameDataCreation::unorderedMapMaker()
{
    valueAndStatConnector =
    {
        {"hp", &player.hpMax},
        {"attack", &player.attack}
    };

    abilityAttributeAssigner =
    {
        {"damage",  [=]() {combat currentFight(gm); currentFight.abilityDamage(gm.currentAbilityAmount); }},
        {"soulScream",  [=]() {combat currentFight(gm); currentFight.abilitySoulScream(gm.currentAbilitySpecialAmount); }},
        {"burn", [=]() {combat currentFight(gm); currentFight.abilityDoT(gm.currentAbilitySpecialAmount); }}
    };
    /*
    factionAssigner =
    {
        {"city", }
    };
    regionAssigner =
    {
        {"street", }
    };
    */
}

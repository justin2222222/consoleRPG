#include "consoleGame.hpp"


void setupAndUtility::setConsoleOutputUTF8()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void setupAndUtility::printAscii(const std::string& fileName)
{
    std::string path = "graphics/" + fileName;
    std::ifstream file(path);

    if (!file) {
        mvprintw(0, 0, "ERROR: Can't find %s!", path.c_str());
        refresh();
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        printw("%s\n", line.c_str());
    }

    refresh();
}

void setupAndUtility::vectorCreation(size_t amountOfChoices)
{
    gm.charPossibilities.resize(amountOfChoices);
    for (int i = 0; i < amountOfChoices; i++)
    {
        gm.charPossibilities[i] = static_cast<char>('A' + i);;
    }
}

char  setupAndUtility::correctInput(int menuStartY, std::function<void()> onRender, std::optional<int> answerLength)
{
    bool succesfulInput = false;
    while (true)
    {
        if (onRender) {
            onRender();
        }
        move(5, 0);
        int input = getch();

        if (input == ERR) {
            continue;
        }

        if (input == KEY_MOUSE)
        {
            MEVENT event;
            if (getmouse(&event) != OK)
                continue;

            if (!(event.bstate & BUTTON1_CLICKED))
                continue;

            int row = event.y - menuStartY;

            int maxRows = gm.charPossibilities.size() * answerLength.value();;

            if (row >= 0 && row < maxRows)
            {
                timeout(-1);
                clear();
                refresh();
                int answer = row / answerLength.value();
                return gm.charPossibilities[answer];
            }
        }

        char inputUpper = std::toupper(static_cast<unsigned char>(input));

        for (int i = 0; i < gm.charPossibilities.size(); i++)
        {
            if (inputUpper != gm.charPossibilities[i])
            {
                if (i == gm.charPossibilities.size() - 1)
                {
                    attron(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));
                    mvprintw(7, 30, "Please enter an available value.");
                    attroff(COLOR_PAIR((COLOR_RED * 16) + COLOR_BLACK + 1));
                    refresh();
                    succesfulInput = false;
                }
            }
            else
            {
                succesfulInput = true;
                timeout(-1);
                clear();
                refresh();
                return inputUpper;
            }
        }
    }
}

void setupAndUtility::yesOrNoFunction()
{
    setupAndUtility util(gm);
    util.vectorCreation(yesOrNo.size());

    int menuStartY, dummyX;
    getyx(stdscr, menuStartY, dummyX);

    for (int i = 0; i < yesOrNo.size(); i++)
    {
        printw("%c. %s \n", gm.charPossibilities[i], yesOrNo[i].c_str());
        refresh();
    }
}

int setupAndUtility::seedIteration(int divisionAmount)
{
    gm.seedValue= (gm.seedValue * 1664525) + 1013904223; //Definitely didn't steal this
    double seedDivision;
    seedDivision = gm.seedValue / 4294967296.0; //divide by max uint_32 value
    int randomizedOutput;
    randomizedOutput = seedDivision * divisionAmount;
    return randomizedOutput;
}

void setupAndUtility::unlockAbility(ability newAbility)
{
    gm.equippedAbilities.push_back(newAbility);
}
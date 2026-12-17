#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>
#include <Windows.h>

using namespace std;

struct Character
{
    string name;
    string location;

    bool npc = false;
    bool hostile = false;

    bool player = false;
    int level = 0;
    bool dragonSlayer = false;

    bool frozen = false;
    bool burning = false;

    bool enemy = false;
    bool defeated = false;
};


Character createCharacter(string name,
    bool npc = false,
    string location = "",
    bool hostile = false,
    bool player = false,
    int level = 0,
    bool dragonSlayer = false,
    bool frozen = false,
    bool burning = false,
    bool enemy = false,
    bool defeated = false)
{
    Character x;

    x.name = name;
    x.npc = npc;
    x.location = location;
    x.hostile = hostile;
    x.player = player;
    x.level = level;
    x.dragonSlayer = dragonSlayer;
    x.frozen = frozen;
    x.burning = burning;
    x.enemy = enemy;
    x.defeated = defeated;

    return x;
}

bool Rule1(const vector<Character>& characters)
{
    return all_of(characters.begin(), characters.end(),
        [](const Character& x) {
            return !x.npc || x.location != "Тёмный лес" || x.hostile;
        });
}

bool Rule2(const vector<Character>& characters)
{
    return any_of(characters.begin(), characters.end(),
        [](const Character& x) {
            return x.player && x.level >= 100 && x.dragonSlayer;
        });
}

bool Rule3(const vector<Character>& characters)
{
    return !any_of(characters.begin(), characters.end(),
        [](const Character& x) {
            return x.frozen && x.burning;
        });
}

bool Rule4(const vector<Character>& characters)
{
    return !all_of(characters.begin(), characters.end(),
        [](const Character& x) {
            return !x.enemy || x.defeated;
        });
}

int main()
{

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    
    vector<Character> test1;

    assert(Rule1(test1) == true);
    assert(Rule2(test1) == false);
    assert(Rule3(test1) == true);
    assert(Rule4(test1) == false);

    // тест2
    vector<Character> test2 = {
        createCharacter("NPC", true, "Тёмный лес", true),
        createCharacter("Hero", false, "", false, true, 100, true),
        createCharacter("Mage", false, "", false, false, 0, false, true),
        createCharacter("Dragon", false, "", false, false, 0, false, false, false, true, false)
    };

    assert(Rule1(test2) == true);
    assert(Rule2(test2) == true);
    assert(Rule3(test2) == true);
    assert(Rule4(test2) == true);

    //тест 3. непись нарушает первое правило
    vector<Character> test3 = {
        createCharacter("NPC1", true, "Тёмный лес", false)
    };

    assert(Rule1(test3) == false);

    // тест 4 . неписи нарушают 1 правило
    vector<Character> test4 = {
        createCharacter("NPC1", true, "Тёмный лес", false),
        createCharacter("NPC2", true, "Тёмный лес", false),
        createCharacter("NPC3", true, "Тёмный лес", true)
    };

    assert(Rule1(test4) == false);

    //тест 5. перс не достиг макс лвла
    vector<Character> test5 = {
        createCharacter("Hero", false, "", false, true, 99, true)
    };

    assert(Rule2(test5) == false);

    //тест 6.перс достиг макс лвла
    vector<Character> test6 = {
        createCharacter("Hero", false, "", false, true, 100, true)
    };

    assert(Rule2(test6) == true);

    //тест7. перс имеет два статуса одновременно
    vector<Character> test7 = {
        createCharacter("Mage", false, "", false, false, 0, false, true, true)
    };

    assert(Rule3(test7) == false);

    //тест 8. все враги побеждены win победа
    vector<Character> test8 = {
        createCharacter("Enemy1", false, "", false, false, 0, false, false, false, true, true),
        createCharacter("Enemy2", false, "", false, false, 0, false, false, false, true, true)
    };

    assert(Rule4(test8) == false);

    // тест 9.один враг не побежден lose поражение
    vector<Character> test9
    {
        createCharacter("Enemy1", false, "", false, false, 0, false, false, false, true, true),
        createCharacter("Enemy2", false, "", false, false, 0, false, false, false, true, false)
    };

    assert(Rule4(test9) == true);

    cout << "все тесты пройдены" << endl;

    return 0;
} 
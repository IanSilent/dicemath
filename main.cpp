#include <iostream>
#include <vector>
#include <random>
#include <map>
#include <string>
#include <windows.h>

struct DieSpec {
    int count;
    int sides;
};

struct Modifier {
    int value;
};

struct RollSpec {
    DieSpec die;
    std::vector<Modifier> mods;
};

int rollDice(const RollSpec& spec, std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(1, spec.die.sides);
    int sum = 0;


    for (int i = 0; i < spec.die.count; i++) {
        sum += dist(rng);
    }


    for (size_t i = 0; i < spec.mods.size(); i++) {
        sum += spec.mods[i].value;
    }

    return sum;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    std::random_device rd;
    std::mt19937 rng(rd());


    std::vector<std::pair<std::string, RollSpec>> tests;

    RollSpec rs;

    rs.die = {1, 6};
    //rs.mods.push_back({2});
    tests.push_back({"1d6", rs});

    rs.die = {2, 6};
    tests.push_back({"2d6", rs});

    rs.die = {3, 6};
    tests.push_back({"3d6", rs});

    rs.die = {1, 10};
    tests.push_back({"1d10", rs});

    rs.die = {2, 10};
    tests.push_back({"2d10", rs});

    rs.die = {3, 10};
    tests.push_back({"3d10", rs});

    const int trials = 10000;

    for (size_t i = 0; i < tests.size(); i++) {
        std::string name = tests[i].first;
        RollSpec spec = tests[i].second;

        std::map<int,int> distMap;

        for (int t = 0; t < trials; t++) {
            int res = rollDice(spec, rng);
            distMap[res]++;
        }

        int maxCount = 0;
        for (std::map<int,int>::const_iterator it = distMap.begin(); it != distMap.end(); ++it) {
            if (it->second > maxCount) maxCount = it->second;
        }

        std::cout << "\n" << name << " " << trials << " бросков\n";
        for (std::map<int,int>::const_iterator it = distMap.begin(); it != distMap.end(); ++it) {
            int bar = (50 * it->second) / maxCount;
            std::cout << it->first << ":";
            for (int j = 0; j < bar; j++) std::cout << "#";
            std::cout << " (" << it->second << ")\n";
        }

        double expected = spec.die.count * (spec.die.sides + 1.0) / 2.0;
        for (size_t j = 0; j < spec.mods.size(); j++) {
            expected += spec.mods[j].value;
        }

        std::cout << "Матожидание: " << expected << "\n";
    }

    return 0;
}

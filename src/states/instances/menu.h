//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_MENU_HPP
#define NEOLSTG_MENU_HPP

#include "../../systems/assets.h"
#include <vector>
#include <string>

class GameManager;

class Menu {
private:
    Assets& assets;

    std::vector<std::string> options = {
        "Start",
        "Score",
        "Options",
        "Quit"
    };

    int selectedIndex = 0;

public:
    Menu(Assets& a) : assets(a) {}

    void Enter();
    void Update(float dt, GameManager& gm);
    void Draw();
};

#endif //NEOLSTG_MENU_HPP

//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_GAME_STATE_HPP
#define NEOLSTG_GAME_STATE_HPP

#include <stack>
#include <string>

#include "nlohmann/detail/value_t.hpp"

class StateManager;

class GameState {
public:
    virtual ~GameState() = default;
    virtual void Enter() {}
    virtual void Exit() {}
    virtual void Update(float dt, StateManager& sm) {}
    virtual void DrawOffscreen() {}
    virtual void Draw() {}
    virtual void Reset() {}
};

class StateManager {
public:
    bool quit = false;

    GameState* menu = nullptr;
    GameState* scoreboard = nullptr;
    GameState* settings = nullptr;
    GameState* playing = nullptr;
    GameState* pause = nullptr;
    GameState* game_over = nullptr;

    std::stack<GameState*> states;

    void SwitchState(GameState* newState);
    void PushState(GameState* newState);
    void PopState();

    void Update(float dt);
    void DrawOffscreen() const;
    void Draw() const;

    [[nodiscard]] std::string GetCurrentState() const;
};

#endif //NEOLSTG_GAME_STATE_HPP

//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_GAMESTATE_HPP
#define NEOLSTG_GAMESTATE_HPP
#include <stack>

class StateManager;

class GameState {
public:
    virtual ~GameState() = default;
    virtual void Enter() {}
    virtual void Exit() {}
    virtual void Update(float delta_t, StateManager& sm) {}
    virtual void Draw() {}
    virtual void Reset() {}
};

class StateManager {
public:
    bool quit = false;

    GameState* menu = nullptr;
    GameState* playing = nullptr;
    GameState* pause = nullptr;
    GameState* game_over = nullptr;

    std::stack<GameState*> states;

    void SwitchState(GameState* new_state);
    void PushState(GameState* new_state);
    void PopState();

    void Update(float delta_t);
    void Draw() const;
};

#endif //NEOLSTG_GAMESTATE_HPP

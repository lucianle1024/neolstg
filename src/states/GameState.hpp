//
// Created by lucianle1024 on 2/9/26.
//

#ifndef NEOLSTG_GAMESTATE_HPP
#define NEOLSTG_GAMESTATE_HPP

class StateManager;

class GameState {
public:
    virtual ~GameState() = default;
    virtual void Enter() {}
    virtual void Exit() {}
    virtual void Update(float delta_t, StateManager& sm) {}
    virtual void Draw() {}
};

class StateManager {
public:
    bool quit = false;

    GameState* current_state = nullptr;

    GameState* menu = nullptr;
    GameState* playing = nullptr;

    void SwitchState(GameState* new_state);
    void Update(float delta_t);
    void Draw() const;
};

#endif //NEOLSTG_GAMESTATE_HPP

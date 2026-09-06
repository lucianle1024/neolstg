//
// Created by lucianle1024 on 2/9/26.
//

#include "GameState.hpp"

void StateManager::SwitchState(GameState* new_state) {
    // Full transition: exit current, replace it
    if (!states.empty()) {
        states.top()->Exit();
        states.pop();
    }
    states.push(new_state);
    new_state->Enter();
}

void StateManager::PushState(GameState* new_state) {
    // Overlay: freeze current, push new on top
    states.push(new_state);
    new_state->Enter();
}

void StateManager::PopState() {
    // Remove overlay: no Enter() on what's below, it just resumes
    if (!states.empty()) {
        states.top()->Exit();
        states.pop();
    }
}

void StateManager::Update(float delta_t) {
    if (!states.empty()) {
        states.top()->Update(delta_t, *this);
    }
}

void StateManager::Draw() const {
    if (!states.empty()) {
        states.top()->Draw();
    }
}
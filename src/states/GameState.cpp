//
// Created by lucianle1024 on 2/9/26.
//

#include "GameState.hpp"

void StateManager::SwitchState(GameState* new_state) {
    if (current_state) current_state->Exit();
    current_state = new_state;
    if (current_state) current_state->Enter();
}

void StateManager::Update(float delta_t) {
    if (current_state != nullptr) current_state->Update(delta_t, *this);
}

void StateManager::Draw() const {
    if (current_state) current_state->Draw();
}
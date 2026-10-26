//
// Created by lucianle1024 on 2/9/26.
//

#include "game_state.hpp"

void StateManager::SwitchState(GameState* newState) {
    // Full transition: exit current, replace it
    if (!states.empty()) {
        states.top()->Exit();
        states.pop();
    }
    states.push(newState);
    newState->Enter();
}

void StateManager::PushState(GameState* newState) {
    // Overlay: freeze current, push new on top
    states.push(newState);
    newState->Enter();
}

void StateManager::PopState() {
    // Remove overlay: no Enter() on what's below, it just resumes
    if (!states.empty()) {
        states.top()->Exit();
        states.pop();
    }
}

void StateManager::Update(float dt) {
    if (!states.empty()) {
        states.top()->Update(dt, *this);
    }
}

void StateManager::Draw() const {
    if (!states.empty()) {
        if (states.top() == pause && playing != nullptr) {
            playing->Draw();
            pause->Draw();
        }
        else {
            states.top()->Draw();
        }
    }
}

void StateManager::DrawOffscreen() const {
    if (!states.empty()) {
        if (states.top() == pause && playing != nullptr) {
            playing->DrawOffscreen();
        }
        else {
            states.top()->DrawOffscreen();
        }
    }
}

std::string StateManager::GetCurrentState() const {
    if (states.empty()) return "none";
    GameState* currentState = states.top();
    if (currentState == menu) return "menu";
    if (currentState == scoreboard) return "scoreboard";
    if (currentState == settings) return "settings";
    if (currentState == playing) return "playing";
    if (currentState == pause) return "pause";
    if (currentState == game_over) return "game_over";
    return "unknown";
}
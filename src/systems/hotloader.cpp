//
// Created by lucianle1024 on 2/11/26.
//

#include "hotloader.h"

void Hotloader::Watch(const std::string &path, float checkInterval) {
    filePath = path;
    interval = checkInterval;
    timer = 0.0f;
    std::error_code ec;
    lastWriteTime = std::filesystem::last_write_time(filePath, ec);
}

bool Hotloader::HasChanged(float dt) {
    if (filePath.empty()) return false;

    timer += dt;
    if (timer < interval) return false;
    timer = 0.0f;

    std::error_code ec;
    auto currentWriteTime = std::filesystem::last_write_time(filePath, ec);
    if (!ec && currentWriteTime != lastWriteTime) {
        lastWriteTime = currentWriteTime;
        return true;
    }

    return false;
}
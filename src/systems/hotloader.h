//
// Created by lucianle1024 on 2/11/26.
//

#ifndef NEOLSTG_HOTLOADER_H
#define NEOLSTG_HOTLOADER_H

#include <filesystem>
#include <string>

class Hotloader {
private:
    std::string filePath;
    std::filesystem::file_time_type lastWriteTime{};
    float timer = 0.0f;
    float interval = 0.5f;

public:
    void Watch(const std::string& path, float checkInterval = 0.5f);
    bool HasChanged(float dt);
};

#endif //NEOLSTG_HOTLOADER_H

//
// Created by lucianle1024 on 3/9/26.
//

#ifndef NEOLSTG_ASSETS_H
#define NEOLSTG_ASSETS_H

#include <unordered_map>
#include <raylib.h>
#include <string>

class Assets {
private:
    std::unordered_map<std::string, Texture2D> textures;
    std::unordered_map<std::string, Font> fonts;

public:
    // Clean up all loaded assets when the manager is destroyed
    ~Assets();

    void LoadAllAssets();

    void CreateFlashTexture(const std::string& name, const std::string& path);

    void LoadTextureAsset(const std::string& name, const std::string& path);
    Texture2D GetTexture(const std::string& name);

    void LoadFontAsset(const std::string& name, const std::string& path);
    Font GetFont(const std::string& name);

    // Clear memory
    void Clear();
};

#endif //NEOLSTG_ASSETS_H

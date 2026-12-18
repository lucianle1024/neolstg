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
    std::unordered_map<std::string, Sound> sfx;
    std::unordered_map<std::string, Music> bgm;

    std::unordered_map<std::string, float> sfxCooldown;

    std::string currentBGM;

public:
    // Clean up all loaded assets when the manager is destroyed
    ~Assets();

    void LoadAllAssets();

    void CreateFlashTexture(const std::string& name, const std::string& path);

    void LoadTextureAsset(const std::string& name, const std::string& path);
    Texture2D GetTexture(const std::string& name);

    void LoadFontAsset(const std::string& name, const std::string& path);
    Font GetFont(const std::string& name);

    void LoadSFXAsset(const std::string& name, const std::string& path);
    Sound GetSFX(const std::string& name);
    void PlaySFX(const std::string& name, float cooldown = 0.0f);
    void UpdateSFX(float dt);

    void LoadBGMAsset(const std::string& name, const std::string& path);
    Music GetBGM(const std::string& name);
    void PlayBGM(const std::string& name, float start = 0.0f);
    void StopBGM();
    void UpdateBGM();
    const std::string& GetCurrentBGM() const;

    // Clear memory
    void Clear();
};

#endif //NEOLSTG_ASSETS_H

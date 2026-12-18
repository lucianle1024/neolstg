//
// Created by lucianle1024 on 3/9/26.
//

#include "assets.h"
#include <raylib.h>

Assets::~Assets() {
    Clear();
}

void Assets::LoadAllAssets() {
    // Fonts
    LoadFontAsset("custom_font_0", "assets/fonts/pc-9800.ttf");
    LoadFontAsset("custom_font_1", "assets/fonts/touhou98.ttf");

    // Textures - Object Sprites
    LoadTextureAsset("player_sheet", "assets/sprites/pl00.png");
    LoadTextureAsset("objects_sheet", "assets/sprites/objects.png");
    LoadTextureAsset("enemy_sheet", "assets/sprites/enemies.png");
    CreateFlashTexture("flash", "assets/sprites/enemies.png");
    LoadTextureAsset("chars_sheet", "assets/sprites/chars.png");

    // Textures - BG
    LoadTextureAsset("stage1_bg", "assets/bg/stage1.png");

    // SFX
    LoadSFXAsset("select", "assets/sfx/select00.wav");
    LoadSFXAsset("ok", "assets/sfx/ok00.wav");
    LoadSFXAsset("cancel", "assets/sfx/cancel00.wav");
    LoadSFXAsset("player_shoot", "assets/sfx/plst00.wav");
    LoadSFXAsset("enemy_hit", "assets/sfx/damage00.wav");
    LoadSFXAsset("enemy_dead", "assets/sfx/enep00.wav");
    LoadSFXAsset("player_dead", "assets/sfx/pldead00.wav");
    LoadSFXAsset("item_collect", "assets/sfx/item00.wav");
    LoadSFXAsset("enemy_shoot_test", "assets/sfx/tan01.wav");
    LoadSFXAsset("kira", "assets/sfx/kira00.wav");
    LoadSFXAsset("power0", "assets/sfx/power0.wav");

    // BGM
    LoadBGMAsset("menu", "assets/bgm/menu.mp3");
    LoadBGMAsset("stage1", "assets/bgm/stage1.mp3");
    LoadBGMAsset("stage2", "assets/bgm/stage2.mp3");
}

void Assets::CreateFlashTexture(const std::string& name, const std::string& path) {
    Image image = LoadImage(path.c_str());

    // Pixel manipulation for the flash
    ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Color* pixels = LoadImageColors(image);
    for (int i = 0; i < image.width * image.height; i++) {
        if (pixels[i].a > 0) {
            pixels[i].r = 255;
            pixels[i].g = 255;
            pixels[i].b = 255;
        }
    }
    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            ImageDrawPixel(&image, x, y, pixels[y * image.width + x]);
        }
    }

    // Save the flashed version into the dictionary
    textures[name] = LoadTextureFromImage(image);

    // Clean up temporary image data
    UnloadImageColors(pixels);
    UnloadImage(image);
}

void Assets::LoadTextureAsset(const std::string& name, const std::string& path) {
    if (textures.find(name) == textures.end()) {
        Texture2D texture = LoadTexture(path.c_str());
        textures[name] = texture;
    }
}

Texture2D Assets::GetTexture(const std::string& name) {
    if (textures.find(name) != textures.end()) {
        return textures[name];
    }

    return Texture2D{0}; // Return empty texture if not found
}

void Assets::LoadFontAsset(const std::string& name, const std::string& path) {
    if (fonts.find(name) == fonts.end()) {
        Font font = LoadFont(path.c_str());
        fonts[name] = font;
    }
}

Font Assets::GetFont(const std::string& name) {
    if (fonts.find(name) != fonts.end()) {
        return fonts[name];
    }

    return Font{0};
}

void Assets::LoadSFXAsset(const std::string& name, const std::string& path) {
    if (sfx.find(name) == sfx.end()) {
        Sound sound = LoadSound(path.c_str());
        sfx[name] = sound;
    }
}

Sound Assets::GetSFX(const std::string& name) {
    if (sfx.find(name) != sfx.end()) {
        return sfx[name];
    }

    return Sound{0};
}

void Assets::PlaySFX(const std::string& name, float cooldown) {
    if (sfx.find(name) == sfx.end()) return;

    if (cooldown > 0.0f) {
        float& currentCooldown = sfxCooldown[name];
        if (currentCooldown > 0.0f) {
            return;
        }
        currentCooldown = cooldown;
    }

    PlaySound(sfx[name]);
}

void Assets::UpdateSFX(float dt) {
    for (auto& [name, timer] : sfxCooldown) {
        if (timer > 0.0f) timer -= dt;
    }
}

void Assets::LoadBGMAsset(const std::string& name, const std::string& path) {
    if (bgm.find(name) == bgm.end()) {
        Music music = LoadMusicStream(path.c_str());
        bgm[name] = music;
    }
}

Music Assets::GetBGM(const std::string& name) {
    if (bgm.find(name) != bgm.end()) {
        return bgm[name];
    }

    return Music{0};
}

void Assets::PlayBGM(const std::string& name, float start) {
    // If it's already playing this exact track, do nothing
    if (currentBGM == name) return;

    // Stop the old track if another one is playing
    if (!currentBGM.empty() && bgm.find(currentBGM) != bgm.end()) {
        StopMusicStream(bgm[currentBGM]);
    }

    // Start the new track
    if (bgm.find(name) != bgm.end()) {
        currentBGM = name;
        PlayMusicStream(bgm[name]);
        if (start > 0.0f) {
            SeekMusicStream(bgm[name], start);
        }
    }
}

void Assets::StopBGM() {
    if (!currentBGM.empty() && bgm.find(currentBGM) != bgm.end()) {
        StopMusicStream(bgm[currentBGM]);
        currentBGM = "";
    }
}

void Assets::UpdateBGM() {                                  
    if (!currentBGM.empty() && bgm.find(currentBGM) != bgm.end()) { 
        UpdateMusicStream(bgm[currentBGM]);               
    }                                                       
}

const std::string& Assets::GetCurrentBGM() const {
    static constexpr std::string NONE = "none";
    if (currentBGM.empty()) return NONE;
    return currentBGM;
}

// Cleanup
void Assets::Clear() {
    for (auto& pair : textures) {
        UnloadTexture(pair.second);
    }
    textures.clear();

    for (auto& pair : fonts) {
        UnloadFont(pair.second);
    }
    fonts.clear();

    for (auto& pair : sfx) {
        UnloadSound(pair.second);
    }
    sfx.clear();

    for (auto& pair : bgm) {
        UnloadMusicStream(pair.second);
    }
    bgm.clear();
}

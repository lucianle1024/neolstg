//
// Created by lucianle1024 on 3/9/26.
//

#include "Assets.hpp"
#include <raylib.h>

Assets::~Assets() {
    Clear();
}

void Assets::LoadAllAssets() {
    LoadFontAsset("custom_font_0", "assets/fonts/pc-9800.ttf");

    LoadTextureAsset("player_sheet", "assets/sprites/pl00.png");
    LoadTextureAsset("objects_sheet", "assets/sprites/objects.png");
    Image enemy_image = LoadImage("assets/sprites/enemies.png");
    textures["enemy_sheet"] = LoadTextureFromImage(enemy_image);

    // Pixel manipulation for the flash 
    ImageFormat(&enemy_image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Color* pixels = LoadImageColors(enemy_image);
    for (int i = 0; i < enemy_image.width * enemy_image.height; i++) {                            
        if (pixels[i].a > 0) {                                                              
            pixels[i].r = 255;                                                              
            pixels[i].g = 255;                                                              
            pixels[i].b = 255;                                                              
        }                                                                                   
    }                                                                                       
    for (int y = 0; y < enemy_image.height; y++) {                                             
        for (int x = 0; x < enemy_image.width; x++) {                                          
            ImageDrawPixel(&enemy_image, x, y, pixels[y * enemy_image.width + x]);
        }                                                                                   
    }                                                                                       
                                                                                                
    // Save the flashed version into the dictionary                                         
    textures["flash"] = LoadTextureFromImage(enemy_image);
                                                                                                
    // Clean up temporary image data                                                        
    UnloadImageColors(pixels);
    UnloadImage(enemy_image);
}

// Textures
void Assets::LoadTextureAsset(const std::string& name, const std::string& file_name) {
    if (textures.find(name) == textures.end()) {
        Texture2D texture = LoadTexture(file_name.c_str());
        textures[name] = texture;
    }
}

Texture2D Assets::GetTexture(const std::string& name) {
    if (textures.find(name) != textures.end()) {
        return textures[name];
    }

    return Texture2D{0}; // Return empty texture if not found
}

// Fonts
void Assets::LoadFontAsset(const std::string& name, const std::string& file_name) {
    if (fonts.find(name) == fonts.end()) {
        Font font = LoadFont(file_name.c_str());
        fonts[name] = font;
    }
}

Font Assets::GetFont(const std::string& name) {
    if (fonts.find(name) != fonts.end()) {
        return fonts[name];
    }

    return Font{0};
}

// Cleanup
void Assets::Clear() {
    // Unload textures
    for (auto& pair : textures) {
        UnloadTexture(pair.second);
    }
    textures.clear();

    // Unload fonts
    for (auto& pair : fonts) {
        UnloadFont(pair.second);
    }
    fonts.clear();
}
//
// Created by lucianle1024 on 20/9/26.
//

#ifndef NEOLSTG_ITEM_DATA_H
#define NEOLSTG_ITEM_DATA_H

enum class ItemType {
    Placeholder,
    Power,
    Score
};

struct ItemTemplateInfo {
    int frame;
    float srcX, srcY, frameW, frameH, hitboxR;
};

struct Item {
    ItemType type = ItemType::Placeholder;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = -120.0f;
    float burstTime = 0.0f;
    float burstTimer = 0.0f;
};

struct ItemPool {
    static constexpr int MAX = 1024;
    Item items[MAX];
    int count = 0;
};

#endif //NEOLSTG_ITEM_DATA_H

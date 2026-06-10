#pragma once
#include "Screen.h"
#include "Item.h"
#include <vector>

enum class ShopType {
    Weapon = 1,
    Armor,
    Potion
};

class ShopScreen : public Screen {
private:
    ShopType type;
    std::string shopName;
    // 상점에서 판매할 아이템 목록을 들고 있게 합니다.
    std::vector<Item*> shopItems;

public:
    ShopScreen(ShopType shopType);
    virtual ~ShopScreen() override;

    // 상점 입장 시 실행될 메인 로직
    virtual void enter(ScreenManager& manager) override;
};
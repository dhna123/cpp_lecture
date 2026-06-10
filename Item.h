#pragma once
#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
protected:
    std::string name;
    uint32_t price;
    uint32_t rarity;

public:
    Item(std::string name, uint32_t price, uint32_t rarity);
    virtual ~Item() = default; // 상속을 위한 가상 소멸자 필수

    std::string getName() const;
    uint32_t getPrice() const;
    uint32_t getRarity() const;

    // 이후 장비 스탯을 다르게 출력하기 위한 가상 함수
    virtual void showInfo() const;
};

// ================= [무기 클래스 ] =================
class Weapon : public Item {
private:
    uint32_t atkBonus;

public:
    Weapon(std::string name, uint32_t price, uint32_t rarity, uint32_t atkBonus);
    uint32_t getAtkBonus() const;
    virtual void showInfo() const override;
};

// ================= [방어구 클래스 ] =================
class Armor : public Item {
private:
    uint32_t defBonus; // 방어구 추가 방어력

public:
    Armor(std::string name, uint32_t price, uint32_t rarity, uint32_t defBonus);
    uint32_t getDefBonus() const;
    virtual void showInfo() const override; // 오버라이딩
};

// ================= [ 소모품 클래스 ] =================
class Potion : public Item {
private:
    uint32_t healAmount; // 포션 HP 회복량

public:
    Potion(std::string name, uint32_t price, uint32_t rarity, uint32_t healAmount);
    uint32_t getHealAmount() const;
    virtual void showInfo() const override; // 오버라이딩
};


#endif // ITEM_H
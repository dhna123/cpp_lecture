#include "Item.h"
#include <iostream>

Item::Item(std::string name, uint32_t price, uint32_t rarity) : name(name), price(price), rarity(rarity) {}

std::string Item::getName() const { return name; }
uint32_t Item::getPrice() const { return price; }
uint32_t Item::getRarity() const { return rarity; }

void Item::showInfo() const {
    std::cout << name << " (가치: " << price << " Gold)";
}

// --- Weapon 구현 ---
Weapon::Weapon(std::string name, uint32_t price, uint32_t rarity, uint32_t atkBonus)
    : Item(name, price, rarity), atkBonus(atkBonus) {}

uint32_t Weapon::getAtkBonus() const { return atkBonus; }

void Weapon::showInfo() const {
    Item::showInfo(); // 부모의 기본 정보 출력 후
    std::cout << " [무기] 공격력 +" << atkBonus; // 무기 전용 스탯 추가 출력
}

// --- Armor 구현 ---
Armor::Armor(std::string name, uint32_t price, uint32_t rarity, uint32_t defBonus)
    : Item(name, price, rarity), defBonus(defBonus) {}

uint32_t Armor::getDefBonus() const { return defBonus; }

void Armor::showInfo() const {
    Item::showInfo();
    std::cout << " [방어구] 방어력 +" << defBonus;
}

// --- Potion 구현 ---
Potion::Potion(std::string name, uint32_t price, uint32_t rarity, uint32_t healAmount)
    : Item(name, price, rarity), healAmount(healAmount) {}

uint32_t Potion::getHealAmount() const { return healAmount; }

void Potion::showInfo() const {
    Item::showInfo();
    std::cout << " [소모품] 사용 시 HP " << healAmount << " 회복";
}



#pragma once
#ifndef ITEM_DATABASE_H
#define ITEM_DATABASE_H

#include "Item.h"
#include <vector>
#include <string>
/*
class ItemDatabase {
public:
    // 고유 번호(ID)를 주면 그에 맞는 새 아이템 객체를 생성해서 반환하는 static 함수들
    static Weapon* createWeapon(uint32_t id);
    static Armor* createArmor(uint32_t id);
    static Potion* createPotion(uint32_t id);
    // 데이터베이스 기반 무작위 아이템 생성 함수
    static Item* createRandomDropItem();
};*/

struct ItemInfo {
    uint32_t id;
    std::string type;   // "Weapon", "Armor", "Potion"
    std::string name;
    uint32_t price;
    uint32_t rarity;    // 0: COMMON, 1: RARE, 2: UNIQUE
    uint32_t value;     // 스탯값
};

class ItemDatabase {
private:
    //  프로그램 실행 시 자동으로 값이 채워질 마스터 테이블
    static const std::vector<ItemInfo> masterTable;

public:
    // ID를 주면 실제 객체(new)를 조립해서 반환하는 함수
    static Item* createItemById(uint32_t id);

    // 요청하신 확률 구조(5%, 30%, 65%)가 적용된 무작위 생성 함수
    static Item* createRandomDropItem();
};

#endif
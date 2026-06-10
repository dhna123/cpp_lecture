#include "ItemDatabase.h"
#include <random>
#include <iostream>

// 레어리티 가독성을 위한 상수 선언 (0: 일반, 1: 레어, 2: 유니크)
const uint32_t COMMON = 0;
const uint32_t RARE = 1;
const uint32_t UNIQUE = 2;


// [초기화 함수 없음] 마스터 테이블에 실제 사용될 아이템들을 미리 모두 나열해 선언합니다.
const std::vector<ItemInfo> ItemDatabase::masterTable = {
    // 무기류
    { 1, "Weapon", "낡은 단검",     100,  COMMON,  5 },
    { 2, "Weapon", "나무 지팡이",   100,  COMMON,  5 },
    { 3, "Weapon", "강철 장검",     500,  RARE,    15 },
    { 4, "Weapon", "고급 카타나",   600,  RARE,    18 },
    { 5, "Weapon", "엑스칼리버",    5000, UNIQUE,  50 },

    // 방어구류
    { 6, "Armor",  "누더기 옷",     80,   COMMON,  2 },
    { 7, "Armor",  "가죽 갑옷",     120,  COMMON,  4 },
    { 8, "Armor",  "사슬 갑옷",     600,  RARE,    10 },
    { 9, "Armor",  "드래곤 스케일",  4500, UNIQUE,  35 },

    // 소모품류
    { 10, "Potion", "하급 빨간 포션",  30,   COMMON,  30 },
    { 11, "Potion", "중급 빨간 포션",  100,  RARE,    80 },
    { 12, "Potion", "엘릭서",        1000, UNIQUE,  9999 }
};

// ID를 받아 객체를 생성해주는 팩토리 함수
Item* ItemDatabase::createItemById(uint32_t id) {
    for (const auto& info : masterTable) {
        if (info.id == id) {
            if (info.type == "Weapon") {
                return new Weapon(info.name, info.price, info.rarity, info.value);
            }
            else if (info.type == "Armor") {
                return new Armor(info.name, info.price, info.rarity, info.value);
            }
            else if (info.type == "Potion") {
                return new Potion(info.name, info.price, info.rarity, info.value);
            }
        }
    }
    return nullptr;
}

// [핵심 요구사항] 등급 확률 판정 후 추첨하는 함수
Item* ItemDatabase::createRandomDropItem() {
    std::random_device rd;
    std::mt19937 gen(rd());

    // 1. 등급(Rarity) 결정을 위한 주사위 (1 ~ 100)
    std::uniform_int_distribution<uint32_t> rarityDis(1, 100);
    uint32_t dice = rarityDis(gen);

    // 기획하신 확률 기준 적용
    uint32_t selectedRarity = COMMON;
    if (dice > 95)        selectedRarity = UNIQUE; // 96 ~ 100 (5% 확률)
    else if (dice > 65)   selectedRarity = RARE;   // 66 ~ 95  (30% 확률)
    else                  selectedRarity = COMMON; // 1 ~ 65   (65% 확률)

    // 2. 결정된 등급에 해당하는 아이템들만 마스터 테이블에서 필터링해서 모읍니다.
    std::vector<uint32_t> validIds;
    for (const auto& item : masterTable) {
        if (item.rarity == selectedRarity) {
            validIds.push_back(item.id);
        }
    }

    // 예외 처리: 혹시라도 해당 등급에 아이템을 하나도 안 적어뒀다면 일반 등급에서 다시 찾음
    if (validIds.empty()) {
        for (const auto& item : masterTable) {
            if (item.rarity == COMMON) validIds.push_back(item.id);
        }
    }

    // 3. 필터링된 아이템 ID들 중 하나를 무작위(N분의 1)로 균등하게 선택합니다.
    std::uniform_int_distribution<size_t> indexDis(0, validIds.size() - 1);
    uint32_t finalPickedId = validIds[indexDis(gen)];

    // 4. 최종 선택된 ID로 아이템 객체를 생성해서 반환합니다.
    return createItemById(finalPickedId);
}
/*
Weapon* ItemDatabase::createWeapon(uint32_t id) {
    switch (id) {
    case 1: return new Weapon("낡은 단검", 100, COMMON, 5);
    case 2: return new Weapon("강철 장검", 500, RARE, 15);
    case 3: return new Weapon("엑스칼리버", 5000, UNIQUE, 50);
    default: return nullptr;
    }
}

Armor* ItemDatabase::createArmor(uint32_t id) {
    switch (id) {
    case 1: return new Armor("누더기 옷", 80, COMMON, 2);
    case 2: return new Armor("사슬 갑옷", 600, RARE, 10);
    case 3: return new Armor("드래곤 스케일", 4500, UNIQUE, 35);
    default: return nullptr;
    }
}

Potion* ItemDatabase::createPotion(uint32_t id) {
    switch (id) {
    case 1: return new Potion("하급 빨간 포션", 30, COMMON, 30);
    case 2: return new Potion("중급 빨간 포션", 100, RARE, 80);
    case 3: return new Potion("엘릭서", 1000, UNIQUE, 9999);
    default: return nullptr;
    }
}

Item* ItemDatabase::createRandomDropItem() {
    std::random_device rd;
    std::mt19937 gen(rd());

    // 1. 등급(Rarity) 결정을 위한 주사위 (1 ~ 100)
    std::uniform_int_distribution<uint32_t> rarityDis(1, 100);
    uint32_t rarityDice = rarityDis(gen);

    // 확률 기준 세팅에 따른 ID 결정 (COMMON=1, RARE=2, UNIQUE=3)
    uint32_t targetId = 1;
    if (rarityDice > 95)       targetId = 3; // 96~100 (유니크 ID: 3)
    else if (rarityDice > 70)  targetId = 2; // 71~95  (레어 ID: 2)
    else                       targetId = 1; // 1~70   (일반 ID: 1)

    // 2. 종류 결정 주사위 (1 ~ 3)
    std::uniform_int_distribution<uint32_t> typeDis(1, 3);
    uint32_t typeDice = typeDis(gen);

    // 3. 주사위 결과에 따라 이미 만들어진 데이터베이스 함수 호출
    switch (typeDice) {
    case 1:
        // 무기 뽑기
        return createWeapon(targetId);
    case 2:
        // 방어구 뽑기
        return createArmor(targetId);
    case 3:
    default:
        // 소모품 뽑기
        return createPotion(targetId);
    }
}
*/
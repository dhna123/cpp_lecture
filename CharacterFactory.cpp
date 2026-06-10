#include "CharacterFactory.h"
#include "ItemDatabase.h"
#include <iostream>
#include <string>
#include <random> // 랜덤 기능 사용을 위해 필요

Player CharacterFactory::createPlayerFromInput() {
    std::string pName;
    int pHp;
    uint32_t pAtk, pDef;
    int jobChoice;
    Job pJob = Job::Warrior;

    std::cout << "=== 플레이어 생성 ===\n";
    std::cout << "이름을 입력하세요: ";
    std::cin >> pName;

    std::cout << "체력(HP)을 입력하세요: ";
    std::cin >> pHp;
    if (std::cin.fail() || pHp < 0) {
        std::cin.clear(); // 에러 플래그 초기화
        std::cin.ignore(256, '\n'); // 입력 버퍼 비우기
        std::cout << "잘못된 입력입니다. 기본값(100)으로 설정합니다.\n";
        pHp = 100;
    }

    std::cout << "공격력(ATK)을 입력하세요: ";
    std::cin >> pAtk;
    if (std::cin.fail()) {
        std::cin.clear(); // 에러 플래그 초기화
        std::cin.ignore(256, '\n'); // 입력 버퍼 비우기
        std::cout << "잘못된 입력입니다. 기본값(60)으로 설정합니다.\n";
        pAtk = 60;
    }

    std::cout << "방어력(DEF)을 입력하세요: ";
    std::cin >> pDef;
    if (std::cin.fail()) {
        std::cin.clear(); // 에러 플래그 초기화
        std::cin.ignore(256, '\n'); // 입력 버퍼 비우기
        std::cout << "잘못된 입력입니다. 기본값(40)으로 설정합니다.\n";
        pDef = 40;
    }

    std::cout << "직업을 선택하세요 (1: Warrior, 2: Mage, 3: Rogue): ";
    std::cin >> jobChoice;
    if (std::cin.fail() || jobChoice > 3 || jobChoice < 0) {
        std::cin.clear(); // 에러 플래그 초기화
        std::cin.ignore(256, '\n'); // 입력 버퍼 비우기
        std::cout << "잘못된 입력입니다. 기본값(Warrior)으로 설정합니다.\n";
        jobChoice = 1;
    }

    if (jobChoice == 2) pJob = Job::Mage;
    else if (jobChoice == 3) pJob = Job::Rogue;

    // 생성한 객체를 반환 (C++11 이상에서는 RVO 기술로 인해 복사 비용이 거의 들지 않습니다)
    return Player(pName, pHp, pAtk, pDef, pJob);
}

Monster CharacterFactory::createRandomMonster(int dungeonLvl) {
    // 1. C++ 표준 랜덤 엔진 설정
    std::random_device rd;
    std::mt19937 gen(rd());

    // 2. 각 능력치별 최소~최대 범위 설정 (예: HP는 10~100 사이)
    std::uniform_int_distribution<int> hpDist(dungeonLvl, 10 * dungeonLvl * dungeonLvl * dungeonLvl);
    std::uniform_int_distribution<uint32_t> atkDist(1, 10 * dungeonLvl);
    std::uniform_int_distribution<uint32_t> defDist(5, 20 * dungeonLvl);
    std::uniform_int_distribution<uint32_t> goldDist(100, 500 * dungeonLvl);
    std::uniform_int_distribution<uint32_t> expDist(1, 100 * dungeonLvl);
    std::uniform_int_distribution<int> typeDist(0, 2); // 몬스터 타입용 0~2 랜덤

    // 3. 랜덤 수치 뽑기
    int mHp = hpDist(gen);
    uint32_t mAtk = atkDist(gen);
    uint32_t mDef = defDist(gen);
    uint32_t mGold = goldDist(gen);
    uint32_t mExp = expDist(gen);

    // 4. 몬스터 타입도 랜덤하게 매핑 (구조에 맞게 수정 가능)
    MonsterType mType = MonsterType::Undead;
    int typeChoice = typeDist(gen);
    if (typeChoice == 1) mType = MonsterType::Beast;
    else if (typeChoice == 2) mType = MonsterType::Demon; // 예시 타입

    // 몬스터 이름도 몇 가지 후보 중 랜덤하게 선택 가능
    std::string monsterNames[] = { "몬스터", "Monster", "몬ster" };
    std::uniform_int_distribution<int> nameDist(0, 2);
    std::string mName = monsterNames[nameDist(gen)];

    // 5. 생성된 랜덤 수치로 몬스터 객체 반환
    return Monster(mName, mHp, mAtk, mDef, mGold, mExp, mType, ItemDatabase::createRandomDropItem());
}


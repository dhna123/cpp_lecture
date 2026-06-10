#pragma once
#ifndef CHARACTER_FACTORY_H
#define CHARACTER_FACTORY_H

#include "Character.h"

class CharacterFactory {
public:
    // 사용자 입력을 받아 플레이어를 생성하는 함수
    static Player createPlayerFromInput();

    // 지정된 범위 내에서 랜덤 수치로 몬스터를 생성하는 함수
    static Monster createRandomMonster(int dungeonLvl);
};

#endif // CHARACTER_FACTORY_H
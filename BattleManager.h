#pragma once
#ifndef BATTLE_MANAGER_H
#define BATTLE_MANAGER_H

#include "Character.h"

class BattleManager {
public:
    // 플레이어와 몬스터의 참조를 받아 전투(Task)를 수행하는 함수
    static void startBattle(Player& player, Monster& monster);
};

#endif // BATTLE_MANAGER_H
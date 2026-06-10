#include "BattleManager.h"
#include <iostream>

void BattleManager::startBattle(Player& player, Monster& monster) {
    
    std::cout << "\n===========================================\n";
    std::cout << "전투가 시작되었습니다!\n";
    std::cout << player.getName() << "(HP: " << player.getHp() << ") VS "
        << monster.getName() << "(HP: " << monster.getHp() << ")\n";
    std::cout << "-------------------------------------------\n";

    int round = 1;
    
    // 전투 루프 Task 수행
    while (player.isAlive() && monster.isAlive()) {
        std::cout << "\n[Round " << round++ << "]\n";

        // 플레이어 공격
        player.showSkillList(); // 1. 스킬 목록 보여주기
        int choice = 0;
        int valid = 0;
        while (!valid) {
            std::cout << "사용할 스킬 번호를 입력하세요: ";
            std::cin >> choice;

            switch (choice) {
                case 0:
                    player.attack(monster);
                    valid = 1;
                    break;
                case 1:
                    player.useSkill(0, monster);
                    valid = 1;
                    break;
                case 2:
                    player.useSkill(1, monster);
                    valid = 1;
                    break;
                case 3:
                    player.useSkill(2, monster);
                    valid = 1;
                    break;
                default:
                    std::cout << "\n 잘못된 번호입니다. 다시 입력하세요\n";
                    valid = 0;
                    break;
            }
        }
        // 몬스터가 살아있다면 반격
        if (monster.isAlive()) {
            monster.attack(player);
        }
    }
    
    // 전투 결과 출력
    std::cout << "\n===========================================\n";
    std::cout << "전투가 종료되었습니다.\n";

    if (player.isAlive()) {
        std::cout << "결과: [" << player.getName() << "]의 승리!\n";
        uint32_t lootedExp = monster.releaseExp();
        std::cout << "몬스터 경험치 : " << lootedExp << "\n";
        bool isSuccessExp = player.obtainExp(lootedExp);
        if (!isSuccessExp) {
            std::cout << "경험치 획득에 실패습니다 : ";
        }

        Item* lootedItem = monster.releaseDropItem();
        if (lootedItem != nullptr) {
            std::cout << "몬스터가 아이템을 떨어뜨렸습니다: ";
            lootedItem->showInfo();
            std::cout << "\n";
            bool isSuccess = player.obtainItem(lootedItem);
            if (!isSuccess) {
                std::cout << "아이템 획득에 실패습니다: ";
            }
        }
        else {
            std::cout << "몬스터가 아무것도 들고 있지 않았습니다.\n";
        }
    }
    else {
        std::cout << "결과: [" << monster.getName() << "]에게 패배하였습니다...\n";
    }
    std::cout << "===========================================\n\n";

}
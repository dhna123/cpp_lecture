#include "Village.h"
#include "ScreenManager.h"
#include "DungeonScreen.h" // 던전 이동을 위해 필요
#include "CharacterFactory.h"
#include "ShopScreen.h"
#include <iostream>

void TaechoVilliage::enter(ScreenManager& manager) {
    int choice = 0;
    std::cout << "=================================\n";
    std::cout << "       RPG GAME START            \n";
    std::cout << "=================================\n";

    // 1. 플레이어 생성 (앞서 만든 팩토리 활용)
    // 팩토리가 일반 객체를 반환한다면 std::make_unique로 감싸줍니다.
    // 1. 먼저 임시 스마트 포인터에 생성된 플레이어를 담습니다.
    auto createdPlayer = std::make_unique<Player>(CharacterFactory::createPlayerFromInput());

    // 2. manager의 Setter 함수를 통해 소유권을 전달합니다.
    manager.setPlayer(std::move(createdPlayer));
    std::cout << "\n캐릭터 생성이 완료되었습니다!\n";

    manager.changeScreen(std::make_unique<Village>());
}


void Village::enter(ScreenManager& manager) {
    int choice = 0;
    std::cout << "\n[마을] 평화로운 마을입니다.\n";
    std::cout << "1. 초급 던전 | 2. 중급 던전 | 3. 상급 던전 | 4. 무기 상점 | 5. 방어구 상점" \
        << " | 6. 포션 상점 | 7. 게임 종료" <<"\n";
    std::cout << "선택: ";
    std::cin >> choice;
    switch (choice) {
    case 1:
        //  switch-case 문에서 바로 다음 장소 객체를 갈아 끼워버립니다!
        manager.changeScreen(std::make_unique<DungeonScreen>(1, "초급 동굴"));
        break;
    case 2:
        manager.changeScreen(std::make_unique<DungeonScreen>(2, "중급 둥지"));
        break;
    case 3:
        manager.changeScreen(std::make_unique<DungeonScreen>(3, "상급 둥지"));
        break;
    case 4:
        manager.changeScreen(std::make_unique<ShopScreen>(ShopType::Weapon));
        break;
    case 5:
        manager.changeScreen(std::make_unique<ShopScreen>(ShopType::Armor));
        break;
    case 6:
        manager.changeScreen(std::make_unique<ShopScreen>(ShopType::Potion));
        break;
    case 7:
        manager.resetPlayer();
        manager.exitGame();
        break;
    default:
        std::cout << "마을에 머무릅니다.\n";
        break; // 현재 화면 유지
    }
}
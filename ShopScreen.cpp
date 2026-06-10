#include "ShopScreen.h"
#include "ScreenManager.h"
#include "Village.h"
#include <iostream>
/*
ShopScreen::ShopScreen() {
    // 상점 생성 시 판매할 아이템들을 채워넣습니다. (예시 아이템)
    // 실제 프로젝트의 Item 생성자 규격에 맞게 수정하세요.
    shopItems.push_back(new Weapon("수상한 검", 50, 0, 10));  // 이름, 가격, 타입 등
    shopItems.push_back(new Armor("수상한 갑옷", 80, 0, 10));
    shopItems.push_back(new Potion("수상한 빨간 포션", 20, 0, 10));
}
*/
ShopScreen::ShopScreen(ShopType shopType) : type(shopType) {
    switch (type) {
    case ShopType::Weapon:
        shopName = "대장간 (무기 상점)";
        shopItems.push_back(new Weapon("수상한 목검", 30, 0, 5));
        shopItems.push_back(new Weapon("수상한 강철검", 100, 1, 15));
        shopItems.push_back(new Weapon("수상한 성검", 500, 2, 50));
        break;

    case ShopType::Armor:
        shopName = "방어구 점포";
        shopItems.push_back(new Armor("수상한 천옷", 20, 0, 3));
        shopItems.push_back(new Armor("수상한 쇠갑옷", 150, 1, 15));
        shopItems.push_back(new Armor("수상한 판금갑옷", 450, 2, 40));
        break;

    case ShopType::Potion:
        shopName = "잡화점 (포션 상점)";
        shopItems.push_back(new Potion("수상한 물", 10, 0, 10));
        shopItems.push_back(new Potion("수상한 포션", 50, 1, 30));
        shopItems.push_back(new Potion("수상한 엘릭서", 200, 2, 100));
        break;
    }
}

ShopScreen::~ShopScreen() {
    // 상점이 닫힐 때 팔리지 않고 남아있던 상점용 포인터 객체들을 청소합니다.
    for (auto item : shopItems) {
        if (item != nullptr) delete item;
    }
    shopItems.clear();
}

void ShopScreen::enter(ScreenManager& manager) {
    Player& player = manager.getPlayer();

    std::cout << "\n======================================\n";
    std::cout << "||               SHOP                 ||\n";
    std::cout << "======================================\n";
    std::cout << "[상점] 상점에 오신 것을 환영합니다!\n";
    std::cout << "보유 골드: " << player.getGold() << " G\n\n";

    // 1. 판매 목록 출력
    for (size_t i = 0; i < shopItems.size(); ++i) {
        std::cout << i + 1 << ". " << shopItems[i]->getName()
            << " | 가격: " << shopItems[i]->getPrice() << " G\n";
    }
    std::cout << shopItems.size() + 1 << ". 나가기\n";
    std::cout << "--------------------------------------\n";

    int choice = 0;
    std::cout << "구매할 아이템 번호를 선택하세요: ";
    std::cin >> choice;

    // 예외 처리
    if (std::cin.fail() || choice <= 0 || choice > static_cast<int>(shopItems.size() + 1)) {
        std::cin.clear();
        std::cin.ignore(256, '\n');
        std::cout << "잘못된 선택입니다.\n";
        return; // 현재 화면 리프레시
    }

    // '나가기'를 선택한 경우
    if (choice == static_cast<int>(shopItems.size() + 1)) {
        std::cout << "마을로 돌아갑니다.\n";
        manager.changeScreen(std::make_unique<Village>());
        return;
    }

    // 아이템 구매 로직 처리
    size_t itemIndex = choice - 1;
    Item* selectedItem = shopItems[itemIndex];

    // 골드가 충분한지 확인 (Player 클래스에 getGold()가 있으므로 활용)
    if (player.getGold() < selectedItem->getPrice()) {
        std::cout << "\n 골드가 부족합니다! (필요 골드: " << selectedItem->getPrice() << " G)\n";
        return;
    }

    //  골드 차감 및 인벤토리 추가
    // (Player 클래스에 주신 obtainItem 함수를 활용하고, 골드를 깎는 함수(예: loseGold)가 필요합니다.)
    player.loseGold(selectedItem->getPrice()); // Player 측에 구현 필요

    // 복사본을 생성해 플레이어 인벤토리에 지급 (상점 목록 아이템의 소유권을 완전 넘기지 않기 위함)
    Item* purchasedItem = new Item(*selectedItem);
    if (player.obtainItem(purchasedItem)) {
        std::cout << "\n[" << purchasedItem->getName() << "]을(를) 구매했습니다!\n";
    }
    else {
        // 인벤토리가 가득 찬 경우 등 예외 처리
        std::cout << "\n인벤토리가 가득 차서 구매할 수 없습니다.\n";
        player.obtainExp(selectedItem->getPrice()); // 환불 처리 처럼 골드 복구 로직 구현 필요
        delete purchasedItem;
    }
}
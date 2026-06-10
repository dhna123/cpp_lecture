/*
#include "ScreenManager.h"
#include "CharacterFactory.h"
#include "BattleManager.h"
#include <iostream>

ScreenManager::ScreenManager() {
    currentState = ScreenState::Start; // 처음엔 시작 화면으로 세팅
    currentPlayer = nullptr;
}

void ScreenManager::run() {
    bool isRunning = true;

    while (isRunning) {
        switch (currentState) {
        case ScreenState::Start:
            runStartScreen();
            break;

        case ScreenState::Village:
            runVillageScreen();
            break;

        case ScreenState::Dungeon:
            runDungeonScreen();
            break;
        
        case ScreenState::GameOver:
            std::cout << "\n[게임 오버] 패배했습니다. 처음으로 돌아갑니다...\n\n";
            currentPlayer = nullptr; // 기존 플레이어 정보 삭제
            currentState = ScreenState::Start; // 시작 화면으로 상태 변경
            break;
        case ScreenState::Exit:
            std::cout << "\n게임 프로그램을 종료합니다.\n";
            isRunning = false;
            break;
        }
    }
}

void ScreenManager::runStartScreen() {
    std::cout << "=================================\n";
    std::cout << "       RPG GAME START            \n";
    std::cout << "=================================\n";

    // 1. 플레이어 생성 (앞서 만든 팩토리 활용)
    // 팩토리가 일반 객체를 반환한다면 std::make_unique로 감싸줍니다.
    currentPlayer = std::make_unique<Player>(CharacterFactory::createPlayerFromInput());

    std::cout << "\n캐릭터 생성이 완료되었습니다!\n";

    // 2. 생성이 끝나면 던전 상태로 변경
    currentState = ScreenState::Village;
}

void ScreenManager::runVillageScreen() {
    int choice = 0;
    std::cout << "======================================\n";
    std::cout << "||              Village             ||\n";
    std::cout << "======================================\n";
    std::cout << "\n[마을] 마을에 진입했습니다...\n";

    std::cout << "=======================================\n";
    std::cout << "===        던전 입장     : 1        ===\n";
    std::cout << "===        마을 머무르기 : 2        ===\n";
    std::cout << "===        게임 종료     : 3        ===\n";
    std::cout << "=======================================\n";
    std::cin >> choice;
    if (std::cin.fail() || choice <= 0 || choice > 2) {
        std::cin.clear(); // 에러 플래그 초기화
        std::cin.ignore(256, '\n'); // 입력 버퍼 비우기
    }
    switch (choice) {
        case 1:
            currentState = ScreenState::Dungeon;
            break;
        case 2:
            currentState = ScreenState::Village;
            break;
        case 3:
            currentState = ScreenState::Exit;
            break;
        default:
            std::cout << "잘못된 입력입니다. '마을 머무르기'로 설정합니다.\n";
            currentState = ScreenState::Village;
            break;
    }

}

void ScreenManager::runDungeonScreen() {
    std::cout << "\n[던전] 던전에 진입했습니다...\n";

    // 1. 랜덤 몬스터 생성
    Monster monster = CharacterFactory::createRandomMonster();
    monster.showStatus();

    // 2. 전투 시작 (currentPlayer는 스마트 포인터이므로 *를 붙여 참조로 전달)
    BattleManager::startBattle(*currentPlayer, monster);

    // 3. 전투 후 플레이어 상태 확인 (예: HP가 0 이하인지 체크하는 함수가 있다고 가정)
    if (currentPlayer->getHp() <= 0) {
        // 패배 시 게임오버 상태로 변경
        currentState = ScreenState::GameOver;
    }
    else {
        std::cout << "전투에서 승리했습니다! 마을으로 이동합니다.\n";
        currentState = ScreenState::Village;
    }
}*/

#include "ScreenManager.h"
#include "Village.h" // 첫 시작 장소
#include <iostream>

ScreenManager::ScreenManager() {
    isRunning = true;
    currentPlayer = nullptr;

    // 의무적으로 처음 시작할 장소를 세팅 (예: 캐릭터 생성이 끝났다고 치고 마을부터 시작)
    currentScreen = std::make_unique<TaechoVilliage>();
}

void ScreenManager::run() {
    while (isRunning) {
        if (currentScreen != nullptr) {
            currentScreen->enter(*this);
        }
        else {
            isRunning = false;
        }
    }
    std::cout << "게임 프로그램이 완전히 안전하게 종료되었습니다.\n";
}

void ScreenManager::changeScreen(std::unique_ptr<Screen> nextScreen) {
    // 새로운 장소 포인터를 넘겨받는 순간 기존 장소는 자동으로 메모리 해제(delete)되고 교체됩니다.
    currentScreen = std::move(nextScreen);
}

void ScreenManager::exitGame() {
    isRunning = false;
}

void ScreenManager::setPlayer(std::unique_ptr<Player> newPlayer) {
    // std::move를 써야 unique_ptr의 소유권이 안전하게 넘어옵니다.
    currentPlayer = std::move(newPlayer);
}
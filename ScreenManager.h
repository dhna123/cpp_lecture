#pragma once
#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "Character.h"
#include "Screen.h"
#include <memory>

class ScreenManager {
private:
    bool isRunning;
    std::unique_ptr<Player> currentPlayer;

    // 다형성의 핵심: 현재 머무르고 있는 장소 객체를 포인터로 쥐고 있습니다.
    std::unique_ptr<Screen> currentScreen;

public:
    ScreenManager();
    void run();

    // 장소를 전환하는 함수 (상태 전이 역할)
    void changeScreen(std::unique_ptr<Screen> nextScreen);
    void exitGame();

    // 장소 객체들이 플레이어 정보에 접근할 수 있도록 열어주는 Getter
    Player& getPlayer() { return *currentPlayer; }
    void resetPlayer() { currentPlayer = nullptr; }
    void setPlayer(std::unique_ptr<Player> newPlayer);
};

#endif
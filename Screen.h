#pragma once
#ifndef SCREEN_H
#define SCREEN_H

#include <memory>

class ScreenManager; // 전방 선언

class Screen {
public:
    virtual ~Screen() = default;

    // 이 장소에 들어왔을 때 실행될 메인 로직
    // ScreenManager의 주소를 넘겨주어, 장소 안에서 다음 장소로 변경할 수 있게 합니다.
    virtual void enter(ScreenManager& manager) = 0;
};

#endif
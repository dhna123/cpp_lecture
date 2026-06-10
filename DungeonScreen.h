#pragma once
// DungeonScreen.h
#include "Screen.h"
#include <string>

class DungeonScreen : public Screen {
private:
    int dungeonId;
    std::string dungeonName;

public:
    DungeonScreen(int id, std::string name)
        : dungeonId(id), dungeonName(name) {}

    virtual void enter(ScreenManager& manager) override;
};
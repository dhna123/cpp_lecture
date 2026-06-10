#pragma once
// Village.h
#include "Screen.h"

class TaechoVilliage : public Screen {
public:
    virtual void enter(ScreenManager& manager) override;
};

class Village : public Screen {
public:
    virtual void enter(ScreenManager& manager) override;
};
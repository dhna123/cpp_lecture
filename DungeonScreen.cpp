#include "DungeonScreen.h"
#include "ScreenManager.h"
#include "CharacterFactory.h"
#include "BattleManager.h"
#include "Village.h"
#include <iostream>

void DungeonScreen::enter(ScreenManager& manager) {
    Monster monster = CharacterFactory::createRandomMonster(dungeonId);
    monster.showStatus();
    BattleManager::startBattle(manager.getPlayer(), monster);
    if (manager.getPlayer().getHp() <= 0) {
        std::cout << "\n패배했습니다. 태초 마을로 돌아갑니다...\n";
        manager.resetPlayer();
        manager.changeScreen(std::make_unique<TaechoVilliage>());
    }
    else {
        std::cout << "승리했습니다! 마을로 돌아갑니다.\n";
        manager.changeScreen(std::make_unique<Village>());
    }


}
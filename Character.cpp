#include "Character.h"
#include <iostream>

Inventory::Inventory(size_t maxSlots) : maxSlots(maxSlots) {}

// 소멸자: 인벤토리가 사라질 때 동적 할당된 아이템들의 메모리를 모두 청소(delete)합니다.
Inventory::~Inventory() {
    for (Item* item : items) {
        delete item;
    }
    items.clear();
}

bool Inventory::addItem(Item* item) {
    if (item == nullptr) return false;

    if (items.size() >= maxSlots) {
        std::cout << "빽빽함: 인벤토리가 가득 차서 [" << item->getName() << "]을 넣을 수 없습니다.\n";
        delete item; // 가방에 안 들어간 아이템은 소멸(메모리 해제)
        return false;
    }

    items.push_back(item);
    std::cout << "[" << item->getName() << "]을(를) 가방에 넣었습니다.\n";
    return true;
}

void Inventory::showItems() const {
    std::cout << "\n=== 인벤토리 (" << items.size() << "/" << maxSlots << ") ===\n";
    if (items.empty()) {
        std::cout << "(비어 있음)\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". ";
        items[i]->showInfo();
        std::cout << "\n";
    }
    std::cout << "======================\n";
}

void Inventory::removeItem(Item* item) {
    // 가방(items)을 돌며 방금 그 포션의 주소를 찾습니다.
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (*it == item) {
            items.erase(it); // 가방 리스트에서 주소칸을 지웁니다.
            break;
        }
    }
}

Character::Character(std::string name, int hp, uint32_t atk, uint32_t def)
    : name(name), hp(hp), atk(atk), def(def) {}

// 공격 함수: 대상(target)에게 내 공격력만큼 데미지를 입힙니다.
void Character::attack(Character& target) {
    if (!this->isAlive()) return; // 내가 죽었다면 공격 불가

    std::cout << name << "의 공격!\n";
    target.takeDamage(atk);
}

// 피해 함수: 들어온 데미지만큼 체력을 깎고 상태를 출력합니다.
void Character::takeDamage(int damage) {
    int actualDamage = damage - def;
    if (actualDamage <= 0) actualDamage = 1;

    hp -= actualDamage;
    if (hp < 0) hp = 0; // 체력이 음수가 되는 것을 방지

    std::cout << name << "은(는) " << actualDamage << "의 피해를 입었습니다. "
        << "(남은 HP: " << hp << ")\n";
}

// 생존 여부 확인 함수
bool Character::isAlive() const { return hp > 0;}
// 이름 반환 함수
std::string Character::getName() const { return name;}
// 현재 체력 반환 함수
int Character::getHp() const { return hp;}

Player::Player(std::string name, int hp, uint32_t atk, uint32_t def, Job job)
    : Character(name, hp, atk, def), gold(0), level(1), exp(0), job(job), inventory(5) {
    switch (job) {
        case Job::Warrior:
            skills.push_back(std::make_unique<Slash>());      // 0번 스킬
            skills.push_back(std::make_unique<ShieldBash>());  // 1번 스킬
            skills.push_back(std::make_unique<Whirlwind>());   // 2번 스킬
            showSkillList();
            break;
        case Job::Mage:
            skills.push_back(std::make_unique<Fireball>());   // 0번 스킬
            skills.push_back(std::make_unique<IceBeam>());    // 1번 스킬
            skills.push_back(std::make_unique<Meteor>());     // 2번 스킬
            showSkillList();
            break;
        case Job::Rogue:
            skills.push_back(std::make_unique<StealthAttack>());   // 0번 스킬
            skills.push_back(std::make_unique<Backstab>());   // 0번 스킬
            skills.push_back(std::make_unique<ApplyPoison>());   // 0번 스킬
            showSkillList();
            break;
        default:
            break;
    }
}

uint32_t Player::getGold() const { return gold; }
uint32_t Player::getLevel() const { return level; }

void Player::showSkillList() const {
    std::cout << "--- [보유 스킬 목록] ---\n";
    std::cout << "0. 기본 공격 | Damage :" << atk << "\n";
    for (size_t i = 0; i < skills.size(); ++i) {
        std::cout << i + 1 << ". " << skills[i]->getSkillName() << " | Damage: " << skills[i]->getSkillDamage()
            << "\n";
    }
    std::cout << "-----------------------\n";
}

void Player::useSkill(size_t skillIndex, Character& target) {
    // 입력된 인덱스가 올바른 범위인지 방어 코드로 검사
    if (skillIndex >= skills.size()) {
        std::cout << "잘못된 스킬 번호입니다.\n";
        return;
    }

    std::cout << "\n[스킬 발동] ";
    // 다형성 호출: 벡터에 담긴 스마트 포인터가 실제 객체의 use()를 찾아감
    skills[skillIndex]->use(*this, target);
}

void Player::showStatus() const {
    std::cout << "[플레이어] " << name << " (" << getJobName() << ") | HP: " << hp << " | ATK: " << atk << " | DEF: " << def << " | GOLD: " << gold;
    std::cout << " LEVEL : " << level << " | EXP: " << exp << "\n";
}

void Player::attack(Character& target) {
    if (!isAlive()) return;
    
    double modifier = 1.0; // 기본 데미지 비율

    // 공격 대상이 몬스터인지 확인 (다운캐스팅)
    Monster* monsterTarget = dynamic_cast<Monster*>(&target);
    if (monsterTarget != nullptr) {
        MonsterType mType = monsterTarget->getType();
        // 직업과 몬스터 타입에 따른 상성 계산
        if (job == Job::Warrior && mType == MonsterType::Beast) {
            modifier = 1.5;
            std::cout << "[상성 우위] 전사는 야수에게 강합니다! (데미지 1.5배)\n";
        }
        else if (job == Job::Mage && mType == MonsterType::Undead) {
            modifier = 1.5;
            std::cout << "[상성 우위] 마법사는 언데드에게 강합니다! (데미지 1.5배)\n";
        }
        else if (job == Job::Rogue && mType == MonsterType::Demon) {
            modifier = 1.5;
            std::cout << "[상성 우위] 도적은 악마에게 강합니다! (데미지 1.5배)\n";
        }
    }

    int finalAtk = static_cast<int>(atk * modifier);
    std::cout << name << "의 공격 데미지 " << finalAtk <<"!\n";
    target.takeDamage(finalAtk);
}

std::string Player::getJobName() const {
    if (job == Job::Warrior) return "전사";
    if (job == Job::Mage) return "마법사";
    return "도적";
}

Job Player::getJob() const { return job; }

bool Player::obtainExp(uint32_t monsterExp) {

    if (!monsterExp) {
        return false;
    }
    uint32_t temp = monsterExp + exp;
    if (temp >= 100) {
        std::cout << "=============[LEVEL  UP]===========" << "\n";
        std::cout << "=============[기존 스탯]===========" << "\n";
        showStatus();
        level++;
        exp = temp - 100;
        hp += 100; //level up 시 hp 100증가
        atk += 10;
        def += 10;
        std::cout << "=============[현재 스탯]===========" << "\n";
        showStatus();
    }
    else {
        exp = temp;
        std::cout << "=============[현재 스탯]===========" << "\n";
        showStatus();
    }
    return true;
}

bool Player::loseGold(uint32_t itemPrice) {
        gold -= itemPrice;
    return true;
}

// 인벤토리 클래스에게 대리(Delegation) 명령 수행
bool Player::obtainItem(Item* item) {
    // 먼저 인벤토리에 아이템 넣기
    if (!inventory.addItem(item)) {
        return false;
    }
    Weapon* weapon = dynamic_cast<Weapon*>(item);
    if (weapon != nullptr) {
        this->atk += weapon->getAtkBonus();
        std::cout << "[무기 장착] 공격력이 " << weapon->getAtkBonus() << " 증가했습니다! (현재 공격력: " << this->atk << ")\n";
        return true;
    }
    Armor* armor = dynamic_cast<Armor*>(item);
    if (armor != nullptr) {
        this->def += armor->getDefBonus();
        std::cout << "[방어구 장착] 방어력이 " << armor->getDefBonus() << " 증가했습니다! (현재 방어력: " << this->def << ")\n";
        return true;
    }

    // [경우 C] 얻은 아이템이 '소모품(포션)'인 경우 -> 즉시 HP 회복
    Potion* potion = dynamic_cast<Potion*>(item);
    if (potion != nullptr) {
        this->hp += potion->getHealAmount();

        // TODO: 혹시 최대 HP 제한(maxHp)이 있다면 초과 방지 로직 추가
        // if (this->hp > this->maxHp) this->hp = this->maxHp;
        std::cout << "[포션 흡수] HP가 " << potion->getHealAmount() << " 회복되었습니다! (현재 HP: " << this->hp << ")\n";
        inventory.removeItem(item);

        delete potion;
        std::cout << "사용된 포션이 소멸했습니다. (인벤토리에서 삭제 완료)\n";

        return true;
    }

    return true;
}

void Player::openInventory() const {
    inventory.showItems();
}

// --- Monster 구현 (Type 추가) ---
Monster::Monster(std::string name, int hp, uint32_t atk, uint32_t def, uint32_t drop_gold, uint32_t drop_exp, MonsterType type, Item* dropItem)
    : Character(name, hp, atk, def), drop_gold(drop_gold), drop_exp(drop_exp), type(type), dropItem(dropItem) {}

Monster::~Monster() {
    if (dropItem != nullptr) {
        delete dropItem;
    }
}

// 아이템 추출 함수: 플레이어가 아이템을 루팅(획득)해 갈 때 호출합니다.
Item* Monster::releaseDropItem() {
    Item* temp = dropItem; // 임시 변수에 아이템 주소를 백업해 두고
    dropItem = nullptr;    // 몬스터는 아이템 소유권을 상실했으므로 nullptr로 비웁니다.
    return temp;           // 백업해 둔 아이템 주소를 플레이어/배틀매니저에게 리턴합니다.
}

uint32_t Monster::releaseExp() {
    uint32_t temp = drop_exp;
    return temp;
}

void Monster::attack(Character& target) {
    if (!isAlive()) return;

    double modifier = 1.0;
    Player* playerTarget = dynamic_cast<Player*>(&target);

    if (playerTarget != nullptr) {
        Job pJob = playerTarget->getJob();

        // 몬스터가 역으로 플레이어에게 상성 우위를 가질 때 (예시)
        if (type == MonsterType::Beast && pJob == Job::Rogue) {
            modifier = 1.3;
            std::cout << "[상성 열세] 야수는 도적에게 강인합니다! (몬스터 데미지 1.3배)\n";
        }
    }

    int finalAtk = static_cast<int>(atk * modifier);
    std::cout << name << "의 반격!\n";
    target.takeDamage(finalAtk);
}

std::string Monster::getTypeName() const {
    if (type == MonsterType::Beast) return "야수";
    if (type == MonsterType::Undead) return "언데드";
    return "악마";
}

MonsterType Monster::getType() const { return type; }

std::string Monster::getDropItemName() const { 
    if (dropItem == nullptr) {
        return "None";
    }
    return dropItem->getName(); 
}

void Monster::showStatus() const {
    std::cout << "[몬스터] " << name << " (" << getTypeName() << " 타입) | HP: " << hp << " | ATK: " << atk << \
        " | DEF: " << def << " | ITEM : " << getDropItemName() <<  "\n";
}
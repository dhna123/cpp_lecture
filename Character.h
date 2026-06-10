#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <vector>
#include <memory>
#include "Item.h"
#include "Skill.h"

class Inventory {
private:
    std::vector<Item*> items;
    size_t maxSlots;

public:
    Inventory(size_t maxSlots = 10);
    ~Inventory();
    bool addItem(Item* item);
    void showItems() const;
    void removeItem(Item* item);
};

enum class Job {
    Warrior = 0, // 전사
    Mage,    // 마법사
    Rogue    // 도적
};

// 몬스터 타입 정의
enum class MonsterType {
    Beast = 0,   // 야수
    Undead,  // 언데드
    Demon    // 악마
};

class Character {
protected:
    std::string name; // 이름
    int hp;           // 체력
    uint32_t atk;          // 공격력
    uint32_t def;          // 방어력

public:
    // 생성자
    Character(std::string name, int hp, uint32_t atk, uint32_t def);
    virtual ~Character() = default;

    // 전투 관련 함수
    virtual void attack(Character& target);
    void takeDamage(int damage);

    // 상태 확인용 함수 (Getter / Checker)
    bool isAlive() const;
    std::string getName() const;
    int getHp() const;
};

// 2. 캐릭터 전용 클래스 (인벤토리, 직업, 골드)
class Player : public Character {
private:
    Job job;
    uint32_t gold ; // 캐릭터 보유 골드
    uint32_t level;
    uint32_t exp;
    Inventory inventory;
    std::vector<std::unique_ptr<Skill>> skills;

public:
    Player(std::string name, int hp, uint32_t atk, uint32_t def, Job job);
    bool obtainExp(uint32_t monsterExp);
    bool obtainItem(Item* item);
    void openInventory() const;

    void showSkillList() const;
    //void useSkill(size_t skillIndex, Character& target);
    virtual void attack(Character& target) override;

    std::string getJobName() const; //직업 출력
    uint32_t getGold() const;
    uint32_t getLevel() const;
    void showStatus() const; // 고유 변수 출력용
    Job getJob() const;
    void useSkill(size_t skillIndex, Character& target);

    bool loseGold(uint32_t itemPrice);
};

// 3. 몬스터 전용 클래스 (Type 변수 추가)
class Monster : public Character {
private:
    MonsterType type;
    uint32_t drop_gold;
    uint32_t drop_exp;
    Item* dropItem;

public:
    Monster(std::string name, int hp, uint32_t atk, uint32_t def, uint32_t drop_gold, uint32_t drop_exp, MonsterType type, Item* dropItem);
    // 중요: 몬스터가 아이템을 가진 채 죽거나 사라질 때 메모리를 청소할 소멸자 선언
    virtual ~Monster() override;
    // 플레이어가 아이템을 주워갈 때, 몬스터가 쥐고 있던 아이템 주소를 넘겨주는 함수
    Item* releaseDropItem();
    uint32_t releaseExp();
    virtual void attack(Character& target) override;
    std::string getTypeName() const; // 종류 출력
    void showStatus() const; // 고유 변수 출력용
    MonsterType getType() const;
    std::string getDropItemName() const;
};

#endif // CHARACTER_H
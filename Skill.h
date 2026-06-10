#pragma once
#ifndef SKILL_H
#define SKILL_H

#include <string>

class Character;

class Skill {
protected:
    std::string skillName;
    uint32_t skillDamage;

public:
    Skill(std::string name, uint32_t sdamage) : skillName(name), skillDamage(sdamage) {}
    virtual ~Skill() = default;

    void use(Character& caster, Character& target);

    std::string getSkillName() const { return skillName; }
    uint32_t getSkillDamage() const { return skillDamage; }
};

// ==========================================
// 1. 전사(Warrior) 스킬셋 (3개)
// ==========================================
class Slash : public Skill {
public:
    Slash() : Skill("강격 (Slash)", 10) {}
    //void use(Character& caster, Character& target) override;
};

class ShieldBash : public Skill {
public:
    ShieldBash() : Skill("방패 밀쳐치기", 30) {}
    //virtual void use(Character& caster, Character& target) override;
};

class Whirlwind : public Skill {
public:
    Whirlwind() : Skill("휠윈드 (Whirlwind)", 50) {}
    //virtual void use(Character& caster, Character& target) override;
};

// ==========================================
// 2. 마법사(Mage) 스킬셋 (3개)
// ==========================================
class Fireball : public Skill {
public:
    Fireball() : Skill("화염구 (Fireball)", 10) {}
    //virtual void use(Character& caster, Character& target) override;
};

class IceBeam : public Skill {
public:
    IceBeam() : Skill("빙결 광선", 30) {}
    //virtual void use(Character& caster, Character& target) override;
};

class Meteor : public Skill {
public:
    Meteor() : Skill("메테오 (Meteor)", 50) {}
    //virtual void use(Character& caster, Character& target) override;
};

// ==========================================
// 3. 도적(Rogue) 스킬셋 (3개)
// ==========================================
class StealthAttack : public Skill {
public:
    StealthAttack() : Skill("은신공격 (StealthAttack)", 10) {}
    //virtual void use(Character& caster, Character& target) override;
};

class Backstab : public Skill {
public:
    Backstab() : Skill("기습", 30) {}
    //virtual void use(Character& caster, Character& target) override;
};

class ApplyPoison : public Skill {
public:
    ApplyPoison() : Skill("독 바르기 (ApplyPoison)", 50) {}
    //virtual void use(Character& caster, Character& target) override;
};

#endif
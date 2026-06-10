#include "Skill.h"
#include "Character.h"
#include <iostream>


void Skill::use(Character& caster, Character& target) {
    std::cout << caster.getName() << "이(가) " << getSkillName() << "사용! \n";
    target.takeDamage(skillDamage);
}

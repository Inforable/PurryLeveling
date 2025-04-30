#include "skill/skillFactory/BerserkerSkillFactory.hpp"
#include "memory"

#include "BerserkerSkillFactory.hpp"

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassive() {
    return std::make_shared<Skill>(
        "Crescendo",
        "Each time I attack or use my active skills, gain one stack of rage. "
        "Each rage adds 1% damage from my initial damage. Maximum stacks is 20 per battle. Rage cannot be dispersed!",
        0,
        SkillType::PASSIVE_SKILL,
        0
    );
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassive1() {
    return std::make_shared<Skill>(
        "Crescendo II",
        "Each time I attack or use my active skills, gain one stack of rage. "
        "Each rage adds 5% damage from my initial damage. Maximum stacks is 20 per battle. Rage cannot be dispersed!",
        1,
        SkillType::PASSIVE_SKILL,
        0
    );
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassiveA() {
    return std::make_shared<Skill>(
        "Agitato",
        "Each time I attack or use my active skills, gain one stack of rage. "
        "Each rage adds 5% damage from my initial damage. If my HP drops below 30%, instantly gain 10 stacks. "
        "Maximum stacks is 30 per battle. Rage cannot be dispersed!",
        1,
        SkillType::PASSIVE_SKILL,
        0
    );
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassiveB() {
    return std::make_shared<Skill>(
        "Pianoforte",
        "Each time I attack or use my active skills, gain two stack of rage. "
        "Each rage adds 5% damage from my initial damage. Maximum stacks is 30 per battle. Rage cannot be dispersed!",
        1,
        SkillType::PASSIVE_SKILL,
        0
    );
}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive11(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1A(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1B(){

}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive21(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2A(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2B(){

}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive31(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3A(){

}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3B(){

}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateGodlike(){

}

#pragma once

#include "effect/LastingEffect.hpp"

class RiposteEffect : public LastingEffect {
  public:
      RiposteEffect(std::string name, std::string desc, int duration);
      ~RiposteEffect();
      std::shared_ptr<Effect> clone() const override;
      int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
  };
  
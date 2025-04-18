#ifndef _EFFECT_H
#define _EFFECT_H

#include <string>

class Unit; // forward declaration

class Effect {
protected:
  std::string name;
  std::string description;
  int duration;
  int remainingDuration;

public:
  Effect(std::string name, std::string description, int duration);
  virtual ~Effect();

  std::string getName() const;
  std::string getDescription() const;
  int getDuration() const;
  int getRemainingDuration() const;

  void decrementDuration();
  bool isExpired() const;

  virtual void apply(Unit* target) = 0;
  virtual void remove(Unit* target) = 0;
};

#endif
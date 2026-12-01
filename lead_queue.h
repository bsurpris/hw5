#pragma once

#include <vector>

#include "trees.h"

class LeadQueue
{
public:
  LeadQueue(int robotCount);

  void add(int robot, int target, double strength);
  void remove(int robot);

  bool empty() const;

  int strongest() const;

  int getTarget(int robot) const;

private:
  struct Lead
  {
    int target = 0;
    double strength = 0.0;
  };

  struct Entry
  {
    double strength;
    int robot;

    bool operator<(const Entry &other) const
    {
      if (strength != other.strength)
      {
        return strength < other.strength;
      }
      return robot < other.robot;
    }
  };

  std::vector<Lead> leads;
  AVLSet<Entry> ranking;
};
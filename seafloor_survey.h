/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"
struct Signal
{
  int hits;
  int observed;
};

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int robotCount);

  void recordDebris(Location location);
  
  Signal getSignal(Location location, const Mothership &mothership) const;

  // bool hasDebris() const; // EXAMPLE

private:
  std::vector<std::vector<int>> debrisByRobot;
};

/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <functional>
#include <queue>
#include <utility>
#include <vector>

#include "lead_queue.h"
#include "mothership.h"
#include "seafloor_survey.h"

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:

  using Exploration = std::pair<long long, int>;

  Mothership &mothership; // REQUIRED

  std::vector<int> lastSegments; // fartherst safe segment of each path
  SeafloorSurvey survey;
  LeadQueue leads;
  std::priority_queue<Exploration, std::vector<Exploration>, std::greater<Exploration>> explorationQueue;

  int explorer = -1;
  int explorerGoal = 0;
  long long drivenSegments = 0;
  long long debrisFound = 0;

  void findLastSegments();
  long long explorationPriority(int robot) const;
  bool startStride();

  bool drive(int robot, int limit);
  void investigate(Location debris);
};

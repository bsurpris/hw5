
#include "seafloor_survey.h"

#include <algorithm>
SeafloorSurvey::SeafloorSurvey(int robotCount)
  : debrisByRobot(robotCount)
{
}

void SeafloorSurvey::recordDebris(Location location)
{
  debrisByRobot[location.robot].push_back(location.segment);
}

Signal SeafloorSurvey::getSignal(Location location, const Mothership &mothership) const
{
  const int robotCount = static_cast<int>(debrisByRobot.size());
  const int first = std::max(1, location.segment - SIGNAL_RANGE);
  const int last = std::min(TETHER_LENGTH, location.segment + SIGNAL_RANGE);

  const int pathCount = std::min(3, robotCount);
  Signal signal{0, 0};
  for (int offset = 0; offset < pathCount; ++offset)
  {
    const int robot = (location.robot + robotCount - 1 + offset) % robotCount;
    const int explored = std::min(last, mothership.getRobotPosition(robot));
    if (explored < first)
    {
      continue;
    }
    signal.observed += explored - first + 1;

    const std::vector<int> &debris = debrisByRobot[robot];
    const auto begin = std::lower_bound(debris.begin(), debris.end(), first);
    const auto end = std::upper_bound(begin, debris.end(), last);
    signal.hits += static_cast<int>(end-begin);
  }
  return signal;
}

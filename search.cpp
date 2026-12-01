/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <cmath>
#include <algorithm>

const int SCOUT_SPACING = 3;

const int FOLLOWER_PENALTY = 32;

const int MIN_STRIDE = 5000;
const int STRIDE_DEPTH_DIVISOR = 8;

const int MIN_HITS = 6;
const double DEVIATIONS = 4.0;

const int LEAD_REACH = 5000;

Search::Search(Mothership &mothership)
    : mothership(mothership), survey(mothership.getRobotCount()), leads(mothership.getRobotCount())
{
}

SearchResult Search::findShipwreck()
{
  findLastSegments();

  std::vector<Exploration> initial;
  initial.reserve(mothership.getRobotCount());
  for (int robot = 0; robot < mothership.getRobotCount(); ++robot)
  {
    if (mothership.getRobotPosition(robot) < lastSegments[robot])
    {
      initial.emplace_back(explorationPriority(robot), robot);
    }
  }
  explorationQueue = decltype(explorationQueue)(std::greater<Exploration>(), std::move(initial));

  while (true)
  {
    if(!leads.empty())
    {
      if (explorer != -1)
      {
        explorationQueue.emplace(explorationPriority(explorer), explorer);
        explorer = -1;
      }

      const int robot = leads.strongest();
      const int limit = std::min(leads.getTarget(robot), lastSegments[robot]);
      if(mothership.getRobotPosition(robot) >= limit)
      {
        leads.remove(robot);
      }
      else if (drive(robot, limit))
      {
        return {true, Location{robot, mothership.getRobotPosition(robot)}};
      }
    }
    else
    {
      if (explorer == -1 && !startStride())
      {
        break;
      }

      const int robot = explorer;
      if (drive(robot, lastSegments[robot]))
      {
        return {true, Location{robot, mothership.getRobotPosition(robot)}};
      }

      const int position = mothership.getRobotPosition(robot);
      if (position >= lastSegments[robot])
      {
        explorer = -1;
      }
      else if (position >= explorerGoal)
      {
        explorationQueue.emplace(explorationPriority(robot), robot);
        explorer = -1;
      }
    }
  }
  return {false, Location{}};
}

void Search::findLastSegments()
{
  lastSegments.assign(mothership.getRobotCount(), TETHER_LENGTH);
  for (const Location &abyss : mothership.getAbysses())
  {
    lastSegments[abyss.robot] = std::min(lastSegments[abyss.robot], abyss.segment - 1);
  }
}

long long Search::explorationPriority(int robot) const
{
  const long long depth = mothership.getRobotPosition(robot) + MIN_STRIDE;
  if (robot % SCOUT_SPACING == 0)
  {
    return depth;
  }
  return depth * FOLLOWER_PENALTY;
}

bool Search::startStride()
{
  while (!explorationQueue.empty())
  {
    const auto [priority, robot] = explorationQueue.top();
    explorationQueue.pop();

    const int position = mothership.getRobotPosition(robot);
    if (position >= lastSegments[robot])
    {
      continue;
    }
    if (priority != explorationPriority(robot))
    {
      explorationQueue.emplace(explorationPriority(robot), robot);
      continue;
    }

    explorer = robot;
    explorerGoal = position + std::max(MIN_STRIDE, position / STRIDE_DEPTH_DIVISOR);
    return true;
  }
  return false;
}

bool Search::drive(int robot, int limit)
{
  mothership.switchToRobot(robot);
  const int distance = std::min(MAX_SEGMENTS_PER_DRIVE, limit - mothership.getRobotPosition(robot));
  const DriveResult result = mothership.driveActiveRobot(distance);
  drivenSegments += result.segmentsMoved;

  if (result.reason == DriveStopReason::DebrisFound)
  {
    const Location debris{robot, mothership.getRobotPosition(robot)};
    ++debrisFound;
    survey.recordDebris(debris);
    investigate(debris);
  }
  return result.reason == DriveStopReason::ShipwreckFound;
}

void Search::investigate(Location debris)
{

  const int robotCount = mothership.getRobotCount();
  const double backgroundRate = static_cast<double>(debrisFound) / static_cast<double>(drivenSegments);
  const int target = debris.segment + LEAD_REACH;

  for (int offset = -1; offset <= 1; ++offset)
  {
    const int robot = (debris.robot + robotCount + offset) % robotCount;
    if (mothership.getRobotPosition(robot) >= std::min(target, lastSegments[robot]))
    {
      continue;
    }

    const Signal signal = survey.getSignal({robot, debris.segment}, mothership);
    const double expected = backgroundRate * signal.observed;
    if (signal.hits >= MIN_HITS && signal.hits >= expected + DEVIATIONS * std::sqrt(expected))
    {
      const double density = static_cast<double>(signal.hits) / signal.observed;
      leads.add(robot, target, density);
    }
  }
}
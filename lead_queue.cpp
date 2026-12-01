#include "lead_queue.h"

#include <algorithm>

LeadQueue::LeadQueue(int robotCount)
    : leads(robotCount)
{
}

void LeadQueue::add(int robot, int target, double strength)
{
  Lead &lead = leads[robot];
  if (lead.target != 0)
  {

    if (target <= lead.target)
    {
      target = lead.target;
      if (strength <= lead.strength)
      {
        return;
      }
    }
    ranking.erase(Entry{lead.strength, robot});
  }
  lead = Lead{target, strength};
  ranking.insert(Entry{strength, robot});
}

void LeadQueue::remove(int robot)
{
  Lead &lead = leads[robot];
  if (lead.target != 0)
  {
    ranking.erase(Entry{lead.strength, robot});
    lead = Lead{};
  }
}

bool LeadQueue::empty() const
{
  return ranking.empty();
}

int LeadQueue::strongest() const
{
  return ranking.rbegin() -> robot;
}

int LeadQueue::getTarget(int robot) const
{
  return leads[robot].target;
}
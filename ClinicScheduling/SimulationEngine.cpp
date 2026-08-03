#include "SimulationEngine.h"

SimulationEngine::SimulationEngine(
    int startTime)
    : scheduler(&branches)
{
    if (startTime < 0)
        currentTime = 0;
    else
        currentTime = startTime;

    finished = false;
}

bool SimulationEngine::addBranch(
    Branch* branch)
{
    if (branch == nullptr)
        return false;

    int branchNumber =
        branch->get_Branchnumber();

    if (getBranchByNumber(branchNumber)
        != nullptr)
    {
        return false;
    }

    branches.addLast(branch);

    return true;
}

int SimulationEngine::
getNumberOfBranches() const
{
    return branches.getSize();
}

Branch* SimulationEngine::getBranchAt(
    int index) const
{
    Branch* branch = nullptr;

    if (branches.getEntry(index, branch))
        return branch;

    return nullptr;
}

Branch* SimulationEngine::
getBranchByNumber(
    int branchNumber) const
{
    return scheduler.getBranchByNumber(
        branchNumber);
}

int SimulationEngine::
getCurrentTime() const
{
    return currentTime;
}

bool SimulationEngine::setCurrentTime(
    int timeValue)
{
    if (timeValue < 0)
        return false;

    currentTime = timeValue;

    return true;
}

bool SimulationEngine::advanceTime(
    int steps)
{
    if (steps < 0)
        return false;

    currentTime += steps;

    return true;
}

bool SimulationEngine::
isFinished() const
{
    return finished;
}

void SimulationEngine::setFinished(
    bool state)
{
    finished = state;
}

Scheduler& SimulationEngine::
getScheduler()
{
    return scheduler;
}
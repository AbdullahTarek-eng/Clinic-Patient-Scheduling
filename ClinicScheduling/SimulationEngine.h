#pragma once

#include "Scheduler.h"

class SimulationEngine
{
private:

    int currentTime;

    bool finished;

    LinkedList<Branch*> branches;

    Scheduler scheduler;

public:

    SimulationEngine(
        int startTime = 0);

    bool addBranch(
        Branch* branch);

    int getNumberOfBranches() const;

    Branch* getBranchAt(
        int index) const;

    Branch* getBranchByNumber(
        int branchNumber) const;

    int getCurrentTime() const;

    bool setCurrentTime(
        int timeValue);

    bool advanceTime(
        int steps = 1);

    bool isFinished() const;

    void setFinished(
        bool state);

    Scheduler& getScheduler();
};
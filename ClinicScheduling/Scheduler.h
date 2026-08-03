#pragma once

#include "Branch.h"

class Scheduler
{
private:


    LinkedList<Branch*>* branches;

public:

    Scheduler();

    Scheduler(LinkedList<Branch*>* branchList);

    void setBranches(
        LinkedList<Branch*>* branchList);

    int getNumberOfBranches() const;

    Branch* getBranchAt(int index) const;

    Branch* getBranchByNumber(
        int branchNumber) const;
};
#include "Scheduler.h"

Scheduler::Scheduler()
{
    branches = nullptr;
}

Scheduler::Scheduler(
    LinkedList<Branch*>* branchList)
{
    branches = branchList;
}

void Scheduler::setBranches(
    LinkedList<Branch*>* branchList)
{
    branches = branchList;
}

int Scheduler::getNumberOfBranches() const
{
    if (branches == nullptr)
        return 0;

    return branches->getSize();
}

Branch* Scheduler::getBranchAt(
    int index) const
{
    if (branches == nullptr)
        return nullptr;

    Branch* branch = nullptr;

    if (branches->getEntry(index, branch))
        return branch;

    return nullptr;
}

Branch* Scheduler::getBranchByNumber(
    int branchNumber) const
{
    if (branches == nullptr)
        return nullptr;

    for (int index = 0;
        index < branches->getSize();
        index++)
    {
        Branch* branch = nullptr;

        branches->getEntry(index, branch);

        if (branch != nullptr &&
            branch->get_Branchnumber()
            == branchNumber)
        {
            return branch;
        }
    }

    return nullptr;
}
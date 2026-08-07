#include "Scheduler.h"


Scheduler::Scheduler()
{
    branches = nullptr;
}


Scheduler::Scheduler(LinkedList<Branch*>* branchList)
{
    branches = branchList;
}


void Scheduler::setBranches(LinkedList<Branch*>* branchList)
{
    branches = branchList;
}


int Scheduler::getNumberOfBranches() const
{
    if (branches == nullptr)
        return 0;

    return branches->getSize();
}


Branch* Scheduler::getBranchAt(int index) const
{
    if (branches == nullptr)
        return nullptr;

    Branch* branch = nullptr;

    if (branches->getEntry(index, branch))
        return branch;

    return nullptr;
}


Branch* Scheduler::getBranchByNumber(int branchNumber) const
{
    if (branches == nullptr)
        return nullptr;

    for (int index = 0; index < branches->getSize(); index++)
    {
        Branch* branch = nullptr;

        branches->getEntry(index, branch);

        if (branch != nullptr && branch->get_Branchnumber() == branchNumber)
            return branch;
    }

    return nullptr;
}


Doctor* Scheduler::findAvailableDoctorOfType(Branch* branch, DoctorType type, int currentTime) const
{
    if (branch == nullptr)
        return nullptr;

    for (int i = 0; i < branch->get_NumDoctors(); i++)
    {
        Doctor* doctor = branch->getDoctorAt(i);

        if (doctor == nullptr)
            continue;

        if (doctor->getSpecialization() != type)
            continue;

        if (doctor->getShiftStartTime() > currentTime)
            continue;

        if (doctor->isBusy() || doctor->isOnBreak())
            continue;

        return doctor;
    }

    return nullptr;
}


Doctor* Scheduler::findDoctorForEmergency(Branch* branch, int currentTime) const
{
    Doctor* doctor = findAvailableDoctorOfType(branch, SENIOR, currentTime);

    if (doctor != nullptr)
        return doctor;

    return findAvailableDoctorOfType(branch, JUNIOR, currentTime);
}


Doctor* Scheduler::findDoctorForRegular(Branch* branch, int currentTime) const
{
    Doctor* doctor = findAvailableDoctorOfType(branch, JUNIOR, currentTime);

    if (doctor != nullptr)
        return doctor;

    return findAvailableDoctorOfType(branch, SENIOR, currentTime);
}
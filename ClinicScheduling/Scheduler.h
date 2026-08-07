#pragma once

#include "Branch.h"

class Scheduler
{
private:
    LinkedList<Branch*>* branches;

    Doctor* findAvailableDoctorOfType(Branch* branch, DoctorType type, int currentTime) const;

public:
    Scheduler();
    Scheduler(LinkedList<Branch*>* branchList);

    void setBranches(LinkedList<Branch*>* branchList);

    int getNumberOfBranches() const;

    Branch* getBranchAt(int index) const;
    Branch* getBranchByNumber(int branchNumber) const;

    Doctor* findDoctorForEmergency(Branch* branch, int currentTime) const;
    Doctor* findDoctorForRegular(Branch* branch, int currentTime) const;
};
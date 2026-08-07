#pragma once

#include <string>
#include "LinkedList.h"
#include "LinkedQueue.h"
#include "Branch.h"
#include "Doctor.h"
#include "Event.h"

class FileManager
{
private:
    int numBranches;
    int setupDuration;
    int wrapupDuration;
    int seniorPerTest;
    int juniorPerTest;
    int autoEscalationLimit;

    LinkedList<Branch*> branches;
    LinkedQueue<Event*> events;

    int nextDoctorId; 

    Branch* findBranchByNumber(int number) const;

public:
    FileManager();
    ~FileManager();
    // Reads the whole input file and fills branches/events/constants.
    // Returns false if the file could not be opened.
    bool loadFile(const std::string& fileName);

    int getSetupDuration() const;
    int getWrapupDuration() const;
    int getSeniorPerTest() const;
    int getJuniorPerTest() const;
    int getAutoEscalationLimit() const;
    int getNumBranches() const;

    LinkedList<Branch*>* getBranches();
    LinkedQueue<Event*>* getEvents();
};
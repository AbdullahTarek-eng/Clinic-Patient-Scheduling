#pragma once

#include <string>
#include "LinkedList.h"
#include "LinkedQueue.h"
#include "Branch.h"
#include "Doctor.h"
#include "Event.h"

class SimulationEngine;

class FileManager {
private:
	int totalPatients;
	int totalRegularPatients;
	int totalEmergencyPatients;
	int numBranches;
	int setupDuration;
	int wrapupDuration;
	int seniorPerTest;
	int juniorPerTest;
	int autoEscalationLimit;

	LinkedList<Branch*> branches;
	LinkedQueue<Event*> events;

	int nextDoctorId;

	int** distanceTable;

	Branch* findBranchByNumber(int number)const;

public:
	FileManager();
	~FileManager();

	bool loadFile(const std::string& fileName);
	bool writeOutput(const std::string& fileName, const SimulationEngine& engine)const;

	int getSetupDuration()const;
	int getWrapupDuration()const;
	int getSeniorPerTest()const;
	int getJuniorPerTest()const;
	int getAutoEscalationLimit()const;
	int getNumBranches()const;

	bool hasDistanceTable()const;
	int getDistance(int fromBranch, int toBranch)const;

	LinkedList<Branch*>* getBranches();
	LinkedQueue<Event*>* getEvents();
};
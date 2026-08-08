#pragma once

#include "Scheduler.h"
#include "EventProcessor.h"
#include "RegularPatientManager.h"
#include "LinkedQueue.h"
#include "LinkedList.h"
#include "Event.h"

class FileManager;

class SimulationEngine{
private:
	struct VisitRecord{
		Doctor* doctor;
		Patient* patient;
		int finishTime;

		VisitRecord(Doctor* d,Patient* p,int finish){
			doctor=d;
			patient=p;
			finishTime=finish;
		}
	};

	struct BreakRecord{
		Doctor* doctor;
		int finishTime;

		BreakRecord(Doctor* d,int finish){
			doctor=d;
			finishTime=finish;
		}
	};

	struct TransferRecord{
		Patient* patient;
		Doctor* doctor;
		int destinationBranch;
		int arrivalTime;

		TransferRecord(Patient* p,Doctor* d,int branch,int arrival){
			patient=p;
			doctor=d;
			destinationBranch=branch;
			arrivalTime=arrival;
		}
	};

	int currentTime;
	bool finished;

	int setupDuration;
	int wrapupDuration;
	int seniorPerTest;
	int juniorPerTest;
	int autoEscalationLimit;

	int totalAutoEscalated;

	LinkedList<Branch*> branches;

	Scheduler scheduler;

	LinkedQueue<Event*>* events;

	RegularPatientManager regularManager;

	EventProcessor* eventProcessor;

	FileManager* fileManager;

	LinkedList<VisitRecord*> activeVisits;
	LinkedList<BreakRecord*> activeBreaks;
	LinkedList<TransferRecord*> activeTransfers;
	LinkedList<Patient*> completedPatients;

	int calculateVisitDuration(Patient* patient,Doctor* doctor)const;

	void processFinishedVisits();
	void processFinishedBreaks();
	void processFinishedTransfers();

	void automaticallyEscalatePatients();
	void processSmartTransfers();

	void assignWaitingPatients();
	void assignPatientsInBranch(Branch* branch);
	void startVisit(Patient* patient,Doctor* doctor);

	Doctor* findNearestTransferDoctor(Patient* patient,Branch* currentBranch,int& destinationBranch)const;

	bool hasPendingWork()const;

	bool interactiveMode;

public:
	SimulationEngine(
		int setup,
		int wrapup,
		int seniorTestDuration,
		int juniorTestDuration,
		int autoEscalation,
		LinkedQueue<Event*>* eventQueue,
		int startTime=0
	);

	~SimulationEngine();

	bool addBranch(Branch* branch);

	int getNumberOfBranches()const;
	Branch* getBranchAt(int index)const;
	Branch* getBranchByNumber(int branchNumber)const;

	int getCurrentTime()const;

	bool setCurrentTime(int timeValue);
	bool advanceTime(int steps=1);

	bool isFinished()const;
	void setFinished(bool state);

	int getCompletedCount()const;
	Patient* getCompletedPatientAt(int index)const;

	int getActiveVisitCount()const;
	Patient* getActiveVisitPatientAt(int index)const;

	int getVisitFinishTime(Doctor* doctor)const;
	int getBreakFinishTime(Doctor* doctor)const;

	int getTotalAutoEscalated()const;

	void setFileManager(FileManager* manager);

	bool runOneTimeStep();
	void run();

	Scheduler& getScheduler();

	void setInteractiveMode(bool mode);
	void printSimulationState()const;
	void waitForNextStep()const;
};
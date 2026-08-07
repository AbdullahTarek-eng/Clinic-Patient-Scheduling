#pragma once
#include "Scheduler.h"
#include "EventProcessor.h"
#include "RegularPatientManager.h"
#include "LinkedQueue.h"
#include "Event.h"

class SimulationEngine
{
private:

    struct VisitRecord
    {
        Doctor* doctor;
        Patient* patient;
        int finishTime;

        VisitRecord(Doctor* d, Patient* p, int finish)
        {
            doctor = d;
            patient = p;
            finishTime = finish;
        }
    };

    struct BreakRecord
    {
        Doctor* doctor;
        int finishTime;

        BreakRecord(Doctor* d, int finish)
        {
            doctor = d;
            finishTime = finish;
        }
    };

    int currentTime;
    bool finished;

    int setupDuration;
    int wrapupDuration;
    int seniorPerTest;
    int juniorPerTest;
    int autoEscalationLimit;

    LinkedList<Branch*> branches;

    Scheduler scheduler;

    LinkedQueue<Event*>* events;

    RegularPatientManager regularManager;

    EventProcessor* eventProcessor;

    LinkedList<VisitRecord*> activeVisits;

    LinkedList<BreakRecord*> activeBreaks;

    LinkedList<Patient*> completedPatients;

    int calculateVisitDuration(Patient* patient, Doctor* doctor) const;

    void processFinishedVisits();

    void processFinishedBreaks();

    void automaticallyEscalatePatients();

    void assignWaitingPatients();

    void assignPatientsInBranch(Branch* branch);

    void startVisit(Patient* patient, Doctor* doctor);

    bool hasPendingWork() const;
    
    //bonus 1
    bool interactiveMode;

public:

    SimulationEngine(int setup, int wrapup, int seniorTestDuration, int juniorTestDuration, int autoEscalation, LinkedQueue<Event*>* eventQueue, int startTime = 0);

    ~SimulationEngine();

    bool addBranch(Branch* branch);

    int getNumberOfBranches() const;

    Branch* getBranchAt(int index) const;

    Branch* getBranchByNumber(int branchNumber) const;

    int getCurrentTime() const;

    bool setCurrentTime(int timeValue);

    bool advanceTime(int steps = 1);

    bool isFinished() const;

    void setFinished(bool state);

    int getCompletedCount() const;

    Patient* getCompletedPatientAt(int index) const;

    bool runOneTimeStep();

    void run();

    Scheduler& getScheduler();


    //Bonus 1
    void setInteractiveMode(bool mode);

    void printSimulationState() const;

    void waitForNextStep() const;
};
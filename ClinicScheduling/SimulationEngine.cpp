#include "SimulationEngine.h"
#include "iostream"

using namespace std;



SimulationEngine::SimulationEngine(int setup, int wrapup, int seniorTestDuration, int juniorTestDuration, int autoEscalation, LinkedQueue<Event*>*eventQueue, int startTime)
    : scheduler(&branches)
{
    if (startTime < 0)
        currentTime = 0;
    else
        currentTime = startTime;
    finished = false;
    setupDuration = setup;
    wrapupDuration = wrapup;
    seniorPerTest = seniorTestDuration;
    juniorPerTest = juniorTestDuration;
    autoEscalationLimit = autoEscalation;
    events = eventQueue;
    eventProcessor = new EventProcessor(events, &scheduler, &regularManager);
    //bonus1
    interactiveMode = false;
}


SimulationEngine::~SimulationEngine()
{
    VisitRecord* visit = nullptr;

    while (activeVisits.removeFirst(visit))
    {
        delete visit;
    }

    BreakRecord* breakRecord = nullptr;

    while (activeBreaks.removeFirst(breakRecord))
    {
        delete breakRecord;
    }

    delete eventProcessor;
    eventProcessor = nullptr;
}


bool SimulationEngine::addBranch(Branch* branch)
{
    if (branch == nullptr)
        return false;

    int branchNumber = branch->get_Branchnumber();

    if (getBranchByNumber(branchNumber) != nullptr)
        return false;

    branches.addLast(branch);

    return true;
}


int SimulationEngine::getNumberOfBranches() const
{
    return branches.getSize();
}


Branch* SimulationEngine::getBranchAt(int index) const
{
    Branch* branch = nullptr;

    if (branches.getEntry(index, branch))
        return branch;

    return nullptr;
}


Branch* SimulationEngine::getBranchByNumber(int branchNumber) const
{
    return scheduler.getBranchByNumber(branchNumber);
}


int SimulationEngine::getCurrentTime() const
{
    return currentTime;
}


bool SimulationEngine::setCurrentTime(int timeValue)
{
    if (timeValue < 0)
        return false;

    currentTime = timeValue;

    return true;
}


bool SimulationEngine::advanceTime(int steps)
{
    if (steps < 0)
        return false;

    currentTime += steps;

    return true;
}


bool SimulationEngine::isFinished() const
{
    return finished;
}


void SimulationEngine::setFinished(bool state)
{
    finished = state;
}


int SimulationEngine::getCompletedCount() const
{
    return completedPatients.getSize();
}


Patient* SimulationEngine::getCompletedPatientAt(int index) const
{
    Patient* patient = nullptr;

    if (completedPatients.getEntry(index, patient))
        return patient;

    return nullptr;
}


int SimulationEngine::calculateVisitDuration(Patient* patient, Doctor* doctor) const
{
    if (patient == nullptr || doctor == nullptr)
        return 0;

    int perTestDuration;

    if (doctor->getSpecialization() == SENIOR)
        perTestDuration = seniorPerTest;
    else
        perTestDuration = juniorPerTest;

    int visitDuration = setupDuration + wrapupDuration + patient->getNumberOfTests() * perTestDuration;

    return visitDuration;
}


void SimulationEngine::processFinishedVisits()
{
    int index = 0;

    while (index < activeVisits.getSize())
    {
        VisitRecord* visit = nullptr;

        activeVisits.getEntry(index, visit);

        if (visit == nullptr)
        {
            index++;
            continue;
        }

        if (visit->finishTime > currentTime)
        {
            index++;
            continue;
        }

        Doctor* doctor = visit->doctor;
        Patient* patient = visit->patient;

        if (doctor != nullptr)
        {
            doctor->setBusy(false);
            doctor->setCurrentPatient(nullptr);

            doctor->incrementPatientsServed();

            int breakAfter = doctor->getBreakAfter();

            if (breakAfter > 0 && doctor->getPatientsServed() % breakAfter == 0 && doctor->getBreakDuration() > 0)
            {
                doctor->setOnBreak(true);

                int breakFinishTime = currentTime + doctor->getBreakDuration();

                BreakRecord* newBreak = new BreakRecord(doctor, breakFinishTime);

                activeBreaks.addLast(newBreak);
            }
        }

        if (patient != nullptr)
            completedPatients.addLast(patient);

        activeVisits.remove(visit);

        delete visit;
    }
}


void SimulationEngine::processFinishedBreaks()
{
    int index = 0;

    while (index < activeBreaks.getSize())
    {
        BreakRecord* breakRecord = nullptr;

        activeBreaks.getEntry(index, breakRecord);

        if (breakRecord == nullptr)
        {
            index++;
            continue;
        }

        if (breakRecord->finishTime > currentTime)
        {
            index++;
            continue;
        }

        if (breakRecord->doctor != nullptr)
            breakRecord->doctor->setOnBreak(false);

        activeBreaks.remove(breakRecord);

        delete breakRecord;
    }
}


void SimulationEngine::automaticallyEscalatePatients()
{
    for (int i = 0; i < branches.getSize(); i++)
    {
        Branch* branch = nullptr;

        branches.getEntry(i, branch);

        if (branch == nullptr)
            continue;

        regularManager.automaticallyEscalate(branch, currentTime, autoEscalationLimit);
    }
}


void SimulationEngine::startVisit(Patient* patient, Doctor* doctor)
{
    if (patient == nullptr || doctor == nullptr)
        return;

    int visitDuration = calculateVisitDuration(patient, doctor);

    regularManager.updatePatientTimes(patient, currentTime, visitDuration);

    doctor->setBusy(true);
    doctor->setCurrentPatient(patient);

    VisitRecord* visit = new VisitRecord(doctor, patient, patient->getFinishTime());

    activeVisits.addLast(visit);
}


void SimulationEngine::assignPatientsInBranch(Branch* branch)
{
    if (branch == nullptr)
        return;

    while (!branch->isEmergencyWaitingEmpty())
    {
        Doctor* doctor = scheduler.findDoctorForEmergency(branch, currentTime);

        if (doctor == nullptr)
            break;

        Patient* patient = branch->removeNextEmergencyPatient();

        if (patient == nullptr)
            break;

        startVisit(patient, doctor);
    }

    while (!branch->isRegularWaitingEmpty())
    {
        Doctor* doctor = scheduler.findDoctorForRegular(branch, currentTime);

        if (doctor == nullptr)
            break;

        Patient* patient = branch->removeNextRegularPatient();

        if (patient == nullptr)
            break;

        startVisit(patient, doctor);
    }
}


void SimulationEngine::assignWaitingPatients()
{
    for (int i = 0; i < branches.getSize(); i++)
    {
        Branch* branch = nullptr;

        branches.getEntry(i, branch);

        assignPatientsInBranch(branch);
    }
}


bool SimulationEngine::hasPendingWork() const
{
    if (events != nullptr && !events->isEmpty())
        return true;

    if (!activeVisits.isEmpty())
        return true;

    for (int i = 0; i < branches.getSize(); i++)
    {
        Branch* branch = nullptr;

        branches.getEntry(i, branch);

        if (branch == nullptr)
            continue;

        if (!branch->isEmergencyWaitingEmpty())
            return true;

        if (!branch->isRegularWaitingEmpty())
            return true;
    }

    return false;
}


bool SimulationEngine::runOneTimeStep()
{
    if (finished)
        return false;

    if (eventProcessor != nullptr)
        eventProcessor->processEvents(currentTime);

    processFinishedVisits();

    processFinishedBreaks();

    automaticallyEscalatePatients();

    assignWaitingPatients();

    finished = !hasPendingWork();

    if (!finished)
        advanceTime();

    return true;
}


void SimulationEngine::run()
{
    while (!finished) {

        runOneTimeStep();


        //bonus1
        if (interactiveMode)
        {
            printSimulationState();
            waitForNextStep();
        }

    }
}


Scheduler& SimulationEngine::getScheduler()
{
    return scheduler;
}

//Bonus 1
void SimulationEngine::setInteractiveMode(bool mode)
{
    interactiveMode = mode;
}

//bonus1
void SimulationEngine::waitForNextStep() const
{
    if (interactiveMode)
    {
        cout << "Press ENTER to continue...";
        cin.get();
    }
}

//bonus1
void SimulationEngine::printSimulationState() const
{
    cout << "\n=============================================\n";
    cout << "Current Time: " << currentTime << endl;
    cout << "=============================================\n";

    for (int i = 0; i < branches.getSize(); i++)
    {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);

        if (branch == nullptr)
            continue;

        cout << "\nBranch " << branch->get_Branchnumber() << endl;
        cout << "---------------------------------------------" << endl;

        branch->printDoctors(currentTime);

        cout << endl;
        branch->printEmergencyQueue();
        branch->printRegularQueue();
    }

    cout << "\n---------------------------------------------" << endl;
    cout << "Patients Currently In Visit" << endl;

    if (activeVisits.isEmpty())
    {
        cout << "None" << endl;
    }
    else
    {
        for (int i = 0; i < activeVisits.getSize(); i++)
        {
            VisitRecord* visit = nullptr;
            activeVisits.getEntry(i, visit);

            if (visit == nullptr)
                continue;

            cout << "Patient "
                 << visit->patient->getID()
                 << " --> Doctor "
                 << visit->doctor->getDoctorID()
                 << " (Ends at "
                 << visit->finishTime
                 << ")" << endl;
        }
    }

    cout << "\n---------------------------------------------" << endl;
    cout << "Completed Patients : "
         << completedPatients.getSize() << endl;

    cout << "=============================================\n";
}
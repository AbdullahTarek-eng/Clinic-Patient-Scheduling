#include "SimulationEngine.h"
#include "FileManager.h"
#include <iostream>
using namespace std;

SimulationEngine::SimulationEngine(int setup, int wrapup, int seniorTestDuration, int juniorTestDuration, int autoEscalation, LinkedQueue<Event*>* eventQueue, int startTime)
    :scheduler(&branches) {
    if (startTime < 0) {
        currentTime = 0;
    }
    else {
        currentTime = startTime;
    }
    finished = false;
    setupDuration = setup;
    wrapupDuration = wrapup;
    seniorPerTest = seniorTestDuration;
    juniorPerTest = juniorTestDuration;
    autoEscalationLimit = autoEscalation;
    totalAutoEscalated = 0;
    events = eventQueue;
    eventProcessor = new EventProcessor(events, &scheduler, &regularManager);
    fileManager = nullptr;
    interactiveMode = false;
}

SimulationEngine::~SimulationEngine() {
    VisitRecord* visit = nullptr;
    while (activeVisits.removeFirst(visit)) {
        delete visit;
    }
    BreakRecord* breakRecord = nullptr;
    while (activeBreaks.removeFirst(breakRecord)) {
        delete breakRecord;
    }
    TransferRecord* transfer = nullptr;
    while (activeTransfers.removeFirst(transfer)) {
        if (transfer != nullptr && transfer->doctor != nullptr) {
            transfer->doctor->clearReservation();
        }
        delete transfer;
    }
    delete eventProcessor;
    eventProcessor = nullptr;
}

bool SimulationEngine::addBranch(Branch* branch) {
    if (branch == nullptr) {
        return false;
    }
    int branchNumber = branch->get_Branchnumber();
    if (getBranchByNumber(branchNumber) != nullptr) {
        return false;
    }
    branches.addLast(branch);
    return true;
}

int SimulationEngine::getNumberOfBranches()const {
    return branches.getSize();
}

Branch* SimulationEngine::getBranchAt(int index)const {
    Branch* branch = nullptr;
    if (branches.getEntry(index, branch)) {
        return branch;
    }
    return nullptr;
}

Branch* SimulationEngine::getBranchByNumber(int branchNumber)const {
    return scheduler.getBranchByNumber(branchNumber);
}

int SimulationEngine::getCurrentTime()const {
    return currentTime;
}

bool SimulationEngine::setCurrentTime(int timeValue) {
    if (timeValue < 0) {
        return false;
    }
    currentTime = timeValue;
    return true;
}

bool SimulationEngine::advanceTime(int steps) {
    if (steps < 0) {
        return false;
    }
    currentTime += steps;
    return true;
}

bool SimulationEngine::isFinished()const {
    return finished;
}

void SimulationEngine::setFinished(bool state) {
    finished = state;
}

int SimulationEngine::getCompletedCount()const {
    return completedPatients.getSize();
}

Patient* SimulationEngine::getCompletedPatientAt(int index)const {
    Patient* patient = nullptr;
    if (completedPatients.getEntry(index, patient)) {
        return patient;
    }
    return nullptr;
}

int SimulationEngine::getActiveVisitCount()const {
    return activeVisits.getSize();
}

Patient* SimulationEngine::getActiveVisitPatientAt(int index)const {
    VisitRecord* visit = nullptr;
    if (activeVisits.getEntry(index, visit)) {
        if (visit != nullptr) {
            return visit->patient;
        }
    }
    return nullptr;
}

int SimulationEngine::getVisitFinishTime(Doctor* doctor)const {
    if (doctor == nullptr) {
        return -1;
    }
    for (int i = 0; i < activeVisits.getSize(); i++) {
        VisitRecord* visit = nullptr;
        activeVisits.getEntry(i, visit);
        if (visit != nullptr && visit->doctor == doctor) {
            return visit->finishTime;
        }
    }
    return -1;
}

int SimulationEngine::getBreakFinishTime(Doctor* doctor)const {
    if (doctor == nullptr) {
        return -1;
    }
    for (int i = 0; i < activeBreaks.getSize(); i++) {
        BreakRecord* breakRecord = nullptr;
        activeBreaks.getEntry(i, breakRecord);
        if (breakRecord != nullptr && breakRecord->doctor == doctor) {
            return breakRecord->finishTime;
        }
    }
    return -1;
}

int SimulationEngine::getTotalAutoEscalated()const {
    return totalAutoEscalated;
}

void SimulationEngine::setFileManager(FileManager* manager) {
    fileManager = manager;
}

int SimulationEngine::calculateVisitDuration(Patient* patient, Doctor* doctor)const {
    if (patient == nullptr || doctor == nullptr) {
        return 0;
    }
    int perTestDuration;
    if (doctor->getSpecialization() == SENIOR) {
        perTestDuration = seniorPerTest;
    }
    else {
        perTestDuration = juniorPerTest;
    }
    int visitDuration =
        setupDuration +
        wrapupDuration +
        patient->getNumberOfTests() * perTestDuration;
    return visitDuration;
}

void SimulationEngine::processFinishedVisits() {
    int index = 0;
    while (index < activeVisits.getSize()) {
        VisitRecord* visit = nullptr;
        activeVisits.getEntry(index, visit);
        if (visit == nullptr) {
            index++;
            continue;
        }
        if (visit->finishTime > currentTime) {
            index++;
            continue;
        }
        Doctor* doctor = visit->doctor;
        Patient* patient = visit->patient;
        if (doctor != nullptr) {
            doctor->setBusy(false);
            doctor->setCurrentPatient(nullptr);
            doctor->incrementPatientsServed();
            int breakAfter = doctor->getBreakAfter();
            if (breakAfter > 0 && doctor->getPatientsServed() % breakAfter == 0 && doctor->getBreakDuration() > 0) {
                doctor->setOnBreak(true);
                int breakFinishTime = currentTime + doctor->getBreakDuration();
                BreakRecord* newBreak = new BreakRecord(doctor, breakFinishTime);
                activeBreaks.addLast(newBreak);
            }
        }
        if (patient != nullptr) {
            completedPatients.addLast(patient);
        }
        activeVisits.remove(visit);
        delete visit;
    }
}

void SimulationEngine::processFinishedBreaks() {
    int index = 0;
    while (index < activeBreaks.getSize()) {
        BreakRecord* breakRecord = nullptr;
        activeBreaks.getEntry(index, breakRecord);
        if (breakRecord == nullptr) {
            index++;
            continue;
        }
        if (breakRecord->finishTime > currentTime) {
            index++;
            continue;
        }
        if (breakRecord->doctor != nullptr) {
            breakRecord->doctor->setOnBreak(false);
        }
        activeBreaks.remove(breakRecord);
        delete breakRecord;
    }
}

void SimulationEngine::processFinishedTransfers() {
    int index = 0;
    while (index < activeTransfers.getSize()) {
        TransferRecord* transfer = nullptr;
        activeTransfers.getEntry(index, transfer);
        if (transfer == nullptr) {
            index++;
            continue;
        }
        if (transfer->arrivalTime > currentTime) {
            index++;
            continue;
        }
        Patient* patient = transfer->patient;
        Doctor* doctor = transfer->doctor;
        if (patient != nullptr && doctor != nullptr) {
            patient->setBranchNumber(transfer->destinationBranch);
            doctor->clearReservation();
            startVisit(patient, doctor);
        }
        activeTransfers.remove(transfer);
        delete transfer;
    }
}

void SimulationEngine::automaticallyEscalatePatients() {
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        if (branch == nullptr) {
            continue;
        }
        int escalated = regularManager.automaticallyEscalate(
            branch,
            currentTime,
            autoEscalationLimit
        );
        totalAutoEscalated += escalated;
    }
}

void SimulationEngine::startVisit(Patient* patient, Doctor* doctor) {
    if (patient == nullptr || doctor == nullptr) {
        return;
    }
    int visitDuration = calculateVisitDuration(patient, doctor);
    regularManager.updatePatientTimes(
        patient,
        currentTime,
        visitDuration
    );
    doctor->setBusy(true);
    doctor->setCurrentPatient(patient);
    VisitRecord* visit =
        new VisitRecord(
            doctor,
            patient,
            patient->getFinishTime()
        );
    activeVisits.addLast(visit);
}

void SimulationEngine::assignPatientsInBranch(Branch* branch) {
    if (branch == nullptr) {
        return;
    }
    while (!branch->isEmergencyWaitingEmpty()) {
        Doctor* doctor =
            scheduler.findDoctorForEmergency(
                branch,
                currentTime
            );
        if (doctor == nullptr) {
            break;
        }
        Patient* patient =
            branch->removeNextEmergencyPatient();
        if (patient == nullptr) {
            break;
        }
        startVisit(patient, doctor);
    }
    while (!branch->isRegularWaitingEmpty()) {
        Doctor* doctor =
            scheduler.findDoctorForRegular(
                branch,
                currentTime
            );
        if (doctor == nullptr) {
            break;
        }
        Patient* patient =
            branch->removeNextRegularPatient();
        if (patient == nullptr) {
            break;
        }
        startVisit(patient, doctor);
    }
}

void SimulationEngine::assignWaitingPatients() {
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        assignPatientsInBranch(branch);
    }
}

Doctor* SimulationEngine::findNearestTransferDoctor(
    Patient* patient,
    Branch* currentBranch,
    int& destinationBranch
)const {
    destinationBranch = -1;
    if (patient == nullptr || currentBranch == nullptr ||
        fileManager == nullptr || !fileManager->hasDistanceTable()) {
        return nullptr;
    }
    Doctor* bestDoctor = nullptr;
    int bestDistance = -1;
    int currentBranchNumber = currentBranch->get_Branchnumber();
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        if (branch == nullptr) {
            continue;
        }
        int branchNumber = branch->get_Branchnumber();
        if (branchNumber == currentBranchNumber) {
            continue;
        }
        int distance = fileManager->getDistance(currentBranchNumber, branchNumber);
        if (distance < 0) {
            continue;
        }
        Doctor* doctor = nullptr;
        if (patient->getType() == 'E') {
            doctor = scheduler.findDoctorForEmergency(branch, currentTime);
        }
        else if (patient->getType() == 'R') {
            doctor = scheduler.findDoctorForRegular(branch, currentTime);
        }
        if (doctor == nullptr) {
            continue;
        }
        if (bestDoctor == nullptr ||
            distance < bestDistance ||
            (distance == bestDistance && branchNumber < destinationBranch)) {
            bestDoctor = doctor;
            bestDistance = distance;
            destinationBranch = branchNumber;
        }
    }
    return bestDoctor;
}

void SimulationEngine::processSmartTransfers() {
    if (fileManager == nullptr || !fileManager->hasDistanceTable()) {
        return;
    }
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        if (branch == nullptr) {
            continue;
        }
        for (int queueType = 0; queueType < 2; queueType++) {
            bool emergencyQueue = (queueType == 0);
            int index = 0;
            while (true) {
                int count = emergencyQueue ?
                    branch->get_NumEmergencyWaiting() :
                    branch->get_NumRegularWaiting();
                if (index >= count) {
                    break;
                }
                Patient* patient = emergencyQueue ?
                    branch->getEmergencyPatientAt(index) :
                    branch->getRegularPatientAt(index);
                if (patient == nullptr ||
                    patient->hasTransferred() ||
                    currentTime - patient->getCheckInTime() <= autoEscalationLimit) {
                    index++;
                    continue;
                }
                int destinationBranch = -1;
                Doctor* doctor = findNearestTransferDoctor(
                    patient,
                    branch,
                    destinationBranch
                );
                if (doctor == nullptr) {
                    index++;
                    continue;
                }
                int distance = fileManager->getDistance(
                    branch->get_Branchnumber(),
                    destinationBranch
                );
                bool removed;
                if (emergencyQueue) {
                    removed = branch->removeEmergencyPatientByID(patient->getID());
                }
                else {
                    removed = branch->removeRegularPatientByID(patient->getID());
                }
                if (!removed) {
                    index++;
                    continue;
                }
                patient->setTransferred(true);
                int arrivalTime = currentTime + distance;
                if (distance == 0) {
                    patient->setBranchNumber(destinationBranch);
                    startVisit(patient, doctor);
                    continue;
                }
                doctor->reserveForTransfer(patient, arrivalTime);
                TransferRecord* transfer = new TransferRecord(
                    patient,
                    doctor,
                    destinationBranch,
                    arrivalTime
                );
                activeTransfers.addLast(transfer);
            }
        }
    }
}

bool SimulationEngine::hasPendingWork()const {
    if (events != nullptr && !events->isEmpty()) {
        return true;
    }
    if (!activeVisits.isEmpty()) {
        return true;
    }
    if (!activeTransfers.isEmpty()) {
        return true;
    }
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        if (branch == nullptr) {
            continue;
        }
        if (!branch->isEmergencyWaitingEmpty()) {
            return true;
        }
        if (!branch->isRegularWaitingEmpty()) {
            return true;
        }
    }
    return false;
}

bool SimulationEngine::runOneTimeStep() {
    if (finished) {
        return false;
    }
    if (eventProcessor != nullptr) {
        eventProcessor->processEvents(currentTime);
    }
    processFinishedVisits();
    processFinishedBreaks();
    processFinishedTransfers();
    automaticallyEscalatePatients();
    assignWaitingPatients();
    processSmartTransfers();
    finished = !hasPendingWork();
    if (!finished) {
        advanceTime();
    }
    return true;
}

void SimulationEngine::run() {
    while (!finished) {
        runOneTimeStep();
        if (interactiveMode) {
            printSimulationState();
            if (!finished) {
                waitForNextStep();
            }
        }
    }
}

Scheduler& SimulationEngine::getScheduler() {
    return scheduler;
}

void SimulationEngine::setInteractiveMode(bool mode) {
    interactiveMode = mode;
}

void SimulationEngine::waitForNextStep()const {
    if (interactiveMode) {
        cout << "Press ENTER to continue...";
        cin.get();
    }
}

void SimulationEngine::printSimulationState()const {
    int displayTime = currentTime;
    if (!finished && displayTime > 0) {
        displayTime--;
    }
    cout << "\n=============================================\n";
    cout << "Timestep: " << displayTime << endl;
    cout << "=============================================\n";
    for (int i = 0; i < branches.getSize(); i++) {
        Branch* branch = nullptr;
        branches.getEntry(i, branch);
        if (branch == nullptr) {
            continue;
        }
        cout << "\nBranch " << branch->get_Branchnumber() << endl;
        cout << "---------------------------------------------" << endl;
        for (int j = 0; j < branch->get_NumDoctors(); j++) {
            Doctor* doctor = branch->getDoctorAt(j);
            if (doctor == nullptr) {
                continue;
            }
            cout << "Dr ";
            if (doctor->getSpecialization() == SENIOR) {
                cout << "S";
            }
            else {
                cout << "J";
            }
            cout << doctor->getDoctorID() << ": ";
            if (displayTime < doctor->getShiftStartTime()) {
                cout << "Shift not started yet";
                cout << " until t=" << doctor->getShiftStartTime();
            }
            else if (doctor->isOnBreak()) {
                cout << "On Break";
                int finishTime = getBreakFinishTime(doctor);
                if (finishTime >= 0) {
                    cout << " until t=" << finishTime;
                }
            }
            else if (doctor->isBusy()) {
                cout << "Busy";
                Patient* patient = doctor->getCurrentPatient();
                if (patient != nullptr) {
                    cout << " with Patient " << patient->getID();
                }
                int finishTime = getVisitFinishTime(doctor);
                if (finishTime >= 0) {
                    cout << " until t=" << finishTime;
                }
            }
            else if (doctor->isReserved()) {
                cout << "Reserved";
                Patient* patient = doctor->getReservedPatient();
                if (patient != nullptr) {
                    cout << " for Patient " << patient->getID();
                }
                cout << " until t=" << doctor->getReservationArrivalTime();
            }
            else {
                cout << "Free";
            }
            cout << endl;
        }
        cout << endl;
        branch->printEmergencyQueue();
        branch->printRegularQueue();
    }
    cout << "\n---------------------------------------------" << endl;
    cout << "Patients Currently In Visit" << endl;
    if (activeVisits.isEmpty()) {
        cout << "None" << endl;
    }
    else {
        for (int i = 0; i < activeVisits.getSize(); i++) {
            VisitRecord* visit = nullptr;
            activeVisits.getEntry(i, visit);
            if (visit == nullptr) {
                continue;
            }
            cout << "Patient " << visit->patient->getID();
            cout << " --> Dr ";
            if (visit->doctor->getSpecialization() == SENIOR) {
                cout << "S";
            }
            else {
                cout << "J";
            }
            cout << visit->doctor->getDoctorID();
            cout << " until t=" << visit->finishTime << endl;
        }
    }
    cout << "\n---------------------------------------------" << endl;
    cout << "Done so far: " << completedPatients.getSize() << endl;
    cout << "=============================================\n";
}
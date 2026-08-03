#include <iostream>
using std::cout;
#include "RegularPatientManager.h"
#include "Branch.h"
#include "Patient.h"
#include "PriorityQueue.h"
int RegularPatientManager::calculatePriority(const Patient* patient) const{
    if (patient == nullptr){
        return 0;
    }
    return -(5 * patient->getCheckInTime()+ patient->getNumberOfTests());
}
bool RegularPatientManager::addRegularPatient(Branch* branch,Patient* patient){
    if (branch == nullptr || patient == nullptr){
        return false;
    }
    if (patient->getType() != 'R'){
        return false;
    }
    if (patient->getBranchNumber()!= branch->get_Branchnumber()){
        return false;
    }
    int priority = calculatePriority(patient);
    branch->Add_RegularWaiting(patient, priority);
    return true;
}
Patient* RegularPatientManager::peekNextRegularPatient(Branch* branch) const{
    if (branch == nullptr){
        return nullptr;
    }
    return branch->peekNextRegularPatient();
}
Patient* RegularPatientManager::removeNextRegularPatient(Branch* branch){
    if (branch == nullptr){
        return nullptr;
    }
    return branch->removeNextRegularPatient();
}
Patient* RegularPatientManager::removeRegularPatientByID(Branch* branch,int patientID){
    if (branch == nullptr){
        return nullptr;
    }
    PriorityQueue<Patient*> remainingPatients;
    Patient* foundPatient = nullptr;
    int originalPatientCount =branch->get_NumRegularWaiting();
    for (int i = 0; i < originalPatientCount; i++){
        Patient* currentPatient =branch->removeNextRegularPatient();
        if (currentPatient == nullptr){
            continue;
        }
        if (foundPatient == nullptr&& currentPatient->getID() == patientID){
            foundPatient = currentPatient;
        }
        else{
            int priority =calculatePriority(currentPatient);
            remainingPatients.enqueue(currentPatient,priority);
        }
    }
    Patient* patientToRestore = nullptr;
    while (remainingPatients.dequeue(patientToRestore)){
        int priority =calculatePriority(patientToRestore);
        branch->Add_RegularWaiting(patientToRestore,priority);
    }
    return foundPatient;
}
Patient* RegularPatientManager::escalateRegularPatient(Branch* branch,int patientID,bool automatic){
    if (branch == nullptr){
        return nullptr;
    }
    Patient* patient =removeRegularPatientByID(branch, patientID);
    if (patient == nullptr){
        return nullptr;
    }
    patient->setType('E');
    patient->setAutomaticallyEscalated(automatic);
    branch->Add_EmergencyWaiting(patient);
    return patient;
}
int RegularPatientManager::automaticallyEscalate(Branch* branch,int currentTime,int autoEscalationLimit){
    if (branch == nullptr|| autoEscalationLimit < 0){
        return 0;
    }
    PriorityQueue<Patient*> remainingPatients;
    int originalPatientCount =
        branch->get_NumRegularWaiting();
    int escalatedCount = 0;
    for (int i = 0; i < originalPatientCount; i++){
        Patient* patient =
            branch->removeNextRegularPatient();
        if (patient == nullptr){
            continue;
        }
        int waitingDuration =currentTime - patient->getCheckInTime();
        if (waitingDuration >= autoEscalationLimit){
            patient->setType('E');
            patient->setAutomaticallyEscalated(true);
            branch->Add_EmergencyWaiting(patient);
            escalatedCount++;
        }
        else{
            int priority =calculatePriority(patient);remainingPatients.enqueue(patient,priority
            );
        }
    }
    Patient* patientToRestore = nullptr;
    while (remainingPatients.dequeue(patientToRestore)){
        int priority =calculatePriority(patientToRestore);
        branch->Add_RegularWaiting(patientToRestore,priority);
    }
    return escalatedCount;
}
void RegularPatientManager::updatePatientTimes(Patient* patient,int assignmentTime,int visitDuration) const{
    if (patient == nullptr){
        return;
    }
    int waitingTime =assignmentTime - patient->getCheckInTime();
    patient->setWaitingTime(waitingTime);
    patient->setVisitTime(visitDuration);
    patient->setFinishTime(assignmentTime + visitDuration);
}
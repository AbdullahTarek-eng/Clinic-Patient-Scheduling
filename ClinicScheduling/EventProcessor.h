#pragma once

#include "LinkedQueue.h"
#include "LinkedList.h"
#include "Event.h"
#include "Patient.h"
#include "Scheduler.h"
#include "RegularPatientManager.h"

class EventProcessor
{
private:
    LinkedQueue<Event*>* eventQueue;
    Scheduler* scheduler;
    RegularPatientManager* regularManager;

    // Keeps every Patient we create so Leave/Urgent events (which only
    // carry an ID) can find the matching Patient object later.
    LinkedList<Patient*> allPatients;

    Patient* findPatientById(int id) const;

    void handleCheckIn(CheckInEvent* e);
    void handleLeave(LeaveEvent* e);
    void handleUrgent(UrgentEvent* e);

public:
    EventProcessor(LinkedQueue<Event*>* q,Scheduler* s,RegularPatientManager* rm);
    ~EventProcessor();
    bool removeEmergencyPatientByID(int patientID);
    void processEvents(int currentTime);
};
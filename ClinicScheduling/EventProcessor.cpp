#include "EventProcessor.h"

EventProcessor::EventProcessor(LinkedQueue<Event*>* q,
    Scheduler* s,
    RegularPatientManager* rm)
{
    eventQueue = q;
    scheduler = s;
    regularManager = rm;
}

Patient* EventProcessor::findPatientById(int id) const
{
    Patient* current;

    for (int i = 0; i < allPatients.getSize(); i++)
    {
        allPatients.getEntry(i, current);

        if (current->getID() == id)
        {
            return current;
        }
    }

    return nullptr;
}
EventProcessor::~EventProcessor()

{
    
    Patient * patient = nullptr;
    

        
    while (allPatients.getSize() > 0)
            
    {
            
            allPatients.getEntry(0, patient);
            
            allPatients.remove(0);
            

               
            delete patient;
    }
}
void EventProcessor::handleCheckIn(CheckInEvent* e)
{
    Patient* newPatient = new Patient(
        e->getPatientId(),
        e->getPatientType(),
        e->getStamp(),
        e->getBranchesId(),
        e->getTest());

    allPatients.addLast(newPatient);

    Branch* branch = scheduler->getBranchByNumber(e->getBranchesId());

    if (branch == nullptr)
    {
        return;
    }

    if (newPatient->getType() == 'E')
    {
        branch->Add_EmergencyWaiting(newPatient);
    }
    else
    {
        regularManager->addRegularPatient(branch, newPatient);
    }
}

void EventProcessor::handleLeave(LeaveEvent* e)
{
    Patient* patient = findPatientById(e->getPatientId());

    if (patient == nullptr)
    {
        return;
    }

    Branch* branch = scheduler->getBranchByNumber(patient->getBranchNumber());

    if (branch == nullptr)
    {
        return;
    }

    if (patient->getType() == 'E')
    {
        branch->removeEmergencyPatientByID(patient->getID());
    }
    else
    {
        regularManager->removeRegularPatientByID(branch, patient->getID());
    }
}

void EventProcessor::handleUrgent(UrgentEvent* e)
{
    Patient* patient = findPatientById(e->getPatientId());

    if (patient == nullptr)
    {
        return;
    }

    Branch* branch = scheduler->getBranchByNumber(patient->getBranchNumber());

    if (branch == nullptr)
    {
        return;
    }

    // Manual escalation (automatic = false) from a Urgent (U) event.
    regularManager->escalateRegularPatient(branch, patient->getID(), false);
}

void EventProcessor::processEvents(int currentTime)
{
    Event* e = nullptr;

    while (eventQueue->peek(e))
    {
        if (e->getStamp() != currentTime)
        {
            break;
        }

        eventQueue->dequeue(e);

        switch (e->getType())
        {
        case 'C':
            handleCheckIn(static_cast<CheckInEvent*>(e));
            break;

        case 'L':
            handleLeave(static_cast<LeaveEvent*>(e));
            break;

        case 'U':
            handleUrgent(static_cast<UrgentEvent*>(e));
            break;

        default:
            break;
        }
        delete e;
        e = nullptr;
    }
     
}

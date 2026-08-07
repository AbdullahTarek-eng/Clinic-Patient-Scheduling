#include "Event.h"

Event::Event(char t, int time, int pid)
    : timestamp(time), type(t), patientId(pid)
{
}
Event::~Event()
{ 
}
int Event::getStamp() const
{
    return timestamp;
}

char Event::getType() const
{
    return type;
}

int Event::getPatientId() const
{
    return patientId;
}
CheckInEvent::CheckInEvent(char t, char pt, int id,
    int currentTime, int bid, int tests)
    : Event(t, currentTime, id),
    patientType(pt),
    branchesId(bid),
    test(tests)
{
}

int CheckInEvent::getBranchesId() const
{
    return branchesId;
}

char CheckInEvent::getPatientType() const
{
    return patientType;
}

int CheckInEvent::getTest() const
{
    return test;
}

LeaveEvent::LeaveEvent(char t, int id, int currentTime)
    : Event(t, currentTime, id)
{
}

UrgentEvent::UrgentEvent(char t, int id, int currentTime)
    : Event(t, currentTime, id)
{
}
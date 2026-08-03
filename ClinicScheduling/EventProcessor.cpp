#include "EventProcessor.h"

EventProcessor::EventProcessor(LinkedQueue<Event*>* q)
{
    eventQueue = q;
}

void EventProcessor::processEvents(int currentTime)
{
    Event* e;

    while (eventQueue->peek(e))
    {
        if (e->getStamp() == currentTime)
        {
            eventQueue->dequeue(e);
        }
        else
        {
            break;
        }
    }
}
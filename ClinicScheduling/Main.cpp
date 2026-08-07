#include <iostream>
#include "FileManager.h"
#include "SimulationEngine.h"

using namespace std;

int main(int argc, char* argv[])
{
    string fileName = "Input2.txt";
    if (argc > 1)
        fileName = argv[1];

    FileManager fm;

    if (!fm.loadFile(fileName))
    {
        cout << "Could not open file: " << fileName << endl;
        return 1;
    }

    SimulationEngine engine(
        fm.getSetupDuration(),
        fm.getWrapupDuration(),
        fm.getSeniorPerTest(),
        fm.getJuniorPerTest(),
        fm.getAutoEscalationLimit(),
        fm.getEvents(),
        0);

    LinkedList<Branch*>* branches = fm.getBranches();
    for (int i = 0; i < branches->getSize(); i++)
    {
        Branch* b = nullptr;
        branches->getEntry(i, b);
        engine.addBranch(b);
    }

    engine.run();

    cout << "Simulation finished at time " << engine.getCurrentTime() << endl;
    cout << "Completed patients: " << engine.getCompletedCount() << endl;

    for (int i = 0; i < engine.getCompletedCount(); i++)
    {
        Patient* p = engine.getCompletedPatientAt(i);
        if (p == nullptr) continue;

        cout << "Patient " << p->getID()
            << " type=" << p->getType()
            << " branch=" << p->getBranchNumber()
            << " checkIn=" << p->getCheckInTime()
            << " wait=" << p->getWaitingTime()
            << " visit=" << p->getVisitTime()
            << " finish=" << p->getFinishTime()
            << " autoEsc=" << (p->isAutomaticallyEscalated() ? "Y" : "N")
            << endl;
    }

    return 0;
}
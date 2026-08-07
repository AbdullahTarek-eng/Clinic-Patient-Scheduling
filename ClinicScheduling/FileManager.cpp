#include "FileManager.h"
#include <fstream>
using namespace std;
FileManager::FileManager()
{
    numBranches = 0;
    setupDuration = 0;
    wrapupDuration = 0;
    seniorPerTest = 0;
    juniorPerTest = 0;
    autoEscalationLimit = 0;
    nextDoctorId = 1;
}

Branch* FileManager::findBranchByNumber(int number) const
{
    Branch* current;

    for (int i = 0; i < branches.getSize(); i++)
    {
        branches.getEntry(i, current);

        if (current->get_Branchnumber() == number)
        {
            return current;
        }
    }

    return nullptr;
}
FileManager::~FileManager()
{

        Event * e = nullptr;
 
        while (!events.isEmpty()){
               events.dequeue(e);
           
              delete e;
        }

        Branch * branch = nullptr;

        while (!branches.isEmpty())
        {
            

                branches.removeFirst(branch);
            
                delete branch;
        }
    
}
bool FileManager::loadFile(const string& fileName)
{
    
   
    ifstream inFile(fileName);

    if (!inFile.is_open())
    {
        return false;
    }


    inFile >> numBranches >> setupDuration >> wrapupDuration >> seniorPerTest >> juniorPerTest;
    int* doctorsPerBranch = new int[numBranches];

    for (int i = 0; i < numBranches; i++)
    {
        inFile >> doctorsPerBranch[i];

        Branch* newBranch = new Branch(i + 1);
        branches.addLast(newBranch);
    }

    for (int i = 0; i < numBranches; i++)
    {
        for (int j = 0; j < doctorsPerBranch[i]; j++)
        {
            int branchNumber;
            char specChar;
            int shiftStart;
            int breakAfter;
            int breakDuration;

            inFile >> branchNumber >> specChar >> shiftStart >> breakAfter >> breakDuration;
            DoctorType type;
                if (specChar == 'S')
                    
                {
                    type = DoctorType::SENIOR;
                }

                else
                    
                {
                    
                    type = DoctorType::JUNIOR;
                }

            Doctor* newDoctor = new Doctor(nextDoctorId, branchNumber, type,
                shiftStart, breakAfter, breakDuration);
            nextDoctorId++;

            Branch* branch = findBranchByNumber(branchNumber);

            if (branch != nullptr)
            {
                branch->Add_Doctor(newDoctor);
            }
        }
    }

    delete[] doctorsPerBranch;

    inFile >> autoEscalationLimit;
    int numEvents;
    inFile >> numEvents;

    for (int i = 0; i < numEvents; i++)
    {
        char eventLetter;
        inFile >> eventLetter;

        if (eventLetter == 'C')
        {
            char patientType;
            int timestamp;
            int id;
            int branchNumber;
            int tests;

            inFile >> patientType >> timestamp >> id >> branchNumber >> tests;

            Event* checkIn = new CheckInEvent('C', patientType, id,
                timestamp, branchNumber, tests);
            events.enqueue(checkIn);
        }
        else if (eventLetter == 'L')
        {
            int timestamp;
            int id;

            inFile >> timestamp >> id;

            Event* leave = new LeaveEvent('L', id, timestamp);
            events.enqueue(leave);
        }
        else if (eventLetter == 'U')
        {
            int timestamp;
            int id;

            inFile >> timestamp >> id;

            Event* urgent = new UrgentEvent('U', id, timestamp);
            events.enqueue(urgent);
        }
    }

    inFile.close();
    return true;
}

int FileManager::getSetupDuration() const
{
    return setupDuration;
}

int FileManager::getWrapupDuration() const
{
    return wrapupDuration;
}

int FileManager::getSeniorPerTest() const
{
    return seniorPerTest;
}

int FileManager::getJuniorPerTest() const
{
    return juniorPerTest;
}

int FileManager::getAutoEscalationLimit() const
{
    return autoEscalationLimit;
}

int FileManager::getNumBranches() const
{
    return numBranches;
}

LinkedList<Branch*>* FileManager::getBranches()
{
    return &branches;
}

LinkedQueue<Event*>* FileManager::getEvents()
{
    return &events;
}
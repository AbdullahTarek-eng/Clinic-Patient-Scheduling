#include <iostream>
#include "FileManager.h"
#include "SimulationEngine.h"
#include "GUI.h"

using namespace std;

int main(int argc, char* argv[]){
    string fileName = "Input2.txt";
    if (argc > 1)
        fileName = argv[1];
<<<<<<< Updated upstream
=======

    // Bonus: choose mode
    int mode;

    cout << "Choose simulation mode:\n";
    cout << "1. Silent Mode\n";
    cout << "2. Interactive Mode\n";
    cout << "Choice: ";

    cin >> mode;
    cin.ignore();

    bool interactiveMode = (mode == 2);


>>>>>>> Stashed changes
    FileManager fm;
    if (!fm.loadFile(fileName)){
        cout << "Could not open file: " << fileName << endl;
        return 1;
    }
<<<<<<< Updated upstream
    SimulationEngine engine(fm.getSetupDuration(),fm.getWrapupDuration(),fm.getSeniorPerTest(),fm.getJuniorPerTest()
        ,fm.getAutoEscalationLimit(),fm.getEvents(),0);
=======

    SimulationEngine engine(
        fm.getSetupDuration(),
        fm.getWrapupDuration(),
        fm.getSeniorPerTest(),
        fm.getJuniorPerTest(),
        fm.getAutoEscalationLimit(),
        fm.getEvents(),
        0);

    engine.setInteractiveMode(interactiveMode);

>>>>>>> Stashed changes
    LinkedList<Branch*>* branches = fm.getBranches();
    for (int i = 0; i < branches->getSize(); i++){
        Branch* b = nullptr;
        branches->getEntry(i, b);
        engine.addBranch(b);
    }
    ClinicGUI gui(engine);
    gui.run();
    return 0;
}
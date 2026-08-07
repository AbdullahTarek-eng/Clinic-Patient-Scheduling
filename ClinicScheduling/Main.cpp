#include <iostream>
#include "FileManager.h"
#include "SimulationEngine.h"
#include "GUI.h"

using namespace std;

int main(int argc, char* argv[]) {
    string fileName = "Input2.txt";

    if (argc > 1)
        fileName = argv[1];

    FileManager fm;

    if (!fm.loadFile(fileName)) {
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
        0
    );

    LinkedList<Branch*>* branches = fm.getBranches();

    for (int i = 0; i < branches->getSize(); i++) {
        Branch* b = nullptr;
        branches->getEntry(i, b);
        engine.addBranch(b);
    }

    int mode;

    cout << "Choose simulation mode:\n";
    cout << "1. Silent Mode\n";
    cout << "2. Interactive Console Mode\n";
    cout << "3. GUI Mode\n";
    cout << "Choice: ";

    cin >> mode;
    cin.ignore();

    if (mode == 1) {
        engine.setInteractiveMode(false);
        engine.run();
    }
    else if (mode == 2) {
        engine.setInteractiveMode(true);
        engine.run();
    }
    else if (mode == 3) {
        ClinicGUI gui(engine);
        gui.run();
    }
    else {
        cout << "Invalid choice." << endl;
        return 1;
    }

    return 0;
}
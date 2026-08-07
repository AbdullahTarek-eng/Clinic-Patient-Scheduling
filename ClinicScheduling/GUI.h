#pragma once
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "SimulationEngine.h"
class Branch;
class Doctor;
class Patient;
class ClinicGUI{
private:
    SimulationEngine& engine;
    sf::RenderWindow window;
    sf::Font font;
    sf::Clock stepClock;
    bool playing;
    float stepDelay;
    void handleEvents();
    void updateSimulation();
    void draw();
    void drawHeader();
    void drawBranches();
    void drawBranch(Branch* branch,float x,float y,float width,float height);
    void drawDoctor(Doctor* doctor,float x,float y,float width,float height);
    void drawWaitingPatients(Branch* branch,float x,float y);
    void drawControls();
    void drawLegend();
    void drawText(const std::string& text,float x,float y,unsigned int size);
    bool isMouseInside(float mouseX,float mouseY,float x,float y,float width,float height) const;
public:
    ClinicGUI(SimulationEngine& simulationEngine);
    void run();
};
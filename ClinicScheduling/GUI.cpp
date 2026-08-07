#include "GUI.h"
#include "Branch.h"
#include "Doctor.h"
#include "Patient.h"
#include <iostream>
#include <string>
#include <optional>

using namespace sf;
using namespace std;

ClinicGUI::ClinicGUI(SimulationEngine& simulationEngine)
    :engine(simulationEngine), window(VideoMode({ 1200,700 }), "Clinic Patient Scheduling"), playing(false), stepDelay(1.0f) {
    window.setFramerateLimit(60);

    if (!font.openFromFile("C:/Windows/Fonts/segoeui.ttf")) {
        cout << "Could not load font!" << endl;
    }
}

void ClinicGUI::run() {
    while (window.isOpen()) {
        handleEvents();
        updateSimulation();

        window.clear(Color(25, 28, 35));
        draw();
        window.display();
    }
}

void ClinicGUI::handleEvents() {
    while (const optional event = window.pollEvent()) {

        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        else if (const auto* mouseClick = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseClick->button != Mouse::Button::Left)
                continue;

            float mouseX = static_cast<float>(mouseClick->position.x);
            float mouseY = static_cast<float>(mouseClick->position.y);

            if (isMouseInside(mouseX, mouseY, 250.f, 615.f, 130.f, 50.f)) {
                if (!engine.isFinished()) {
                    playing = true;
                    stepClock.restart();
                }
            }

            else if (isMouseInside(mouseX, mouseY, 400.f, 615.f, 130.f, 50.f)) {
                playing = false;
            }

            else if (isMouseInside(mouseX, mouseY, 550.f, 615.f, 130.f, 50.f)) {
                playing = false;

                if (!engine.isFinished()) {
                    engine.runOneTimeStep();
                }
            }

            else if (isMouseInside(mouseX, mouseY, 850.f, 615.f, 50.f, 50.f)) {
                if (stepDelay < 2.0f) {
                    stepDelay *= 2.0f;

                    if (stepDelay > 2.0f)
                        stepDelay = 2.0f;
                }
            }

            else if (isMouseInside(mouseX, mouseY, 1040.f, 615.f, 50.f, 50.f)) {
                if (stepDelay > 0.25f) {
                    stepDelay /= 2.0f;

                    if (stepDelay < 0.25f)
                        stepDelay = 0.25f;
                }
            }
        }
    }
}

void ClinicGUI::updateSimulation() {
    if (!playing)
        return;

    if (engine.isFinished()) {
        playing = false;
        return;
    }

    if (stepClock.getElapsedTime().asSeconds() >= stepDelay) {
        engine.runOneTimeStep();
        stepClock.restart();

        if (engine.isFinished()) {
            playing = false;
        }
    }
}

void ClinicGUI::draw() {
    drawHeader();
    drawBranches();
    drawControls();
}

void ClinicGUI::drawHeader() {
    RectangleShape header({ 1200.f,110.f });
    header.setPosition({ 0.f,0.f });
    header.setFillColor(Color(40, 48, 65));
    window.draw(header);

    drawText("CLINIC PATIENT SCHEDULING", 30.f, 18.f, 28);

    int emergencyWaiting = 0;
    int regularWaiting = 0;

    for (int i = 0; i < engine.getNumberOfBranches(); i++) {
        Branch* branch = engine.getBranchAt(i);

        if (branch == nullptr)
            continue;

        emergencyWaiting += branch->get_NumEmergencyWaiting();
        regularWaiting += branch->get_NumRegularWaiting();
    }

    drawText("Time: " + to_string(engine.getCurrentTime()), 30.f, 70.f, 18);
    drawText("Emergency Waiting: " + to_string(emergencyWaiting), 180.f, 70.f, 18);
    drawText("Regular Waiting: " + to_string(regularWaiting), 440.f, 70.f, 18);
    drawText("Done: " + to_string(engine.getCompletedCount()), 690.f, 70.f, 18);
    drawText("Branches: " + to_string(engine.getNumberOfBranches()), 850.f, 70.f, 18);

    if (engine.isFinished()) {
        drawText("SIMULATION COMPLETE", 990.f, 70.f, 14);
    }
}

void ClinicGUI::drawBranches() {
    int numberOfBranches = engine.getNumberOfBranches();

    if (numberOfBranches == 0)
        return;

    float margin = 20.f;
    float gap = 15.f;
    float startY = 130.f;
    float panelHeight = 440.f;

    float totalGap = gap * (numberOfBranches - 1);
    float panelWidth = (1200.f - (2 * margin) - totalGap) / numberOfBranches;

    for (int i = 0; i < numberOfBranches; i++) {
        Branch* branch = engine.getBranchAt(i);

        if (branch == nullptr)
            continue;

        float x = margin + i * (panelWidth + gap);

        drawBranch(branch, x, startY, panelWidth, panelHeight);
    }
}

void ClinicGUI::drawBranch(Branch* branch, float x, float y, float width, float height) {
    RectangleShape panel({ width,height });
    panel.setPosition({ x,y });
    panel.setFillColor(Color(34, 39, 49));
    panel.setOutlineColor(Color(80, 90, 110));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    drawText("BRANCH " + to_string(branch->get_Branchnumber()), x + 15.f, y + 12.f, 22);
    drawText("Doctors: " + to_string(branch->get_NumDoctors()), x + 15.f, y + 48.f, 16);

    float doctorY = y + 85.f;

    for (int i = 0; i < branch->get_NumDoctors(); i++) {
        Doctor* doctor = branch->getDoctorAt(i);

        if (doctor == nullptr)
            continue;

        drawDoctor(doctor, x + 15.f, doctorY, width - 30.f, 70.f);

        doctorY += 80.f;
    }
}

void ClinicGUI::drawDoctor(Doctor* doctor, float x, float y, float width, float height) {
    RectangleShape card({ width,height });
    card.setPosition({ x,y });

    string status;
    Color cardColor;

    if (engine.getCurrentTime() < doctor->getShiftStartTime()) {
        status = "NOT STARTED";
        cardColor = Color(90, 90, 100);
    }

    else if (doctor->isOnBreak()) {
        status = "ON BREAK";
        cardColor = Color(190, 120, 40);
    }

    else if (doctor->isBusy()) {
        status = "BUSY";
        cardColor = Color(170, 60, 60);
    }

    else {
        status = "FREE";
        cardColor = Color(50, 130, 80);
    }

    card.setFillColor(cardColor);
    window.draw(card);

    string doctorType;

    if (doctor->getSpecialization() == SENIOR) {
        doctorType = "SENIOR";
    }
    else {
        doctorType = "JUNIOR";
    }

    drawText("Dr. " + to_string(doctor->getDoctorID()) + " - " + doctorType, x + 10.f, y + 6.f, 16);
    drawText(status, x + 10.f, y + 37.f, 15);

    if (doctor->isBusy()) {
        Patient* patient = doctor->getCurrentPatient();

        if (patient != nullptr) {
            drawText("Patient #" + to_string(patient->getID()), x + width - 120.f, y + 37.f, 14);
        }
    }
}

void ClinicGUI::drawControls() {
    RectangleShape controlBackground({ 1200.f,110.f });
    controlBackground.setPosition({ 0.f,590.f });
    controlBackground.setFillColor(Color(31, 36, 46));
    window.draw(controlBackground);

    RectangleShape playButton({ 130.f,50.f });
    playButton.setPosition({ 250.f,615.f });

    if (playing) {
        playButton.setFillColor(Color(40, 150, 85));
    }
    else {
        playButton.setFillColor(Color(55, 110, 80));
    }

    window.draw(playButton);
    drawText("PLAY", 292.f, 628.f, 18);

    RectangleShape pauseButton({ 130.f,50.f });
    pauseButton.setPosition({ 400.f,615.f });

    if (!playing) {
        pauseButton.setFillColor(Color(170, 110, 45));
    }
    else {
        pauseButton.setFillColor(Color(120, 85, 45));
    }

    window.draw(pauseButton);
    drawText("PAUSE", 435.f, 628.f, 18);

    RectangleShape stepButton({ 130.f,50.f });
    stepButton.setPosition({ 550.f,615.f });
    stepButton.setFillColor(Color(55, 95, 150));
    window.draw(stepButton);
    drawText("STEP", 593.f, 628.f, 18);

    RectangleShape slowerButton({ 50.f,50.f });
    slowerButton.setPosition({ 850.f,615.f });
    slowerButton.setFillColor(Color(80, 90, 110));
    window.draw(slowerButton);
    drawText("-", 869.f, 620.f, 28);

    string speedText;

    if (stepDelay >= 2.0f) {
        speedText = "0.5x";
    }
    else if (stepDelay >= 1.0f) {
        speedText = "1x";
    }
    else if (stepDelay >= 0.5f) {
        speedText = "2x";
    }
    else {
        speedText = "4x";
    }

    drawText("Speed: " + speedText, 915.f, 628.f, 17);

    RectangleShape fasterButton({ 50.f,50.f });
    fasterButton.setPosition({ 1040.f,615.f });
    fasterButton.setFillColor(Color(80, 90, 110));
    window.draw(fasterButton);
    drawText("+", 1055.f, 620.f, 28);
}

bool ClinicGUI::isMouseInside(float mouseX, float mouseY, float x, float y, float width, float height)const {
    return mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height;
}

void ClinicGUI::drawText(const string& text, float x, float y, unsigned int size) {
    Text drawableText(font, text, size);
    drawableText.setPosition({ x,y });
    drawableText.setFillColor(Color::White);
    window.draw(drawableText);
}
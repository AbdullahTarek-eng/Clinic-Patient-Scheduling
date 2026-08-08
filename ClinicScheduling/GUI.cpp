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
            if (mouseClick->button != Mouse::Button::Left) {
                continue;
            }

            float mouseX = static_cast<float>(mouseClick->position.x);
            float mouseY = static_cast<float>(mouseClick->position.y);

            if (isMouseInside(mouseX, mouseY, 360.f, 615.f, 110.f, 50.f)) {
                if (!engine.isFinished()) {
                    playing = true;
                    stepClock.restart();
                }
            }
            else if (isMouseInside(mouseX, mouseY, 480.f, 615.f, 110.f, 50.f)) {
                playing = false;
            }
            else if (isMouseInside(mouseX, mouseY, 600.f, 615.f, 110.f, 50.f)) {
                playing = false;

                if (!engine.isFinished()) {
                    engine.runOneTimeStep();
                }
            }
            else if (isMouseInside(mouseX, mouseY, 820.f, 615.f, 50.f, 50.f)) {
                if (stepDelay < 2.0f) {
                    stepDelay *= 2.0f;

                    if (stepDelay > 2.0f) {
                        stepDelay = 2.0f;
                    }
                }
            }
            else if (isMouseInside(mouseX, mouseY, 1040.f, 615.f, 50.f, 50.f)) {
                if (stepDelay > 0.25f) {
                    stepDelay /= 2.0f;

                    if (stepDelay < 0.25f) {
                        stepDelay = 0.25f;
                    }
                }
            }
        }
    }
}

void ClinicGUI::updateSimulation() {
    if (!playing) {
        return;
    }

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
    drawLegend();
}

void ClinicGUI::drawHeader() {
    RectangleShape header({ 1200.f,110.f });
    header.setPosition({ 0.f,0.f });
    header.setFillColor(Color(40, 48, 65));
    window.draw(header);

    drawText("CLINIC PATIENT SCHEDULING", 30.f, 14.f, 27);

    int emergencyWaiting = 0;
    int regularWaiting = 0;

    for (int i = 0; i < engine.getNumberOfBranches(); i++) {
        Branch* branch = engine.getBranchAt(i);

        if (branch == nullptr) {
            continue;
        }

        emergencyWaiting += branch->get_NumEmergencyWaiting();
        regularWaiting += branch->get_NumRegularWaiting();
    }

    int displayTime = engine.getCurrentTime();

    if (!engine.isFinished() && displayTime > 0) {
        displayTime--;
    }

    drawText("Time: " + to_string(displayTime), 30.f, 58.f, 17);
    drawText("Emergency: " + to_string(emergencyWaiting), 150.f, 58.f, 17);
    drawText("Regular: " + to_string(regularWaiting), 320.f, 58.f, 17);
    drawText("In Visit: " + to_string(engine.getActiveVisitCount()), 465.f, 58.f, 17);
    drawText("Done: " + to_string(engine.getCompletedCount()), 600.f, 58.f, 17);
    drawText("Branches: " + to_string(engine.getNumberOfBranches()), 720.f, 58.f, 17);

    string inVisit = "In Visit IDs: ";

    if (engine.getActiveVisitCount() == 0) {
        inVisit += "None";
    }
    else {
        for (int i = 0; i < engine.getActiveVisitCount(); i++) {
            Patient* patient = engine.getActiveVisitPatientAt(i);

            if (patient == nullptr) {
                continue;
            }

            inVisit += "#" + to_string(patient->getID());

            if (i != engine.getActiveVisitCount() - 1) {
                inVisit += " ";
            }
        }
    }

    drawText(inVisit, 30.f, 84.f, 14);

    if (engine.isFinished()) {
        drawText("SIMULATION COMPLETE", 970.f, 58.f, 15);
    }
}

void ClinicGUI::drawBranches() {
    int numberOfBranches = engine.getNumberOfBranches();

    if (numberOfBranches == 0) {
        return;
    }

    float margin = 20.f;
    float gap = 15.f;
    float startY = 125.f;
    float panelHeight = 445.f;

    float totalGap = gap * (numberOfBranches - 1);
    float panelWidth = (1200.f - (2 * margin) - totalGap) / numberOfBranches;

    for (int i = 0; i < numberOfBranches; i++) {
        Branch* branch = engine.getBranchAt(i);

        if (branch == nullptr) {
            continue;
        }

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

    drawText("BRANCH " + to_string(branch->get_Branchnumber()), x + 15.f, y + 10.f, 21);
    drawText("Doctors: " + to_string(branch->get_NumDoctors()), x + 15.f, y + 42.f, 15);

    float doctorY = y + 70.f;
    float waitingY = y + height - 72.f;

    int numberOfDoctors = branch->get_NumDoctors();

    float availableHeight = waitingY - doctorY - 10.f;
    float doctorHeight = 60.f;
    float doctorGap = 7.f;

    if (numberOfDoctors > 0) {
        float requiredHeight =
            numberOfDoctors * doctorHeight +
            (numberOfDoctors - 1) * doctorGap;

        if (requiredHeight > availableHeight) {
            doctorHeight = (availableHeight - (numberOfDoctors - 1) * doctorGap) / numberOfDoctors;

            if (doctorHeight < 42.f) {
                doctorHeight = 42.f;
            }
        }
    }

    for (int i = 0; i < numberOfDoctors; i++) {
        Doctor* doctor = branch->getDoctorAt(i);

        if (doctor == nullptr) {
            continue;
        }

        drawDoctor(
            doctor,
            x + 15.f,
            doctorY,
            width - 30.f,
            doctorHeight
        );

        doctorY += doctorHeight + doctorGap;
    }

    drawWaitingPatients(branch, x + 15.f, waitingY);
}

void ClinicGUI::drawDoctor(Doctor* doctor, float x, float y, float width, float height) {
    RectangleShape card({ width,height });
    card.setPosition({ x,y });

    string status;
    Color cardColor;

    int displayTime = engine.getCurrentTime();

    if (!engine.isFinished() && displayTime > 0) {
        displayTime--;
    }

    if (displayTime < doctor->getShiftStartTime()) {
        status = "NOT STARTED until t=" + to_string(doctor->getShiftStartTime());
        cardColor = Color(90, 90, 100);
    }
    else if (doctor->isOnBreak()) {
        int finishTime = engine.getBreakFinishTime(doctor);

        if (finishTime >= 0) {
            status = "ON BREAK until t=" + to_string(finishTime);
        }
        else {
            status = "ON BREAK";
        }

        cardColor = Color(190, 120, 40);
    }
    else if (doctor->isBusy()) {
        int finishTime = engine.getVisitFinishTime(doctor);

        if (finishTime >= 0) {
            status = "BUSY until t=" + to_string(finishTime);
        }
        else {
            status = "BUSY";
        }

        cardColor = Color(170, 60, 60);
    }
    else if (doctor->isReserved()) {
        Patient* patient = doctor->getReservedPatient();

        if (patient != nullptr) {
            status = "RESERVED for Patient #" + to_string(patient->getID());
            status += " until t=" + to_string(doctor->getReservationArrivalTime());
        }
        else {
            status = "RESERVED";
        }

        cardColor = Color(120, 80, 170);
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

    drawText(
        "Dr. " + to_string(doctor->getDoctorID()) + " - " + doctorType,
        x + 8.f,
        y + 4.f,
        14
    );

    drawText(
        status,
        x + 8.f,
        y + 27.f,
        13
    );

    if (doctor->isBusy()) {
        Patient* patient = doctor->getCurrentPatient();

        if (patient != nullptr) {
            drawText(
                "Patient #" + to_string(patient->getID()),
                x + width - 105.f,
                y + 4.f,
                12
            );
        }
    }
}

void ClinicGUI::drawWaitingPatients(Branch* branch, float x, float y) {
    string emergencyText = "E: ";

    if (branch->get_NumEmergencyWaiting() == 0) {
        emergencyText += "Empty";
    }
    else {
        for (int i = 0; i < branch->get_NumEmergencyWaiting(); i++) {
            Patient* patient = branch->getEmergencyPatientAt(i);

            if (patient == nullptr) {
                continue;
            }

            emergencyText += "#" + to_string(patient->getID());
            emergencyText += "(" + to_string(patient->getNumberOfTests()) + " tests)";

            if (i != branch->get_NumEmergencyWaiting() - 1) {
                emergencyText += " ";
            }
        }
    }

    string regularText = "R: ";

    if (branch->get_NumRegularWaiting() == 0) {
        regularText += "Empty";
    }
    else {
        for (int i = 0; i < branch->get_NumRegularWaiting(); i++) {
            Patient* patient = branch->getRegularPatientAt(i);

            if (patient == nullptr) {
                continue;
            }

            regularText += "#" + to_string(patient->getID());
            regularText += "(" + to_string(patient->getNumberOfTests()) + " tests)";

            if (i != branch->get_NumRegularWaiting() - 1) {
                regularText += " ";
            }
        }
    }

    Text emergencyDrawable(font, emergencyText, 13);
    emergencyDrawable.setPosition({ x,y });
    emergencyDrawable.setFillColor(Color(255, 120, 120));
    window.draw(emergencyDrawable);

    Text regularDrawable(font, regularText, 13);
    regularDrawable.setPosition({ x,y + 25.f });
    regularDrawable.setFillColor(Color(120, 180, 255));
    window.draw(regularDrawable);
}

void ClinicGUI::drawControls() {
    RectangleShape controlBackground({ 1200.f,110.f });
    controlBackground.setPosition({ 0.f,590.f });
    controlBackground.setFillColor(Color(31, 36, 46));
    window.draw(controlBackground);

    RectangleShape playButton({ 110.f,50.f });
    playButton.setPosition({ 360.f,615.f });

    if (playing) {
        playButton.setFillColor(Color(40, 150, 85));
    }
    else {
        playButton.setFillColor(Color(55, 110, 80));
    }

    window.draw(playButton);
    drawText("PLAY", 395.f, 628.f, 17);

    RectangleShape pauseButton({ 110.f,50.f });
    pauseButton.setPosition({ 480.f,615.f });

    if (!playing) {
        pauseButton.setFillColor(Color(170, 110, 45));
    }
    else {
        pauseButton.setFillColor(Color(120, 85, 45));
    }

    window.draw(pauseButton);
    drawText("PAUSE", 507.f, 628.f, 17);

    RectangleShape stepButton({ 110.f,50.f });
    stepButton.setPosition({ 600.f,615.f });
    stepButton.setFillColor(Color(55, 95, 150));
    window.draw(stepButton);

    drawText("STEP", 635.f, 628.f, 17);

    RectangleShape slowerButton({ 50.f,50.f });
    slowerButton.setPosition({ 820.f,615.f });
    slowerButton.setFillColor(Color(80, 90, 110));
    window.draw(slowerButton);

    drawText("-", 839.f, 620.f, 28);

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

    drawText("Speed: " + speedText, 885.f, 628.f, 16);

    RectangleShape fasterButton({ 50.f,50.f });
    fasterButton.setPosition({ 1040.f,615.f });
    fasterButton.setFillColor(Color(80, 90, 110));
    window.draw(fasterButton);

    drawText("+", 1055.f, 620.f, 28);
}

void ClinicGUI::drawLegend() {
    drawText("STATUS", 20.f, 603.f, 13);

    RectangleShape freeBox({ 14.f,14.f });
    freeBox.setPosition({ 20.f,628.f });
    freeBox.setFillColor(Color(50, 130, 80));
    window.draw(freeBox);

    drawText("Free", 42.f, 624.f, 12);

    RectangleShape busyBox({ 14.f,14.f });
    busyBox.setPosition({ 105.f,628.f });
    busyBox.setFillColor(Color(170, 60, 60));
    window.draw(busyBox);

    drawText("Busy", 127.f, 624.f, 12);

    RectangleShape breakBox({ 14.f,14.f });
    breakBox.setPosition({ 20.f,654.f });
    breakBox.setFillColor(Color(190, 120, 40));
    window.draw(breakBox);

    drawText("Break", 42.f, 650.f, 12);

    RectangleShape notStartedBox({ 14.f,14.f });
    notStartedBox.setPosition({ 105.f,654.f });
    notStartedBox.setFillColor(Color(90, 90, 100));
    window.draw(notStartedBox);

    drawText("Not Started", 127.f, 650.f, 12);

    RectangleShape emergencyBox({ 14.f,14.f });
    emergencyBox.setPosition({ 215.f,628.f });
    emergencyBox.setFillColor(Color(255, 120, 120));
    window.draw(emergencyBox);

    drawText("Emergency", 237.f, 624.f, 12);

    RectangleShape regularBox({ 14.f,14.f });
    regularBox.setPosition({ 215.f,654.f });
    regularBox.setFillColor(Color(120, 180, 255));
    window.draw(regularBox);

    drawText("Regular", 237.f, 650.f, 12);
}

bool ClinicGUI::isMouseInside(float mouseX, float mouseY, float x, float y, float width, float height)const {
    return mouseX >= x &&
        mouseX <= x + width &&
        mouseY >= y &&
        mouseY <= y + height;
}

void ClinicGUI::drawText(const string& text, float x, float y, unsigned int size) {
    Text drawableText(font, text, size);
    drawableText.setPosition({ x,y });
    drawableText.setFillColor(Color::White);
    window.draw(drawableText);
}
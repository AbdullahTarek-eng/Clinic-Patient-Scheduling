#include "GUI.h"
#include "Branch.h"
#include "Doctor.h"
#include "Patient.h"

#include <iostream>
#include <string>
#include <optional>


// ======================================================
// CONSTRUCTOR
// ======================================================

ClinicGUI::ClinicGUI(SimulationEngine& simulationEngine)
    : engine(simulationEngine),
    window(sf::VideoMode({ 1200, 700 }), "Clinic Patient Scheduling"),
    playing(false),
    stepDelay(1.0f)
{
    window.setFramerateLimit(60);

    if (!font.openFromFile("C:/Windows/Fonts/segoeui.ttf"))
    {
        std::cout << "Could not load font!" << std::endl;
    }
}


// ======================================================
// MAIN GUI LOOP
// ======================================================

void ClinicGUI::run()
{
    while (window.isOpen())
    {
        handleEvents();

        updateSimulation();

        window.clear(
            sf::Color(25, 28, 35)
        );

        draw();

        window.display();
    }
}


// ======================================================
// HANDLE MOUSE / WINDOW EVENTS
// ======================================================

void ClinicGUI::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        // Close button
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        // Mouse click
        else if (const auto* mouseClick =
            event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouseClick->button != sf::Mouse::Button::Left)
                continue;


            float mouseX =
                static_cast<float>(mouseClick->position.x);

            float mouseY =
                static_cast<float>(mouseClick->position.y);


            // ==========================================
            // PLAY BUTTON
            // ==========================================

            if (isMouseInside(
                mouseX,
                mouseY,
                250.f,
                615.f,
                130.f,
                50.f))
            {
                if (!engine.isFinished())
                {
                    playing = true;

                    // Restart timer so Play doesn't
                    // instantly jump a timestep
                    stepClock.restart();
                }
            }


            // ==========================================
            // PAUSE BUTTON
            // ==========================================

            else if (isMouseInside(
                mouseX,
                mouseY,
                400.f,
                615.f,
                130.f,
                50.f))
            {
                playing = false;
            }


            // ==========================================
            // STEP BUTTON
            // ==========================================

            else if (isMouseInside(
                mouseX,
                mouseY,
                550.f,
                615.f,
                130.f,
                50.f))
            {
                // Step should work while paused
                playing = false;

                if (!engine.isFinished())
                {
                    engine.runOneTimeStep();
                }
            }


            // ==========================================
            // SLOWER BUTTON
            // ==========================================

            else if (isMouseInside(
                mouseX,
                mouseY,
                850.f,
                615.f,
                50.f,
                50.f))
            {
                // Maximum delay = 2 seconds
                if (stepDelay < 2.0f)
                {
                    stepDelay *= 2.0f;

                    if (stepDelay > 2.0f)
                        stepDelay = 2.0f;
                }
            }


            // ==========================================
            // FASTER BUTTON
            // ==========================================

            else if (isMouseInside(
                mouseX,
                mouseY,
                1040.f,
                615.f,
                50.f,
                50.f))
            {
                // Minimum delay = 0.25 seconds
                if (stepDelay > 0.25f)
                {
                    stepDelay /= 2.0f;

                    if (stepDelay < 0.25f)
                        stepDelay = 0.25f;
                }
            }
        }
    }
}


// ======================================================
// AUTOMATIC SIMULATION WHEN PLAYING
// ======================================================

void ClinicGUI::updateSimulation()
{
    if (!playing)
        return;


    if (engine.isFinished())
    {
        playing = false;
        return;
    }


    if (stepClock.getElapsedTime().asSeconds()
        >= stepDelay)
    {
        engine.runOneTimeStep();

        stepClock.restart();


        if (engine.isFinished())
        {
            playing = false;
        }
    }
}


// ======================================================
// DRAW EVERYTHING
// ======================================================

void ClinicGUI::draw()
{
    drawHeader();

    drawBranches();

    drawControls();
}


// ======================================================
// HEADER
// ======================================================

void ClinicGUI::drawHeader()
{
    sf::RectangleShape header(
        { 1200.f, 110.f }
    );

    header.setPosition(
        { 0.f, 0.f }
    );

    header.setFillColor(
        sf::Color(40, 48, 65)
    );

    window.draw(header);


    // Title
    drawText(
        "CLINIC PATIENT SCHEDULING",
        30.f,
        18.f,
        28
    );


    // ==========================================
    // COUNT WAITING PATIENTS
    // ==========================================

    int emergencyWaiting = 0;

    int regularWaiting = 0;


    for (int i = 0;
        i < engine.getNumberOfBranches();
        i++)
    {
        Branch* branch =
            engine.getBranchAt(i);


        if (branch == nullptr)
            continue;


        emergencyWaiting +=
            branch->get_NumEmergencyWaiting();


        regularWaiting +=
            branch->get_NumRegularWaiting();
    }


    // ==========================================
    // HEADER STATISTICS
    // ==========================================

    drawText(
        "Time: " +
        std::to_string(
            engine.getCurrentTime()
        ),
        30.f,
        70.f,
        18
    );


    drawText(
        "Emergency Waiting: " +
        std::to_string(
            emergencyWaiting
        ),
        180.f,
        70.f,
        18
    );


    drawText(
        "Regular Waiting: " +
        std::to_string(
            regularWaiting
        ),
        440.f,
        70.f,
        18
    );


    drawText(
        "Done: " +
        std::to_string(
            engine.getCompletedCount()
        ),
        690.f,
        70.f,
        18
    );


    drawText(
        "Branches: " +
        std::to_string(
            engine.getNumberOfBranches()
        ),
        850.f,
        70.f,
        18
    );


    // Finished indicator
    if (engine.isFinished())
    {
        drawText(
            "SIMULATION COMPLETE",
            990.f,
            70.f,
            14
        );
    }
}


// ======================================================
// DRAW ALL BRANCHES
// ======================================================

void ClinicGUI::drawBranches()
{
    int numberOfBranches =
        engine.getNumberOfBranches();


    if (numberOfBranches == 0)
        return;


    float margin = 20.f;

    float gap = 15.f;

    float startY = 130.f;

    float panelHeight = 440.f;


    float totalGap =
        gap * (numberOfBranches - 1);


    float panelWidth =
        (
            1200.f
            - (2 * margin)
            - totalGap
            )
        / numberOfBranches;


    for (int i = 0;
        i < numberOfBranches;
        i++)
    {
        Branch* branch =
            engine.getBranchAt(i);


        if (branch == nullptr)
            continue;


        float x =
            margin
            + i * (panelWidth + gap);


        drawBranch(
            branch,
            x,
            startY,
            panelWidth,
            panelHeight
        );
    }
}


// ======================================================
// DRAW ONE BRANCH
// ======================================================

void ClinicGUI::drawBranch(
    Branch* branch,
    float x,
    float y,
    float width,
    float height)
{
    // ==========================================
    // BRANCH BACKGROUND
    // ==========================================

    sf::RectangleShape panel(
        { width, height }
    );


    panel.setPosition(
        { x, y }
    );


    panel.setFillColor(
        sf::Color(34, 39, 49)
    );


    panel.setOutlineColor(
        sf::Color(80, 90, 110)
    );


    panel.setOutlineThickness(
        2.f
    );


    window.draw(panel);


    // ==========================================
    // BRANCH TITLE
    // ==========================================

    drawText(
        "BRANCH " +
        std::to_string(
            branch->get_Branchnumber()
        ),
        x + 15.f,
        y + 12.f,
        22
    );


    drawText(
        "Doctors: " +
        std::to_string(
            branch->get_NumDoctors()
        ),
        x + 15.f,
        y + 48.f,
        16
    );


    // ==========================================
    // DOCTORS
    // ==========================================

    float doctorY =
        y + 85.f;


    for (int i = 0;
        i < branch->get_NumDoctors();
        i++)
    {
        Doctor* doctor =
            branch->getDoctorAt(i);


        if (doctor == nullptr)
            continue;


        drawDoctor(
            doctor,
            x + 15.f,
            doctorY,
            width - 30.f,
            70.f
        );


        doctorY += 80.f;
    }
}


// ======================================================
// DRAW ONE DOCTOR
// ======================================================

void ClinicGUI::drawDoctor(
    Doctor* doctor,
    float x,
    float y,
    float width,
    float height)
{
    sf::RectangleShape card(
        { width, height }
    );


    card.setPosition(
        { x, y }
    );


    std::string status;

    sf::Color cardColor;


    // ==========================================
    // STATUS
    // ==========================================

    if (engine.getCurrentTime()
        < doctor->getShiftStartTime())
    {
        status =
            "NOT STARTED";


        cardColor =
            sf::Color(90, 90, 100);
    }

    else if (doctor->isOnBreak())
    {
        status =
            "ON BREAK";


        cardColor =
            sf::Color(190, 120, 40);
    }

    else if (doctor->isBusy())
    {
        status =
            "BUSY";


        cardColor =
            sf::Color(170, 60, 60);
    }

    else
    {
        status =
            "FREE";


        cardColor =
            sf::Color(50, 130, 80);
    }


    card.setFillColor(
        cardColor
    );


    window.draw(card);


    // ==========================================
    // DOCTOR TYPE
    // ==========================================

    std::string doctorType;


    if (doctor->getSpecialization()
        == SENIOR)
    {
        doctorType =
            "SENIOR";
    }

    else
    {
        doctorType =
            "JUNIOR";
    }


    // ==========================================
    // DOCTOR INFORMATION
    // ==========================================

    drawText(
        "Dr. " +
        std::to_string(
            doctor->getDoctorID()
        )
        +
        " - "
        +
        doctorType,

        x + 10.f,
        y + 6.f,
        16
    );


    drawText(
        status,
        x + 10.f,
        y + 37.f,
        15
    );


    // ==========================================
    // CURRENT PATIENT
    // ==========================================

    if (doctor->isBusy())
    {
        Patient* patient =
            doctor->getCurrentPatient();


        if (patient != nullptr)
        {
            drawText(
                "Patient #" +
                std::to_string(
                    patient->getID()
                ),

                x + width - 120.f,
                y + 37.f,
                14
            );
        }
    }
}


// ======================================================
// CONTROL BUTTONS
// ======================================================

void ClinicGUI::drawControls()
{
    // Bottom background
    sf::RectangleShape controlBackground(
        { 1200.f, 110.f }
    );


    controlBackground.setPosition(
        { 0.f, 590.f }
    );


    controlBackground.setFillColor(
        sf::Color(31, 36, 46)
    );


    window.draw(
        controlBackground
    );


    // ==========================================
    // PLAY
    // ==========================================

    sf::RectangleShape playButton(
        { 130.f, 50.f }
    );


    playButton.setPosition(
        { 250.f, 615.f }
    );


    if (playing)
    {
        playButton.setFillColor(
            sf::Color(40, 150, 85)
        );
    }

    else
    {
        playButton.setFillColor(
            sf::Color(55, 110, 80)
        );
    }


    window.draw(playButton);


    drawText(
        "PLAY",
        292.f,
        628.f,
        18
    );


    // ==========================================
    // PAUSE
    // ==========================================

    sf::RectangleShape pauseButton(
        { 130.f, 50.f }
    );


    pauseButton.setPosition(
        { 400.f, 615.f }
    );


    if (!playing)
    {
        pauseButton.setFillColor(
            sf::Color(170, 110, 45)
        );
    }

    else
    {
        pauseButton.setFillColor(
            sf::Color(120, 85, 45)
        );
    }


    window.draw(pauseButton);


    drawText(
        "PAUSE",
        435.f,
        628.f,
        18
    );


    // ==========================================
    // STEP
    // ==========================================

    sf::RectangleShape stepButton(
        { 130.f, 50.f }
    );


    stepButton.setPosition(
        { 550.f, 615.f }
    );


    stepButton.setFillColor(
        sf::Color(55, 95, 150)
    );


    window.draw(stepButton);


    drawText(
        "STEP",
        593.f,
        628.f,
        18
    );


    // ==========================================
    // SPEED -
    // ==========================================

    sf::RectangleShape slowerButton(
        { 50.f, 50.f }
    );


    slowerButton.setPosition(
        { 850.f, 615.f }
    );


    slowerButton.setFillColor(
        sf::Color(80, 90, 110)
    );


    window.draw(slowerButton);


    drawText(
        "-",
        869.f,
        620.f,
        28
    );


    // ==========================================
    // SPEED LABEL
    // ==========================================

    std::string speedText;


    if (stepDelay >= 2.0f)
    {
        speedText = "0.5x";
    }

    else if (stepDelay >= 1.0f)
    {
        speedText = "1x";
    }

    else if (stepDelay >= 0.5f)
    {
        speedText = "2x";
    }

    else
    {
        speedText = "4x";
    }


    drawText(
        "Speed: " + speedText,
        915.f,
        628.f,
        17
    );


    // ==========================================
    // SPEED +
    // ==========================================

    sf::RectangleShape fasterButton(
        { 50.f, 50.f }
    );


    fasterButton.setPosition(
        { 1040.f, 615.f }
    );


    fasterButton.setFillColor(
        sf::Color(80, 90, 110)
    );


    window.draw(fasterButton);


    drawText(
        "+",
        1055.f,
        620.f,
        28
    );
}


// ======================================================
// CHECK IF MOUSE CLICKED INSIDE RECTANGLE
// ======================================================

bool ClinicGUI::isMouseInside(
    float mouseX,
    float mouseY,
    float x,
    float y,
    float width,
    float height) const
{
    return
        mouseX >= x &&
        mouseX <= x + width &&
        mouseY >= y &&
        mouseY <= y + height;
}


// ======================================================
// DRAW TEXT
// ======================================================

void ClinicGUI::drawText(
    const std::string& text,
    float x,
    float y,
    unsigned int size)
{
    sf::Text drawableText(
        font,
        text,
        size
    );


    drawableText.setPosition(
        { x, y }
    );


    drawableText.setFillColor(
        sf::Color::White
    );


    window.draw(
        drawableText
    );
}
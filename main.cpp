#include <fstream>
#include <iostream>
#include <optional>
#include <string>

#include "Cockpit.h"
#include "Flow.h"
#include "Role.h"
#include "TrainingSession.h"

int main()
{
    std::cout << "FlowDeck A320 - Pilot Flow & Checklist Trainer\n"
              << "Educational demo with fictional procedures.\n\n";

    std::ifstream controlsFile("data/controls.txt");
    std::ifstream flowFile("data/flow_demo.txt");
    if (!controlsFile || !flowFile)
    {
        std::cout << "Could not open the data files in the data/ folder.\n";
        return 1;
    }
    const Cockpit cockpit = Cockpit::fromStream(controlsFile);
    const Flow flow = Flow::fromStream(flowFile);

    std::optional<Role> role;
    while (!role.has_value())
    {
        std::cout << "Select your role (PF/PM): ";
        std::string roleText;
        if (!(std::cin >> roleText))
        {
            return 0;
        }
        role = roleFromString(roleText);
    }

    TrainingSession session(cockpit, flow, *role);
    session.start(std::cout);

    while (!session.isFinished())
    {
        std::cout << "\n1. Show cockpit\n"
                  << "2. Show flow progress\n"
                  << "3. Perform action\n"
                  << "0. End session\n"
                  << "Option: ";
        std::string option;
        if (!(std::cin >> option) || option == "0")
        {
            break;
        }

        if (option == "1")
        {
            std::cout << session.getCockpit();
        }
        else if (option == "2")
        {
            std::cout << session.getFlow();
        }
        else if (option == "3")
        {
            std::cout << "Control id and state (example: B ON): ";
            std::string controlId;
            std::string stateText;
            if (!(std::cin >> controlId >> stateText))
            {
                break;
            }
            if (stateText != "ON" && stateText != "OFF")
            {
                std::cout << "State must be ON or OFF.\n";
                continue;
            }
            session.processAction(controlId, stateText == "ON", std::cout);
        }
        else
        {
            std::cout << "Unknown option.\n";
        }
    }

    std::cout << '\n';
    session.generateReport(std::cout);
    return 0;
}

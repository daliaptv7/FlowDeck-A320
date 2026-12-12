#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>

#include "Checklist.h"
#include "Cockpit.h"
#include "CrossCheck.h"
#include "Flow.h"
#include "Role.h"
#include "SwitchCheck.h"
#include "TrainingSession.h"
#include "VerbalCallout.h"
#include "Exceptions.h"

int main()
{
    try
    {
        std::cout << "FlowDeck A320 - Pilot Flow & Checklist Trainer\n"
                  << "Educational demo with fictional procedures.\n\n";

        std::ifstream controlsFile("data/controls.txt");
        if (!controlsFile)
        {
            throw DataFileError("data/controls.txt");
        }
        std::ifstream flowFile("data/flow_demo.txt");
        if (!flowFile)
        {
            throw DataFileError("data/flow_demo.txt");
        }
        const Cockpit cockpit = Cockpit::fromStream(controlsFile);
        const Flow flow = Flow::fromStream(flowFile);

        // Upcast: fiecare make_unique<Derivata> devine unique_ptr<ProcedureStep> in Checklist.
        Checklist checklist("After start (fictional)");
        checklist.addItem(std::make_unique<SwitchCheck>("BATTERY", "ON", Role::PM, "B", true));
        checklist.addItem(std::make_unique<SwitchCheck>("APU MASTER", "ON", Role::PM, "C", true));
        checklist.addItem(std::make_unique<VerbalCallout>("BRIEFING", "COMPLETE", Role::PF));
        checklist.addItem(std::make_unique<CrossCheck>("ALTIMETERS", "SET", Role::PF));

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

        TrainingSession session(cockpit, flow, *role, checklist);
        session.start(std::cout);

        while (!session.isFinished())
        {
            std::cout << "\n1. Show cockpit\n"
                      << "2. Show flow progress\n"
                      << "3. Perform action\n"
                      << "4. Show checklist\n"
                      << "5. Answer checklist item\n"
                      << "6. Undo last action (" << session.undoAvailable() << " available)\n"
                      << "7. Info (action log)\n"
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
            else if (option == "4")
            {
                std::cout << session.getChecklist();
            }
            else if (option == "5")
            {
                const ProcedureStep* item = session.getChecklist().currentItem();
                if (item != nullptr)
                {
                    std::cout << toString(item->getRole()) << ": " << item->getChallenge() << " ... ? ";
                }
                std::string response;
                if (!std::getline(std::cin >> std::ws, response))
                {
                    break;
                }
                session.answerChecklist(response, std::cout);
            }
            else if (option == "6")
            {
                session.undo(std::cout);
            }
            else if (option == "7")
            {
                session.printLog(std::cout);
            }
            else
            {
                std::cout << "Unknown option.\n";
            }
        }

        std::cout << '\n';
        session.generateReport(std::cout);
        std::cout << "Sessions started: " << TrainingSession::getSessionsStarted() << '\n';
        return 0;
    }
    catch (const FlowDeckError& e)
    {
        std::cout << "FlowDeck error: " << e.what() << '\n';
        return 1;
    }
    catch (const std::exception& e)
    {
        std::cout << "Unexpected error: " << e.what() << '\n';
        return 1;
    }
}
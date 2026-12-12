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
#include "ProcedureStepFactory.h"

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

        std::ifstream checklistFile("data/checklist.txt");
        if (!checklistFile)
        {
            throw DataFileError("data/checklist.txt");
        }
        // Factory: citeste fisierul si creeaza SwitchCheck / VerbalCallout / CrossCheck (upcast la ProcedureStep).
        const Checklist checklist = ProcedureStepFactory::loadChecklist(checklistFile);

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
                      << "3. Show checklist\n"
                      << "4. Run checklist\n"
                      << "5. Undo last action (" << session.undoAvailable() << " available)\n"
                      << "6. Info (action log)\n"
                      << "7. Hint\n"
                      << "8. Help (instructions)\n"
                      << "0. End session\n"
                      << "Type an action (e.g. B ON) or an option: ";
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
            else if (session.getCockpit().hasControl(option))
            {
                std::string stateText;
                if (!(std::cin >> stateText))
                {
                    break;
                }
                if (stateText != "ON" && stateText != "OFF")
                {
                    std::cout << "State must be ON or OFF.\n";
                    continue;
                }
                session.processAction(option, stateText == "ON", std::cout);
            }
            else if (option == "3")
            {
                std::cout << session.getChecklist();
            }
            else if (option == "4")
            {
                if (!session.getFlow().isComplete())
                {
                    std::cout << "Finish the flow first, then run the checklist.\n";
                    continue;
                }
                std::cout << "Checklist mode: answer each item (e.g. ON or BATTERY ON). "
                          << "Type HINT for a hint, BACK for the menu.\n";
                const ProcedureStep* item = session.getChecklist().currentItem();
                while (item != nullptr)
                {
                    std::cout << toString(item->getRole()) << ": " << item->getChallenge() << " ... ? ";
                    std::string response;
                    if (!std::getline(std::cin >> std::ws, response) || response == "BACK" || response == "back")
                    {
                        break;
                    }
                    if (response == "HINT" || response == "hint")
                    {
                        session.hint(std::cout);
                    }
                    else
                    {
                        session.answerChecklist(response, std::cout);
                    }
                    item = session.getChecklist().currentItem();
                }
            }
            else if (option == "5")
            {
                session.undo(std::cout);
            }
            else if (option == "6")
            {
                session.printLog(std::cout);
            }
            else if (option == "7")
            {
                session.hint(std::cout);
            }
            else if (option == "8")
            {
                session.printInstructions(std::cout);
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
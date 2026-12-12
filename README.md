# FlowDeck A320 – Pilot Flow & Checklist Trainer

## Overview

FlowDeck A320 is an interactive application developed in C++ that aims to simulate the preparation of an Airbus A320 cockpit, focusing on practicing cockpit flows, completing checklists, and understanding the different responsibilities of the Pilot Flying (PF) and Pilot Monitoring (PM).

The application is designed to provide an interactive learning environment where users can practice cockpit procedures, improve their ability to memorize action sequences, and better understand crew coordination.

## Current Status

- [x] Project setup (CMake, GitHub Actions)
- [x] Core classes: `Control`, `Cockpit`, `FlowStep`, `Flow`, `TrainingSession`
- [x] Console prototype with an interactive menu and a demo scenario loaded from a data file
- [x] Abstract `ProcedureStep` hierarchy (`VerbalCallout`, `SwitchCheck`, `CrossCheck`) and `Checklist` with deep copy via `clone()`
- [x] Exception hierarchy (`FlowDeckError`, `DataFileError`, `ParseError`)
- [x] Static session counter in `TrainingSession`
- [X] Template class with two instantiations
- [X] Second STL container
- [X] Two design patterns (Factory, Command/Undo)
- [x] Interactive help: instructions, hints, checklist mode, direct actions

Everything listed under *Planned Features* and *Planned Technologies* below is planned, not yet implemented.

## How to use

1. Build and run the project (see the build instructions below). The `data/` folder is copied next to the executable automatically.
2. Choose your role: `PF` or `PM`. A virtual crewmate performs the other pilot's steps.
3. Do the flow by typing an action directly at the prompt, e.g. `B ON`.
4. Menu options:
   - `1` show cockpit, `2` show flow progress
   - `3` show checklist, `4` run checklist (answer the items one after another; type `HINT` for a hint, `BACK` for the menu)
   - `5` undo last action, `6` action log
   - `7` hint, `8` help (instructions)
   - `0` end session and show the report
5. Wrong actions (wrong role, wrong order, not in the flow) are counted as mistakes. The switch moves anyway, like in a real cockpit; use Undo to revert it. Hints are counted in the report.

Example (PF): `B ON` (the crewmate does `A ON`) → `C ON` → `4` → `battery on`, `APU MASTER ON`, `complete`, `set checked`.

Scenarios are plain text files in `data/` (`controls.txt`, `flow_demo.txt`, `checklist.txt`), so new fictional procedures can be added without recompiling.

## Motivation

My passion for aviation began during my childhood, when I used to fly with my sister in small aircraft at Tuzla Airport, Romania. Today, she is an Airbus A320 pilot.

The idea for this project came from a conversation with her about the challenges she faced during her pilot training, particularly memorizing cockpit flows and understanding the different responsibilities of the Pilot Flying and Pilot Monitoring.

She explained that an interactive application for practicing these procedures would have been extremely helpful during her training.

Through FlowDeck A320, I aim to combine my passion for aviation with software development and create an application inspired by a real-world need.

## Planned Features

- **Interactive Cockpit:** a 2D cockpit inspired by the Airbus A320, featuring interactive switches, buttons, and instruments.
- **Pilot Role Selection:** practice procedures as either Pilot Flying (PF) or Pilot Monitoring (PM).
- **Flow Training:** practice cockpit action sequences from memory.
- **Checklist Training:** verify cockpit configurations and identify incomplete checks.
- **Virtual Crewmate:** simulate coordination between the two pilots using a rule-based virtual crewmate.
- **Action Validation:** detect incorrect sequences, missed actions, and role-related mistakes.
- **Training Modes:**
  - *Study Mode* – guided learning with explanations and visual hints.
  - *Practice Mode* – independent practice from memory.
  - *Exam Mode* – performance evaluation without assistance.
- **Performance Reports:** receive detailed feedback, scores, and statistics after each training session.
- **Training History:** save previous sessions and track progress over time.
- **Configurable Scenarios:** load cockpit configurations, flows, and checklists from external data files.

## Project Objectives

- Apply object-oriented programming principles to a real-world-inspired application.
- Develop a modular, maintainable, and extensible software architecture.
- Model cockpit components and their interactions.
- Implement procedure validation and performance evaluation algorithms.
- Create an intuitive and interactive user experience.

## Planned Technologies

- **C++23** – core application logic and object-oriented architecture.
- **CMake** – build configuration.
- **SFML** – interactive 2D graphical interface.
- **nlohmann/json** – external data management.
- **Git & GitHub** – version control and continuous integration (GitHub Actions).

## Disclaimer

FlowDeck A320 is an independent university project developed for educational and demonstration purposes. It is not affiliated with Airbus or any airline.

Procedures and flows in this application are fictional or simplified and do not reproduce real Airbus or airline procedures. The application is not intended to replace certified flight training, official aircraft documentation, or airline Standard Operating Procedures (SOPs).

---
## Instrucțiuni de compilare

Proiectul este configurat cu CMake.

Instrucțiuni pentru terminal:

1. Pasul de configurare
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
# sau ./scripts/cmake.sh configure
```

Sau pe Windows cu GCC:
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -G Ninja
# sau ./scripts/cmake.sh configure -g Ninja
```

La acest pas putem cere să generăm fișiere de proiect pentru diverse medii de lucru.

## Cerințe obligatorii

Nerespectarea duce la nepunctarea proiectului

  - programul va fi scris în C++
  - programul va avea un meniu interactiv (doar pentru ilustrarea funcționalității)
  - programul nu are erori de compilare
  - fară variabile globale
  - datele membre private(sau protected)
  - GitHub Actions trecute
  - commit-uri pe Git adecvate si punctuale
  - folosirea a funcționalităților limbajului fără sens
  - folosirea a funcționlităților limbajului cu scopul de a încălca "legal" o altă regulă
      - folosirea excesivă a claselor friend
      - folosirea excesviă a elementelor statice
  - lipsa separarea implementarii de definitie

## Cerințe
- pentru fiecare cerință (sau subcerință) neîndeplinită se scade **1** punct
- [X] definirea a minim **2-3 ieararhii de clase** care sa interactioneze in cadrul temei alese (fie prin compunere, agregare sau doar sa apeleze metodele celeilalte intr-un mod logic)
  - minim o clasa cu:
    - [X] constructori de inițializare [*](https://github.com/Ionnier/poo/tree/main/labs/L02#crearea-obiectelor)
    - [X] constructor supraîncărcat [*](https://github.com/Ionnier/poo/tree/main/labs/L02#supra%C3%AEnc%C4%83rcarea-func%C8%9Biilor)
    - [X] constructori de copiere [*](https://github.com/Ionnier/poo/tree/main/labs/L02#crearea-obiectelor)
    - [X] `operator=` de copiere [*](https://github.com/Ionnier/poo/tree/main/labs/L02#supra%C3%AEnc%C4%83rcarea-operatorilor)
    - [X] destructor [*](https://github.com/Ionnier/poo/tree/main/labs/L02#crearea-obiectelor)
    - [X] `operator<<` pentru afișare (std::ostream) [*](https://github.com/Ionnier/poo/blob/main/labs/L02/fractie.cpp#L123)
    - [X] `operator>>` pentru citire (std::istream) [*](https://github.com/Ionnier/poo/blob/main/labs/L02/fractie.cpp#L128)
    - [X] alt operator supraîncărcat ca funcție membră [*](https://github.com/Ionnier/poo/blob/main/labs/L02/fractie.cpp#L32)
    - [X] alt operator supraîncărcat ca funcție non-membră [*](https://github.com/Ionnier/poo/blob/main/labs/L02/fractie.cpp#L39) - nu neaparat ca friend
  - in derivate
      - [X] implementarea funcționalităților alese prin [upcast](https://github.com/Ionnier/poo/tree/main/labs/L04#solu%C8%9Bie-func%C8%9Bii-virtuale-late-binding) și [downcast](https://github.com/Ionnier/poo/tree/main/labs/L04#smarter-downcast-dynamic-cast)
        - aceasta va fi făcută prin **2-3** metode specifice temei alese
        - funcțiile pentru citire / afișare sau destructorul nu sunt incluse deși o să trebuiască să le implementați 
      - [X] apelarea constructorului din clasa de bază din [constructori din derivate](https://github.com/Ionnier/poo/tree/main/labs/L04#comportamentul-constructorului-la-derivare)
      - [X] suprascris [cc](https://github.com/Ionnier/poo/tree/main/labs/L04#comportamentul-constructorului-de-copiere-la-derivare)/op= pentru copieri/atribuiri corecte
      - [X] destructor [virtual](https://github.com/Ionnier/poo/tree/main/labs/L04#solu%C8%9Bie-func%C8%9Bii-virtuale-late-binding)
  - pentru celelalte clase se va definii doar ce e nevoie
  - minim o ierarhie mai dezvoltata (cu 2-3 clase dintr-o clasa de baza)
  - ierarhie de clasa se considera si daca exista doar o clasa de bază însă care nu moștenește dintr-o clasă din altă ierarhie
- [X] cât mai multe `const` [*](https://github.com/Ionnier/poo/tree/main/labs/L04#reminder-const-everywhere)
- [X] funcții și atribute `static` (în clase) [*](https://github.com/Ionnier/poo/tree/main/labs/L04#static)
  - [X] 1+ atribute statice non-triviale 
  - [X] 1+ funcții statice non-triviale
- [X] excepții [*](https://github.com/Ionnier/poo/tree/main/labs/L04#exception-handling)
  - porniți de la `std::exception`
  - ilustrați propagarea excepțiilor
  - ilustrati upcasting-ul în blocurile catch
  - minim folosit într-un loc în care tratarea erorilor în modurile clasice este mai dificilă
- [X] folosirea unei clase abstracte [*](https://github.com/Ionnier/poo/tree/main/labs/L04#clase-abstracte)
- [X] clase template
  - [X] crearea unei clase template [*](https://github.com/Ionnier/poo/tree/main/labs/L08)
  - [X] 2 instanțieri ale acestei clase
- [X] STL [*](https://github.com/Ionnier/poo/tree/main/labs/L07#stl)
  - [X] utilizarea a două structuri (containere) diferite (vector, list sau orice alt container care e mai mult sau mai putin un array)
  - [X] utilizarea a unui algoritm cu funcție lambda (de exemplu, sort, transform)
-  [X] Design Patterns [*](https://github.com/Ionnier/poo/tree/main/labs/L08)
  - [X] utilizarea a două șabloane de proiectare

### Observații

* Pot exista depunctări până la 2p pentru diferite aspecte precum:
  - memory leak-uri
  - nefolosirea destructorului virtual la nevoie
  - abuzarea de diferite concepte (toate funcțiile declarate virtual)
  - apelarea de funcții virtual în constructori

* În general, acestea sunt prezente în [CppCoreGuideline](https://github.com/isocpp/CppCoreGuidelines/blob/master/CppCoreGuidelines.md), dar nu e nevoie să parcurgeți documentul, doar să scrieți codul suficient de organizat

* folderele `build/` și `install_dir/` sunt adăugate în fișierul `.gitignore` deoarece
conțin fișiere generate și nu ne ajută să le versionăm.

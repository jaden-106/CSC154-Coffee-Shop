# Campus Coffee Shop Ordering System (C++)

**Course:** CSC-154  
**Prototype language:** C++  
**Standard:** C++11 or later

## Overview
This console application is a prototype for replacing the campus coffee shop's
paper ordering process. It demonstrates three roles:

- **Customer:** view the menu and place orders.
- **Barista:** view the order queue and mark orders as completed.
- **Manager:** add, edit, and remove menu items.

## Requirements
- A C++ compiler that supports C++11 or later (for example, g++, clang++, or
  Visual Studio with a modern C++ toolset).
- No third-party libraries are required.

## Compile and run

### Windows using MinGW g++
Open PowerShell or Command Prompt in the project folder:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o coffee_shop.exe
.\coffee_shop.exe
```

### macOS or Linux
```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o coffee_shop
./coffee_shop
```

### Visual Studio
Create a Console App project, add `main.cpp`, then build and run.

## Example workflow
1. Select Customer, view the menu, then place an order using item numbers such
   as `1,2`.
2. Return to the main menu and select Barista.
3. View the queue and mark the order number as completed.
4. Select Manager to add, edit, or remove menu items.

## Current limitations
- Orders and menu changes are stored in memory and reset when the program exits.
- The prototype does not process payments or authenticate users.
- Inventory tracking, delivery, and a graphical/mobile interface are not included.
- Role selection demonstrates the workflows; it is not secure role-based access.

## Project files
- `main.cpp` — C++ console prototype
- `README.md` — project overview and compile/run instructions
- `TEST_PLAN.md` — five test cases and a test execution record
- `AGILE_RETROSPECTIVE.md` — final reflection in Markdown
- `Agile_Retrospective.docx` — editable Word version of the reflection

## Testing
Run the five cases in `TEST_PLAN.md` and record your actual results before
submitting.

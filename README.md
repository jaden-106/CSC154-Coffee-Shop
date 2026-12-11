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

## Example workflow
1. Select Customer, view the menu, then place an order using item numbers such
   as `1,2`.
2. Return to the main menu and select Barista.
3. View the queue and mark the order number as completed.
4. Select Manager to add, edit, or remove menu items.

## Project files
- `main.cpp` — C++ console prototype
- `README.md` — project overview and compile/run instructions
- `TEST_PLAN.md` — five test cases and a test execution record

## Testing
Run the five cases in `TEST_PLAN.md` and record your actual results before
submitting.

## Project Features
- Customer ordering system
- Barista order queue
- Order completion tracking
- Manager menu management
- Input validation and error handling

## Project Limitations
This is a console-based prototype. Orders and menu changes are stored in memory and reset when the program closes. Payment processing and customer accounts are not included.

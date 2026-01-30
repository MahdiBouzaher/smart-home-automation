# Smart Home Automation Manager

A comprehensive C++ command-line application for managing IoT devices in a smart home environment. Built as part of CO2402 Programming module at University of Central Lancashire, demonstrating advanced object-oriented programming principles, design patterns, and modern C++ practices.

## Academic Achievement

Final Grade: 94%

This project received an outstanding mark of 94% for comprehensive implementation of advanced C++ concepts including polymorphism, design patterns, smart pointer memory management, and robust software architecture. The solution successfully met all requirements across "Must Have," "Should Have," and "Could Have" categories, demonstrating strong object-oriented programming principles and maintainable code design.

## Features

### Device Management
- 4 Device Types: Security Cameras, Smart Lights, Thermostats, Smart Speakers
- Full CRUD Operations: Create, Read, Update, Delete devices
- Device Control: Activate/deactivate devices with status tracking
- Connection Monitoring: Track and filter connected/disconnected devices
- Interactive Events: Device-specific interactions (adjust brightness, temperature, volume, view camera feed)

### Room Organization
- Room-Based Grouping: Organize devices by location
- Bulk Operations: Activate/deactivate all devices in a room simultaneously
- Room Duplication: Clone entire rooms with unique device IDs

### Advanced Features
- Search Functionality: Find devices by name with partial matching
- Input Validation: Comprehensive validation for all user inputs
- Unique ID Verification: Prevents duplicate device identifiers
- JSON Persistence: Initialize system from configuration file
- Memory Safety: Smart pointers throughout, no raw pointers

## Technologies & Design

- Language: C++17
- Data Persistence: JSON (nlohmann/json library)
- Design Patterns: Factory Pattern, Manager Pattern
- OOP Principles: Polymorphism, Inheritance, Encapsulation, Abstraction
- Memory Management: Smart pointers, RAII principles

## Installation

### Prerequisites

Compiler with C++17 support:
- g++ 7.0+ (Linux/macOS)
- MSVC 2017+ (Windows)
- Clang 5.0+

Required Library:
- nlohmann/json (header-only)

### Build Instructions

Windows (Visual Studio):
1. Open solution file
2. Build Solution (Ctrl+Shift+B)
3. Run (F5)

Linux/macOS:

sudo apt-get install nlohmann-json3-dev
g++ -std=c++17 *.cpp -o smart_home
./smart_home

## Usage

### Initial Setup
The system initializes from DeviesDetails.json. Ensure this file is in the same directory as the executable.

### Main Menu Options
1. View All Devices - List and manage individual devices
2. Connected Devices - Filter by connection status
3. Disconnected Devices - View offline devices
4. Add New Device - Create devices using factory pattern
5. Search Device - Find devices by name
6. Manage Rooms - Room operations and bulk control

### Example Workflow
1. Start application
2. Select "View All Devices"
3. Choose a device from the list
4. Activate device
5. Perform InteractionEvent
6. Return to main menu

## Project Structure

### Core Classes
- main.cpp - Entry point
- Manager.cpp/h - Main application logic and menu system
- Device.cpp/h - Base device class
- Room.cpp/h - Room management

### Device Types
- SecurityCamera.cpp/h - Security camera implementation
- SmartLight.cpp/h - Smart light implementation
- SmartSpeaker.cpp/h - Smart speaker implementation
- Thermostat.cpp/h - Thermostat implementation

### Enums
- EnumCameraQuality.h - Camera quality definitions
- EnumColourType.h - Color type definitions
- EnumConnectionStatus.h - Connection status definitions
- EnumDeviceType.h - Device type definitions
- EnumInterface.h - Interface state definitions
- EnumPowerType.h - Power type definitions

### Utilities
- AddDeviceFactory.cpp/h - Factory pattern for device creation
- inputValidation.cpp/h - Integer input validation
- StringInputValidation.cpp/h - String input validation
- IsIdUnique.cpp/h - ID uniqueness checker
- FilterByConnectionStatus.cpp/h - Connection status filtering
- CollectCommonInfos.cpp/h - Common device info collection
- ListOfDevices.cpp/h - Device list display
- MenuDisplay.cpp/h - Menu formatting
- DisplayLine.cpp/h - UI helper
- ClearScreen.cpp/h - Screen clearing utility
- DeviceParameters.h - Device parameter definitions

### Data
- DeviesDetails.json - Initial device configuration
- json.hpp - nlohmann/json library

## Key Implementation Details

### Polymorphism
Uses base class pointers to manage derived device types, enabling runtime polymorphism for InteractionEvent and other virtual methods.

### Memory Safety
All dynamic allocation uses make_unique and make_shared. No manual new/delete operations, preventing memory leaks.

### Input Validation
Dedicated validation functions ensure robust error handling for both numeric and string inputs.

### Factory Pattern
The AddDeviceFactory class implements the Factory design pattern, encapsulating device creation logic and enabling easy extensibility for new device types.

## Academic Context

Module: CO2402 - Object Oriented Methods in C++
Institution: University of Central Lancashire
Academic Year: 2024-25

### Requirements Met
- All "Must Have" requirements
- All "Should Have" requirements
- All "Could Have" requirements
- Polymorphic solution with base-type collection
- Smart pointers only (no raw pointers)
- Factory design pattern implementation
- Manager class with minimal main
- Separate header/source files per class
- No memory leaks verified
- Const correctness throughout

## Author

Mahdi Houcine Bouzaher
BSc Computer Science, University of Central Lancashire
Academic Year: 2024-25

## License

This project is submitted as academic coursework. All rights reserved.

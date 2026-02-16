# SeaPlusPlus – Modular C++ Fisheries Compliance Engine

SeaPlusPlus is a modular C++ application designed to simulate and validate fisheries catch compliance rules.

The system models anglers, sea creatures, bag limits, and regulatory checks using structured object-oriented design and CSV-based data configuration.

---

## Project Overview

This project implements a rule-driven engine that:

- Models anglers and their catches
- Applies regulatory bag and species limits
- Differentiates between vertebrate and invertebrate species
- Loads rule data dynamically from CSV files
- Validates compliance against configurable constraints

The architecture separates logic into modular components, allowing for extensibility and clean responsibility boundaries.

---

## Key Software Engineering Concepts

- Object-Oriented Programming (OOP)
- Interface-based design
- Separation of concerns
- CSV-driven configuration
- Multi-class modular architecture
- Data validation and rule processing
- CMake-based build configuration

---

## Project Structure

- `main.cpp` – Application entry point
- `SeaPlusPlusEngine.*` – Core engine logic
- `SpeciesDatabase.*` – Species storage and retrieval
- `BagChecker.*` – Rule validation
- `VertebrateChecker.*` / `InvertebrateChecker.*` – Category-specific validation
- `CSVInfoSupplier` classes – Data loading from CSV
- `VertebrateLimits.csv` / `InvertebrateLimits.csv` – Regulatory data

---

## How to Build

Using CMake:

```bash
mkdir build
cd build
cmake ..
make
./SeaPlusPlus
```

cmake_minimum_required(VERSION 3.30)
project(SeaPlusPlus)

set(CMAKE_CXX_STANDARD 20)

add_executable(SeaPlusPlus main.cpp
        App.cpp
        App.h
        SeaCreature.cpp
        SeaCreature.h
        VertebrateCreature.cpp
        VertebrateCreature.h
        InvertebrateCreature.cpp
        InvertebrateCreature.h
        Angler.cpp
        Angler.h
        SeaPlusPlusEngine.cpp
        SeaPlusPlusEngine.h
        SeaChecker.cpp
        SeaChecker.h
        VertebrateChecker.cpp
        VertebrateChecker.h
        InvertebrateChecker.cpp
        InvertebrateChecker.h
        Bag.h
        Bag.cpp
        BagChecker.h
        BagChecker.cpp
        SeaPlusPlusInfoSupplier.cpp
        SeaPlusPlusInfoSupplier.h
        VertebrateCSVInfoSupplier.cpp
        VertebrateCSVInfoSupplier.h
        InvertebrateCSVInfoSupplier.h
        InvertebrateCSVInfoSupplier.cpp
        SpeciesInfo.h
        SpeciesInfo.cpp
        SpeciesDatabase.cpp
        SpeciesDatabase.h
)

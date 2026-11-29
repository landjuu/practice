cmake_minimum_required(VERSION 4.2)
project(practice)

set(CMAKE_CXX_STANDARD 20)

add_executable(practice
        models/Person.h
        src/Person.cpp
        src/main.cpp
        models/Menu.h
        src/Menu.cpp
        src/Consultation.cpp
        src/Examination.cpp
        models/Examination.h
        src/Operation.cpp
        models/Operation.h
        src/PostoperativeObservation.cpp
        models/PostoperativeObservation.h
        src/Extract.cpp
        models/Extract.h
        models/Consultation.h)

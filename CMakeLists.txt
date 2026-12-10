cmake_minimum_required(VERSION 3.20)
project(Games_Project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(Games_Project
        main.cpp
        XO_Game.cpp
        XO_Game.h
        BoardGame_Framework.h
        Numerical_Tic_Tac_Toe.cpp
        Numerical_Tic_Tac_Toe.h
        Obstacles_Tic_Tac_Toe.h
        Obstacles_Tic_Tac_Toe.cpp
        FiveByFive_TTT.cpp
        FiveByFive_TTT.h
)

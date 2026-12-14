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
        word_TicTacToe.cpp
        word_TicTacToe.h
        dic.txt
        Misere_Tic_Tac_Toe.cpp
        Misere_Tic_Tac_Toe.h
        SUS_TTT.h
        SUS_TTT.cpp
        FourInARow_TTT.h
        FourInARow_TTT.cpp
        Misere_Tic_Tac_Toe.cpp
        Misere_Tic_Tac_Toe.h
        Infinity_Tic_Tac_Toe.cpp
        Infinity_Tic_Tac_Toe.h
        Memory_Tic_Tac_Toe.h
        Memory_Tic_Tac_Toe.cpp
        FourByFour_Tic_Tac_Toe.cpp
        FourByFour_Tic_Tac_Toe.h
        Pyramid_Tic_Tac_Toe.cpp
        Pyramid_Tic_Tac_Toe.h
        Diamond_Tic_Tac_Toe.cpp
        Diamond_Tic_Tac_Toe.h
)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)
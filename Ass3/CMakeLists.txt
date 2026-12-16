cmake_minimum_required(VERSION 3.19)
project(Ass3 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Ass3
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    XO_Game.cpp
    XO_Game.h
    BoardGame_Framework.h
    Misere_Tic_Tac_Toe.cpp
    Misere_Tic_Tac_Toe.h
    FiveByFive_TTT.cpp
    FiveByFive_TTT.h
    word_TicTacToe.cpp
    word_TicTacToe.h
    Obstacles_Tic_Tac_Toe.cpp
    Obstacles_Tic_Tac_Toe.h
    FourByFour_Tic_Tac_Toe.cpp
    FourByFour_Tic_Tac_Toe.h
    SUS_TTT.cpp
    SUS_TTT.h
    Numerical_Tic_Tac_Toe.cpp
    Numerical_Tic_Tac_Toe.h
    FourInARow_TTT.cpp
    FourInARow_TTT.h
    Diamond_Tic_Tac_Toe.cpp
    Diamond_Tic_Tac_Toe.h
    Pyramid_Tic_Tac_Toe.cpp
    Pyramid_Tic_Tac_Toe.h
    Memory_Tic_Tac_Toe.cpp
    Memory_Tic_Tac_Toe.h
    Infinity_Tic_Tac_Toe.cpp
    Infinity_Tic_Tac_Toe.h
    numericalwindow.cpp
    numericalwindow.h

)

target_link_libraries(Ass3
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Ass3
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Ass3
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/dic.txt)
    configure_file(dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)
endif()

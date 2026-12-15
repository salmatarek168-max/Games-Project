#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Tic_Tac_Toe.h"
#include "Obstacles_Tic_Tac_Toe.h"
#include "FiveByFive_TTT.h"
#include "word_TicTacToe.h"
#include "FourInARow_TTT.h"
#include "SUS_TTT.h"
#include <iostream>
#include "Misere_Tic_Tac_Toe.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include "FourByFour_Tic_Tac_Toe.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"


void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
//
void play_SUS() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();


    cout << "Final Score S: " << board->getScoreS() <<" | U: " << board->getScoreU() <<endl;

}

void play_FourInARow() {
    auto ui = std::make_shared<Connect4UI>();
    auto board = std::make_shared<Connect4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFive_TTT>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<wordConsoleUI>();
    auto board = std::make_shared<word_board>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<Misere_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Misere_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<Diamond_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Diamond_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_Obstacles() {
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_Memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1.SUS \n"
            << "2.Four in a row \n"
            <<"3.Five By Five Tic Tac Toe\n"
            <<"4.Word Tic Tac Toe\n"
            <<"5.Misere Tic Tac Toe\n"
            <<"6.Diamond Tic Tac Toe\n"
            <<"6. Diamond Tic Tac Toe\n"
            <<"7.Four By Four Tic Tac Toe\n"
            <<"8.Pyramid Tic Tac Toe\n"
            <<"9.Numerical Tic Tac Toe\n"
            <<"10.Obstacles_Tic Tac Toe\n"
            <<"11.Infinity_Tic Tac Toe\n"
            <<"12.Memory_Tic Tac Toe\n"
            << "13.Classic X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";


        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }


        if (choice == 0) break;


        switch (choice) {
            case 1:
                 play_SUS();
                break;
            case 2:
                play_FourInARow();
                break;
            case 3:
                play_five_by_five();
                break;
            case 4:
                play_word();
                break;
            case 5:
                play_misere();
                break;
            case 6:
                play_diamond();
                break;
            case 7:
                play_four_by_four();
                break;
            case 8:
                play_pyramid();
                break;
            case 9:
                play_numerical();
                break;
            case 10:
                play_Obstacles();
                break;
            case 11:
                play_Infinity();
                break;
                case 12:
                play_Memory();
                break;
            case 13:
                play_xo();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
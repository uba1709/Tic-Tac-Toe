#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <cstdlib>
using namespace std;

void drawBoard(char board[3][3]){
    system("cls");
    cout << "      0     1     2  " << endl;
    cout << "         |     |     " << endl;
    
    // Wiersz 0
    cout << "  0   " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  " << endl;
    cout << "    _____|_____|_____" << endl;
    cout << "         |     |     " << endl;
    
    // Wiersz 1
    cout << "  1   " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  " << endl;
    cout << "    _____|_____|_____" << endl;
    cout << "         |     |     " << endl;
    
    // Wiersz 2
    cout << "  2   " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  " << endl;
    cout << "         |     |     " << endl << endl;
}

void clearBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' '; 
        }
    }
}

void botMove(char board[3][3]){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distr(0, 2);
    int row, col;
    do{
        row = distr(gen);
        col = distr(gen);
    }while (board[row][col] != ' ');
    board[row][col] = 'O';
}

void playerMove(char board[3][3]){
    int rowPlayer, colPlayer;
    bool validMove = false;
    while(!validMove){
        cout << "Twoja kolej (Pamietaj jestes X )\n";
        cout << "Row (0-2): ";    cin >> rowPlayer;
        cout << "Col (0-2): ";    cin >> colPlayer;

        if (rowPlayer < 0 || rowPlayer > 2 || colPlayer < 0 || colPlayer > 2) {
            cout << "Blad! Wybierz numery od 0 do 2.\n\n";
        }
        else if (board[rowPlayer][colPlayer] != ' ') {
            cout << "To pole jest juz zajete! Wybierz inne.\n\n";
        }
        else {
            board[rowPlayer][colPlayer] = 'X'; 
            validMove = true;                 
        }
    }
}   

char checkWinner(char board[3][3]) {
    // 1. Sprawdzanie wierszy (poziomo)
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0]; // Zwraca 'X' lub 'O' w zależności od tego, kto zapełnił linię
        }
    }

    // 2. Sprawdzanie kolumn (pionowo)
    for (int i = 0; i < 3; i++) {
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // 3. Sprawdzanie przekątnych (skosy)
    // Skos od lewej do prawej (\)
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    // Skos od prawej do lewej (/)
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // 4. Sprawdzanie remisu
    // Jeśli kod doszedł tutaj, to znaczy, że nikt nie wygrał. 
    // Sprawdzamy, czy jest jeszcze chociaż jedno wolne miejsce.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return ' '; // Znaleziono wolne miejsce – gramy dalej!
            }
        }
    }

    // Jeśli nie ma wolnych miejsc i nikt nie wygrał -> Remis
    return 'R';
}

int main(){
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    char winner = ' ';
    clearBoard(board);
    while(winner == ' '){
        drawBoard(board);
        playerMove(board);
        botMove(board);
        checkWinner(board);
    }
    if (winner == 'X') cout << "Wygrales! Gratulacje!" << endl;
    else if (winner == 'O') cout << "Przegrales! Bot byl lepszy." << endl;
    else if (winner == 'R') cout << "Remis!" << endl;
    cout << endl;
    return 0;
}
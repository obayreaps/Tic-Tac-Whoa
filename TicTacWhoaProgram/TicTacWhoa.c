/*
Programming Assignment 5: Tic-Tac-Woe
Name: Kevin Le
Date Completed: 12/4/25
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// Protype Declarations
void displayBoard(char board[]);                     // Displays board every round
bool game(bool isPlayer1, char board[]);             // Simulates the game toggling between players and checking win conditions
bool menu();                                         // Prompt user the menu to 1)New Game or 2)Quit Game
int getIndex(char userChoice[]);                     // Calculates index to mark where player's pick their spots
int checkEndCondition(char board[], bool isPlayer1); // Checks for 3-in-a-row or if board is full

int main(void)
{
    char board[9] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}; // Initial values for board
    bool stillPlaying;                                             // Variable to check if player wants to keep playing
    bool gameOngoing;                                              // Check if the game between Ply1 and Ply2 is ongoing
    bool isPlayer1 = true;                                         // Check if current player is Ply1 or not

    printf("Welcome to Tic-Tac-Woe!\n");
    stillPlaying = menu(); // Prompt the user the menu
    displayBoard(board);   // Print board

    while (stillPlaying) // Iterate while user selected new game
    {
        gameOngoing = game(isPlayer1, board);
        if (gameOngoing == false)
        {                          // If the game is over, then prompt user the menu again
            stillPlaying = menu(); // Check if the player selected to new game or quit
            printf("\n");          // Print new line
            if (stillPlaying)      // Print board if the game is still playing, otherwise end it
                displayBoard(board);
        }
    }

    printf("Thank you for playing! Goodbye.\n"); // Message before ending the program
    return 0;
}

// Helper functions
bool game(bool isPlayer1, char board[]) // Simulate game
{
    char userChoice[4];       // Get spot where user selects or when they type "quit"
    int indexOfBoard;         // Used to calculate index to place the user mark
    bool stillPlaying = true; // Condition for the do-while
    int conditionOfTheGame;   // Returns if either player wins, tie, or game still on going

    do
    {
        if (isPlayer1) // Player 1 goes
        {
            printf("\nPlayer 1's Move: ");
            scanf("%s", userChoice);
        }
        else // Player 2 goes
        {
            printf("\nPlayer 2's Move: ");
            scanf("%s", userChoice);
        }

        if (strcmp(userChoice, "quit") == 0) // Checks if either player typed "quit", leave game
        {
            stillPlaying = false;
            if (isPlayer1)
                printf("Player 1 has quit the game.\n");
            else
                printf("Player 2 has quit the gane. \n");
            break;
        }

        // Checks for invalid input (ex. 'A', 'C7',or 'D1000' triggers the condition)
        if ((userChoice[0] < 'A' || userChoice[0] > 'C') || (userChoice[1] < '1' || userChoice[1] > '3'))
        {
            printf("Invalid move, please specify both column and row.\n");
            continue;
        }

        // If Player passes all cases, then the index will be calculated
        indexOfBoard = getIndex(userChoice);
        if (board[indexOfBoard] != ' ') // Checks if the spot is already taken
        {
            printf("Spot already taken. Please try again\n");
            continue;
        }

        // Otherwise determine the current player and mark the spot they typed
        if (isPlayer1)
        {
            board[indexOfBoard] = 'X';
        }
        else
        {
            board[indexOfBoard] = 'O';
        }

        displayBoard(board); // Display updated board

        // Check to see if there's 3 in a row or there are no more spots left (tie)
        conditionOfTheGame = checkEndCondition(board, isPlayer1);

        if (conditionOfTheGame == 1) // Check if Player 1 wins/made 3-in-a-row
        {
            printf("Player 1 wins!\n");
            stillPlaying = false; // Marks the end of the game
            break;                // Breaks out of do while
        }
        else if (conditionOfTheGame == 2) // Check if Player 2 wins/made 3-in-a-row
        {
            printf("Player 2 wins!\n");
            stillPlaying = false; // marks the end of the game
            break;                // Breaks out of do while
        }
        else if (conditionOfTheGame == 3)
        {
            printf("It's a Tie!\n");
            stillPlaying = false; // Marks end of the game
            break;                // Breaks out of do while
        }

        // Toggles between players after match evaluation
        isPlayer1 = !isPlayer1;
    } while (stillPlaying); // checks if game is still on going

    // Resets the board when game ends for new game in future
    for (int i = 0; i < 9; i++)
        board[i] = ' ';

    return stillPlaying; // Return stillPlaying (false to indicate game ends)
}

bool menu() // Prompt user the menu
{
    int menuChoice; // Variable to get user choice for new game or quit
    bool choice;    // Returns either 1(New game) or 2(Exit Game)

    do
    {
        printf("\n1. NewGame\n");
        printf("2. Exit\n");
        printf("Choice: ");
        scanf("%d", &menuChoice); // Get user input

        if (menuChoice == 1) // Check if user wants to play new game
            choice = true;
        else if (menuChoice == 2) // Check if user wants to exit game
            choice = false;
        else // Case when user enters invalid input
        {

            // Clears the variable, menuChoice, to prevent infinite loop
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;

            printf("\nInvalid input. Please select the correct choice below:\n");
        }
    } while (menuChoice < 1 || menuChoice > 2); // Will repeat if user doesn't type correct input
    return choice; // Returns either 1 or 2
}

void displayBoard(char board[]) // Displays board every round
{
    printf("\n");
    for (int i = 0; i < 3; i++) // Prints each row of the board
    {
        printf("%d ", 3 - i);       // Prints the row index
        for (int j = 0; j < 3; j++) // Prints each column
        {
            if (board[i * 3 + j] == ' ' && i == 2) // Prints the empty space for A1, B1, and C1
                printf("   ");
            else if (board[i * 3 + j] == ' ') // Prints lines for the spots for top two rows
                printf("___");
            else if (i == 2) // Prints value for bottom spots (A1,B1,C1)
                printf(" %c ", board[i * 3 + j]);
            else // Prints value for top two rows
                printf("_%c_", board[i * 3 + j]);
            if (j < 2) // Prints the vertical lines to separate spots
                printf("|");
        }
        printf("\n"); // Creates new line to work to print the next row
    }
    printf("   A   B   C\n\n"); // Prints the column index
}

int getIndex(char userChoice[]) // Calculates the index based on user input (self explanatory)
{
    int indexOfBoard;
    if (userChoice[0] == 'A' && userChoice[1] == '1')
        indexOfBoard = 6;
    else if (userChoice[0] == 'A' && userChoice[1] == '2')
        indexOfBoard = 3;
    else if (userChoice[0] == 'A' && userChoice[1] == '3')
        indexOfBoard = 0;
    else if (userChoice[0] == 'B' && userChoice[1] == '1')
        indexOfBoard = 7;
    else if (userChoice[0] == 'B' && userChoice[1] == '2')
        indexOfBoard = 4;
    else if (userChoice[0] == 'B' && userChoice[1] == '3')
        indexOfBoard = 1;
    else if (userChoice[0] == 'C' && userChoice[1] == '1')
        indexOfBoard = 8;
    else if (userChoice[0] == 'C' && userChoice[1] == '2')
        indexOfBoard = 5;
    else if (userChoice[0] == 'C' && userChoice[1] == '3')
        indexOfBoard = 2;
    return indexOfBoard;
}

int checkEndCondition(char board[], bool isPlayer1) // Check for 3-in-a-row or if board is full
{
    int gameCondition;
    /*
    0 = Game is still on going
    1 = Player 1 wins
    2 = Player 2 wins
    3 = Board is full = Tie
    */

    // Checks all possible winning moves made by Player 1 for 3-in-a-row
    if (isPlayer1 && ((board[0] == 'X' && board[3] == 'X' && board[6] == 'X') ||
                      (board[1] == 'X' && board[4] == 'X' && board[7] == 'X') ||
                      (board[2] == 'X' && board[5] == 'X' && board[8] == 'X') ||
                      (board[0] == 'X' && board[1] == 'X' && board[2] == 'X') ||
                      (board[3] == 'X' && board[4] == 'X' && board[5] == 'X') ||
                      (board[6] == 'X' && board[7] == 'X' && board[8] == 'X') ||
                      (board[0] == 'X' && board[4] == 'X' && board[8] == 'X') ||
                      (board[2] == 'X' && board[4] == 'X' && board[6] == 'X')))
        gameCondition = 1;

    // Checks all possible winning moves made by Player 2 for 3-in-a-row
    else if (!isPlayer1 && ((board[0] == 'O' && board[3] == 'O' && board[6] == 'O') ||
                            (board[1] == 'O' && board[4] == 'O' && board[7] == 'O') ||
                            (board[2] == 'O' && board[5] == 'O' && board[8] == 'O') ||
                            (board[0] == 'O' && board[1] == 'O' && board[2] == 'O') ||
                            (board[3] == 'O' && board[4] == 'O' && board[5] == 'O') ||
                            (board[6] == 'O' && board[7] == 'O' && board[8] == 'O') ||
                            (board[0] == 'O' && board[4] == 'O' && board[8] == 'O') ||
                            (board[2] == 'O' && board[4] == 'O' && board[6] == 'O')))
        gameCondition = 2;

    else // Check if the board is full
    {
        bool isBoardFull = true;
        for (int i = 0; i < 9; i++)
        {
            if (board[i] == ' ') // If one spot is empty, then indicate board is NOT full
                isBoardFull = false;
        }
        if (isBoardFull) // If board is full, then return 3
            gameCondition = 3;
        else // If board is NOT full, then return 0
            gameCondition = 0;
    }
    return gameCondition;
}

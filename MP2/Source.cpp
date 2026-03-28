/*
    Roll' em Pigs
    Collin Snider
    3/29/26
    MP2
    Intro Programming
*/

#include <iostream>
#include <string>
#include <random>

using namespace std;

char getInput(void);                                    //initialize functions
bool isWinningScore(int score);
bool isTurnPointsLost(int die1value, int die2value);
bool isGameScoreLost(int die1value, int die2value);
int rollDie(void);
int makeTurn(int& turnPoints, int& gameScore);
void printScore(int p1, int p2, string n1, string n2);
void whoWon(int p1, int p2, string n1, string n2);

string getPlayerName() {
    string name;                                        //string to get the player names
    cout << "What is your name?: ";
    cin >> name;
    return name;
}

int rollDie(void) {
    static random_device rd;                            //function to ouput reandom from 1-6, or 1 dice roll
    static mt19937 gen(rd());
    static uniform_int_distribution<int> dist(1, 6);
    return dist(gen);
}

char getInput(void) {                                   //get input to either roll again or end the curret turn
    char c = ' ';
    while (true) {
        cout << "Roll again?\n\n[R] Yes\n[E] No\n\n";
        cin >> c;
        if (c == 'R' || c == 'r' || c == 'E' || c == 'e')   //valid inputs
        {
            return c;                                       //return the decision
            break;
        }
        else
            cout << "\n Invalid input \n\n";
    }
                                                
}

    
bool isWinningScore(int score) {                        //end the game if someone has a score >= 100
    return score >= 100;
}

bool isTurnPointsLost(int d1, int d2) {                 //lose turn points if either dices is 1 but not both (XOR)
    return (d1 == 1 || d2 == 1);
}

bool isGameScoreLost(int d1, int d2) {                  //lose all points if all dice are 1 (AND)
    return (d1 == 1 && d2 == 1);
}

int makeTurn(int& turnPoints, int& gameScore) {         //structure for each turn
    int d1 = rollDie();                                 //roll die twice
    int d2 = rollDie();

    cout << "Dice 1: " << d1 << endl;                   //output numbers
    cout << "Dice 2: " << d2 << endl;

    if (isGameScoreLost(d1, d2)) {
        cout << "Both ones! You lose all points!\n";    //if you lose all points with two ones
        turnPoints = 0;                                 //set all points to 0
        gameScore = 0;
        return -1;                                      //returns to main
    }

    if (isTurnPointsLost(d1, d2)) {                     //if you lose your turn points with one one point die
        cout << "Rolled a 1! Turn points lost.\n";
        turnPoints = 0;                                 //set turn points to 0
        return -1;                                      //returns to main
    }

    int total = d1 + d2;                                //if normal turn, add die points
    turnPoints += total;                                //add to total

    cout << "Total: " << total << endl;                 //output points
    cout << "Turn points: " << turnPoints << endl << endl;

    return total;
}

void printScore(int p1, int p2, string n1, string n2) {                     //print the current scores
    cout << "\n================ CURRENT SCORE ================\n";          //Large breaks to easily see different turns
    cout << n1 << ": " << p1 << endl;
    cout << n2 << ": " << p2 << endl;
    cout << "===============================================\n\n";
}

void whoWon(int p1, int p2, string n1, string n2) {                         //condition awaits >=100 and outputs the winner
    if (p1 >= 100)
        cout << n1 << " Won!";
    else if (p2 >= 100)
        cout << n2 << " Won!";                                              //ouput winner
}

int main() {
    int player1Score = 0;
    int player2Score = 0;

    string player1Name = getPlayerName();                                   //get the player names
    cout << "\n\n";
    string player2Name = getPlayerName();

    cout << endl << player1Name << " versus " << player2Name << endl << endl;   //call the match

    while (!isWinningScore(player1Score) && !isWinningScore(player2Score)) {    //ouput current scores

        cout << "\n====================================================\n";     //break for turns
        cout << "               " << player1Name << "'s TURN\n";
        cout << "====================================================\n\n";

        int turnPoints = 0;                                                     //init turn points
        bool rolling = true;

        while (rolling) {
            int result = makeTurn(turnPoints, player1Score); 

            if (result == -1) {
                cout << "\n----- TURN ENDED AUTOMATICALLY -----\n\n";           //output if someone scores at least 1, 1
                break;
            }

            char choice = getInput();                                           //keep playing if R or r
            rolling = (choice == 'R' || choice == 'r');
        }

        player1Score += turnPoints;                                             //total turn points

        if (isWinningScore(player1Score))                                       //stop player 2 if player 1 is >=100
            break;


        cout << "\n====================================================\n";     //clear break
        cout << "               " << player2Name << "'s TURN\n";
        cout << "====================================================\n\n";

        turnPoints = 0;                                                         //init turn points
        rolling = true;

        while (rolling) {
            int result = makeTurn(turnPoints, player2Score);                    

            if (result == -1) {                                                 //retrun to main if a 1 is rolled
                cout << "\n----- TURN ENDED AUTOMATICALLY -----\n\n";
                break;
            }
            else if (turnPoints >= 20)                                          //stop playing if the turn points >= 20
                rolling = false;
            else
                rolling = true;                                                 //keep playing if else
        }

        player2Score += turnPoints;                                             //increment total score

        printScore(player1Score, player2Score, player1Name, player2Name);       //ouput scores from this round
    }

    cout << "\n================ FINAL SCORE ================\n";                //after the game is over, finish the code/ console output with this text block
    cout << player1Name << ": " << player1Score << endl;
    cout << player2Name << ": " << player2Score << endl;
    cout << "=============================================\n\n";

    whoWon(player1Score, player2Score, player1Name, player2Name);

    return 0;
}
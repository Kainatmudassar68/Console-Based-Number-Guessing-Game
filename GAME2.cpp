#include<iostream>
#include<cstdlib>
#include<ctime>
#include<fstream>
#include<string>
using namespace std;

int getDifficultyLevel(string& user_name)
{
    cout << "Player Name: ";
    cin >> user_name;
    int selection;

    cout << "             Welcome to Number Guessing Game               " << endl;
    cout << "Select Difficulty Level:-" << endl;
    cout << "1. Easy (Range: 1-50, Attempts: 12)" << endl;
    cout << "2. Medium (Range: 1-100, Attempts: 10)" << endl;
    cout << "3. Hard (Range: 1-200, Attempts: 8)" << endl;
    cout << "Enter your choice = ";
    cin >> selection;
    return selection;
}

void setGameParameters(int selection, int& range, int& attempts)
{
    if (selection == 1)
    {
        range = 50;
        attempts = 12;
    }
    else if (selection == 2)
    {
        range = 100;
        attempts = 10;
    }
    else if (selection == 3)
    {
        range = 200;
        attempts = 8;
    }
    else {
        cout << "Invalid choice. Exiting game." << endl;
        exit(0);
    }
}

void giveHint(int aim, int range, int& hintsUsed, int& attempts)
{
    if (hintsUsed <= 0)
    {
        cout << "No more hints left" << endl;
        return;
    }
    char hint;
    cout << "Do you want a hint? (Y/N)= ";
    cin >> hint;
    if (hint == 'y' || hint == 'Y')
    {
        if (hintsUsed == 2)
        {
            if (aim % 2 == 0)
            {
                cout << "Hint= The number is even" << endl;
            }
            else
            {
                cout << "Hint= The number is odd" << endl;
            }
        }
        if (hintsUsed == 1)
        {
            if (aim <= range / 2)
            {
                cout << "Hint= The number is in the lower half of the range" << endl;
            }
            else
            {
                cout << "Hint= The number is in the upper half of the range" << endl;
            }
        }
        hintsUsed--;
        attempts--;
    }
}

int calculateScore(int attempts, int hintsUsed)
{
    int score = (attempts * 10 - hintsUsed * 5);
    return (score < 0) ? 0 : score;
}

void checkGuess(int aim, int guess)
{
    int difference = abs(aim - guess);
    if (difference > 40)
    {
        cout << "Way off" << endl;
    }
    else if (difference > 20)
    {
        cout << "Still quite far" << endl;
    }
    else if (difference > 10)
    {
        cout << "You're getting close!" << endl;
    }
    else
    {
        cout << "Almost there!" << endl;
    }
}

bool startGame(int range, int& attempts, int aim)
{
    int guess, hintsUsed = 2;
    bool win = false;
    while (attempts > 0)
    {
        cout << "Enter your guess (1-" << range << ") = ";
        cin >> guess;
        if (guess < 1 || guess > range)
        {
            cout << "Invalid input! Please guess a number within the range" << endl;
            continue;
        }
        attempts--;
        if (guess == aim)
        {
            cout << "Correct! You've guessed the number" << endl;
            win = true;
            break;
        }
        checkGuess(aim, guess);
        giveHint(aim, range, hintsUsed, attempts);
        cout << "Attempts left = " << attempts << endl;
    }
    if (!win)
    {
        cout << "Game over! The correct number was " << aim << endl;
    }
    return win;
}

int main()
{
    srand(time(0));
    int range = 0, attempts = 0, selection = 0, aim = 0;
    string user_name;
    bool win = false;

    selection = getDifficultyLevel(user_name);
    setGameParameters(selection, range, attempts);
    aim = rand() % range + 1;
    cout << "Game started! You have " << attempts << " attempts to guess the number" << endl;

    win = startGame(range, attempts, aim);
    int hintsUsed = 2 - (attempts / 5);
    int score = calculateScore(attempts, hintsUsed);
    cout << "Your final score = " << score << endl;

    ofstream out;
    out.open("Score.txt");
    out << "Player Name: " << user_name << endl;
    out << "Game Difficulty Level: " << ((range == 50) ? "Easy" : (range == 100) ? "Medium" : "Hard") << endl;
    out << "Final Score: " << score << endl;
    out << "Game result: " << ((win) ? "won" : "loss") << endl;
    out.close();

    cout << "Game Results are saved in the ScoreE.txt" << endl;
    system("Pause");
    
}

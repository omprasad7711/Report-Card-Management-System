#include <iostream>
#include <cstdlib>  
#include <ctime>    
using namespace std;

int main() {
    srand(time(0)); 
    
    int secretNumber = rand() % 100 + 1; 
    int guess;
    int attempts = 0;
    
    cout << "🎯 Welcome to the Number Guessing Game!" << endl;
    cout << "I have chosen a number between 1 and 100." << endl;
    cout << "Try to guess it!" << endl;
    
    
    while (true) {
        cout << "\nEnter your guess: ";
        cin >> guess;
        attempts++;
        
        if (guess < secretNumber) {
            cout << "Too low! Try again.";
        } 
        else if (guess > secretNumber) {
            cout << "Too high! Try again.";
        } 
        else {
            cout << " Congratulations! You guessed the number " 
                 << secretNumber << " in " << attempts << " attempts." << endl;
            break; 
        }
    }
    
    return 0;
}

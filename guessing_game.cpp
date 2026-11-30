#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0)); // Seed for random number generation
    int secretNumber = (rand() % 100) + 1; // Random number between 1 and 100
    int guess = 0;
    int attempts = 0;

    cout << "===== NUMBER GUESSING GAME =====" << endl;
    cout << "I have chosen a number between 1 and 100." << endl;
    cout << "Try to guess it!" << endl;

    while (guess != secretNumber) {
        cout << "\nEnter your guess: ";
        cin >> guess;
        attempts++;

        if (guess > secretNumber) {
            cout << "Too High! Try a smaller number." << endl;
        } else if (guess < secretNumber) {
            cout << "Too Low! Try a larger number." << endl;
        } else {
            cout << "\nCongratulations! You guessed the number " << secretNumber 
                 << " correctly in " << attempts << " attempts!" << endl;
        }
    }

    return 0;
}

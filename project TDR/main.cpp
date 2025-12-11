#include <iostream>
#include "truthAndDare.h"
using namespace std;

int main(){
	
	srand(time(0));

    welcomeScreen();
    loadHistory();
    setupPlayers();

    int choice;

    while (true) {
        int p = getRandomPlayer();

        cout << "\n" << players[p] << ", it's your turn!\n";
        cout << "1. Truth\n2. Dare\n3. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            int t = getRandomTruth();
            saveTruthHistory(p, players[p], t, truths[t]); // NEW
            cout << "\nTruth for " << players[p] << ": " << truths[t] << "\n";
        }
        else if (choice == 2) {
            int d = getRandomDare();
            saveDareHistory(p, players[p], d, dares[d]); // NEW
            cout << "\nDare for " << players[p] << ": " << dares[d] << "\n";
        }
        else if (choice == 3) {
            cout << "\nExiting... Thanks for playing!\n";
            break;
        }
        else {
            cout << "Invalid option. Try again.\n";
        }
    }

	
	
	return 0;
}

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <limits>

using namespace std;
// ------------------ CONSTANTS ------------------
const int TOTAL_TRUTHS = 50;
const int TOTAL_DARES  = 50;
const int MAX_PLAYERS  = 20;


// ------------------ TRUTH ARRAY ------------------
string truths[TOTAL_TRUTHS] = {
    "What is your biggest fear?",
    "What is a secret you have never told anyone?",
    "Who was your first crush?",
    "What is the most embarrassing thing you’ve done?",
    "What makes you really happy?",
    "What is something you regret?",
    "What is your dream job?",
    "What is your worst habit?",
    "What is the most childish thing you still do?",
    "What is something you are proud of?",
    "Have you ever lied to your best friend?",
    "What is your guilty pleasure?",
    "What is your biggest insecurity?",
    "Have you ever broken a promise?",
    "What is a talent you wish you had?",
    "Have you ever cheated in a game?",
    "What’s your most irrational fear?",
    "What’s your biggest pet peeve?",
    "What’s a habit you want to break?",
    "What lie do you tell most often?",
    "What is your dream travel destination?",
    "What is your biggest achievement?",
    "What is your biggest failure?",
    "What motivates you the most?",
    "What is something you can’t live without?",
    "What is something you want to change about yourself?",
    "If you could change one thing about your past, what would it be?",
    "What is the most difficult decision you ever made?",
    "What is a secret talent you have?",
    "What was your worst birthday experience?",
    "Have you ever cried in public?",
    "What is your biggest turn-off?",
    "What is your biggest turn-on?",
    "What is something you are afraid to admit?",
    "What is your worst purchase ever?",
    "What is your most treasured memory?",
    "What is your most disliked chore?",
    "What is something you want to learn?",
    "What is a lie you told recently?",
    "What is your most embarrassing nickname?",
    "Have you ever stalked someone online?",
    "What is something weird you like?",
    "What is a food you hate?",
    "What is something you pretend to like but don’t?",
    "Who do you trust the most?",
    "What is the best advice you ever received?",
    "What is the worst advice you ever received?",
    "What scares you the most about the future?",
    "What is a promise you failed to keep?",
    "What is the last thing that made you cry?"
};

// ------------------ DARE ARRAY ------------------
string dares[TOTAL_DARES] = {
    "Sing a song loudly.",
    "Dance for 30 seconds.",
    "Speak without closing your mouth for 1 minute.",
    "Do 10 pushups.",
    "Imitate a celebrity for 20 seconds.",
    "Do your best evil laugh.",
    "Talk in a funny accent for 2 rounds.",
    "Show the last photo in your gallery.",
    "Say the alphabet backward.",
    "Hold a funny pose for 10 seconds.",
    "Act like a monkey.",
    "Tell a joke.",
    "Eat a spoon of something spicy.",
    "Do a silly walk across the room.",
    "Try to lick your elbow.",
    "Act like a robot.",
    "Talk like a baby for 1 minute.",
    "Make an animal sound until someone guesses it.",
    "Spin around 10 times.",
    "Pretend to be invisible.",
    "Do 20 jumping jacks.",
    "Compliment everyone in the group.",
    "Try to balance something on your head.",
    "Act like you are underwater.",
    "Walk like a crab.",
    "Act like you just won a million dollars.",
    "Roast yourself for 15 seconds.",
    "Do your best superhero pose.",
    "Make a funny face for 20 seconds.",
    "Pretend to cry loudly.",
    "Try to whistle.",
    "Take a selfie with a funny face.",
    "Pretend to be a teacher for 30 seconds.",
    "Talk like a robot.",
    "Act like a chicken.",
    "Say 5 nice things about yourself.",
    "Pretend to take a phone call dramatically.",
    "Say a tongue twister quickly.",
    "Do 5 sit-ups.",
    "Freeze like a statue for 20 seconds.",
    "Try to juggle imaginary balls.",
    "Pretend you are on a cooking show.",
    "Try to rap a sentence.",
    "Act like you are in slow motion.",
    "Talk like a news reporter.",
    "Pretend to be a cat.",
    "Balance on one foot for 15 seconds.",
    "Make a funny noise.",
    "Dance like there is no music."
};

// ------------------ USED CHECK ARRAYS ------------------
bool usedTruths[TOTAL_TRUTHS] = {false};
bool usedDares[TOTAL_DARES]   = {false};

string players[MAX_PLAYERS];
bool usedPlayers[MAX_PLAYERS] = {false};
int totalPlayers = 0;

string historyFile = "history.txt";


void welcomeScreen() {
    cout << "==========================================================\n";
    cout << "*            ********* ****    ******                     \n";
    cout << "*                *     *   *   *     |                    \n";
	cout << "*                *     *    *  *     |     -TRUTH         \n";
	cout << "*                *     *     | ******        AND DARE     \n";
	cout << "*                *     *    *  **  	       RANDOMIZER  \n";
	cout << "*                *     *   *   * **           			   \n";
	cout << "*                *     ****    *   **                     \n";
    cout << "==========================================================\n";
}
void loadHistory() {
    ifstream file(historyFile.c_str());
    if (!file.is_open()) return;

    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
		//turns the info from the file act like input
        stringstream ss(line);
		//create varaibles
        string type;
        int index;
        string taskName;
        int playerIndex;
        string playerName;
		//works like cin, inserts the info read from the file into the new variables
        ss >> type >> index >> taskName >> playerIndex;

        // read the rest of the line as full player name
        getline(ss, playerName);
        if (!playerName.empty() && playerName[0] == ' ')
            playerName.erase(0, 1);

        // -------------------- TRUTH --------------------
        //will read the history to know which truths have been used and we writes the UsedTruths array to keep a new record 
        if (type == "T" && index >= 0 && index < TOTAL_TRUTHS) {
            usedTruths[index] = true;
			//re writes which players had been used it previous game
            if (playerIndex >= 0 && playerIndex < MAX_PLAYERS) {
                usedPlayers[playerIndex] = true;
                players[playerIndex] = playerName;
            }
        }

        // -------------------- DARE --------------------
        //will read the history to know which dares have been used and we writes the UsedDares array to keep a new record
        else if (type == "D" && index >= 0 && index < TOTAL_DARES) {
            usedDares[index] = true;

            if (playerIndex >= 0 && playerIndex < MAX_PLAYERS) {
                usedPlayers[playerIndex] = true;
                players[playerIndex] = playerName;
            }
        }
    }

    file.close();
}
void saveTruthHistory(int playerIndex, string playerName, int truthIndex, string name) {
    ofstream file(historyFile.c_str(), ios::app);
    file << "T " << truthIndex << " " << name<< " " << playerIndex << " " << playerName << endl;
}

void saveDareHistory(int playerIndex,  string playerName, int dareIndex, string name) {
    ofstream file(historyFile.c_str(), ios::app);
    file << "D " << dareIndex << " " << name<< " " << playerIndex << " " << playerName << endl;
}
int getRandomTruth() {
    while (true) {
        int i = rand() % TOTAL_TRUTHS;
        if (!usedTruths[i]) {
            usedTruths[i] = true;
            return i;
        }
    }
}


int getRandomDare() {
	
    while (true) {
        int i = rand() % TOTAL_DARES;
        if (!usedDares[i]) {
            usedDares[i] = true;
            return i;
        }
    }
}
void setupPlayers() {
    cout << "\nEnter number of players (max 20): ";
    cin >> totalPlayers;

    while (totalPlayers < 2 || totalPlayers > MAX_PLAYERS) {
        cout << "Invalid. Enter between 2 and 20: ";
        cin >> totalPlayers;
    }

    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter player names:\n";
    for (int i = 0; i < totalPlayers; i++) {
        cout << "Player " << (i + 1) << ": ";
        getline(cin, players[i]); // now this works for multi-word names
		usedPlayers[i] = false;
    }
}

int getRandomPlayer() {
	
    bool allUsed = true;
    //checks if there are an unused players left
    for (int i = 0; i < totalPlayers; i++) {
        if (!usedPlayers[i]) {
            allUsed = false;
            break;
        }
    }
	//if all are used then it changes the bool value of evry player to start a new cycle
    if (allUsed) {
        for (int i = 0; i < totalPlayers; i++)
            usedPlayers[i] = false;
    }
	//selects a random players, without repeating older ones
    while (true) {
        int i = rand() % totalPlayers;
        if (!usedPlayers[i]) {
            usedPlayers[i] = true;
            return i;
        }
    }
}


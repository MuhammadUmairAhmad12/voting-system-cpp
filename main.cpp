#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <sstream>
#include <cstdint>
#include <cstdlib>
#include <cctype>

using namespace std;

const int MAX_CANDIDATES = 5;
const string USERS_FILE = "users.txt";
const string VOTES_FILE = "votes.txt";

struct Candidate {
    string name;
    int votes;
};

Candidate candidates[MAX_CANDIDATES] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0},
    {"Diana", 0},
    {"Eve", 0}
};

// Read a complete line safely (exits if input is closed)
string readLine(string message) {
    string value;
    cout << message;

    if (!getline(cin, value)) {
        cout << "\nInput closed. Goodbye!\n";
        exit(0);
    }

    return value;
}

// Convert text to lowercase (so A@x.com and a@x.com are the same email)
string toLower(string s) {
    for (char &c : s) {
        c = tolower((unsigned char)c);
    }
    return s;
}

// Validate email
bool validEmail(string email) {
    size_t at = email.find('@');
    size_t dot = email.find('.', at == string::npos ? 0 : at);

    return at != string::npos &&
           at > 0 &&
           dot != string::npos &&
           dot > at + 1 &&
           dot < email.length() - 1 &&
           email.find_first_of(" \t") == string::npos;
}

// Basic salted password hashing for educational use
// Not suitable for real-world password security.
string hashPassword(string password, string email) {
    uint64_t hash = 14695981039346656037ULL;

    string input = email + "|" + password;

    for (int round = 0; round < 10000; round++) {
        for (unsigned char ch : input) {
            hash ^= ch;
            hash *= 1099511628211ULL;
        }
    }

    stringstream ss;
    ss << hex << hash;
    return ss.str();
}

// Check whether email already exists
bool emailExists(string email) {
    ifstream file(USERS_FILE);

    string savedEmail, savedHash;

    while (file >> savedEmail >> savedHash) {
        if (savedEmail == email) {
            return true;
        }
    }

    return false;
}

// Signup
void signup() {
    string email, password;

    email = toLower(readLine("Enter email: "));

    if (!validEmail(email)) {
        cout << "Invalid email address!\n";
        return;
    }

    if (emailExists(email)) {
        cout << "This email is already registered!\n";
        return;
    }

    password = readLine("Enter password: ");

    if (password.length() < 6 ||
        password.find_first_of(" \t") != string::npos) {
        cout << "Password must contain at least 6 characters "
             << "and no spaces!\n";
        return;
    }

    ofstream file(USERS_FILE, ios::app);

    if (!file) {
        cout << "Error: Unable to open users file!\n";
        return;
    }

    file << email << " " << hashPassword(password, email) << endl;

    if (!file) {
        cout << "Error saving account!\n";
        return;
    }

    cout << "Signup successful!\n";
}

// Login
bool login(string &loggedInEmail) {
    string email, password;
    string savedEmail, savedHash;

    email = toLower(readLine("Enter email: "));
    password = readLine("Enter password: ");

    ifstream file(USERS_FILE);

    if (!file) {
        cout << "No registered users found!\n";
        return false;
    }

    string enteredHash = hashPassword(password, email);

    while (file >> savedEmail >> savedHash) {
        if (savedEmail == email && savedHash == enteredHash) {
            cout << "Login successful!\n";
            loggedInEmail = email;
            return true;
        }
    }

    cout << "Invalid email or password!\n";
    return false;
}

// Check whether user has already voted
bool hasVoted(string email) {
    ifstream file(VOTES_FILE);

    string savedEmail;
    int choice;

    while (file >> savedEmail >> choice) {
        if (savedEmail == email) {
            return true;
        }
    }

    return false;
}

// Load votes
void loadVotes() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }

    ifstream file(VOTES_FILE);

    if (!file) {
        return;
    }

    string email;
    int choice;

    while (file >> email >> choice) {
        if (choice >= 1 && choice <= MAX_CANDIDATES) {
            candidates[choice - 1].votes++;
        }
    }
}

// Read valid integer input
// The number is changed only when the input is fully valid
bool readInteger(int &number) {
    string input;

    if (!getline(cin, input)) {
        cout << "\nInput closed. Goodbye!\n";
        exit(0);
    }

    stringstream ss(input);
    int temp;
    char extra;

    if (!(ss >> temp) || (ss >> extra)) {
        return false;
    }

    number = temp;
    return true;
}

// Voting function
void vote(string email) {
    if (hasVoted(email)) {
        cout << "You have already voted!\n";
        return;
    }

    cout << "\n--- Vote for a Candidate ---\n";

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        cout << i + 1 << ". " << candidates[i].name << endl;
    }

    int choice;

    cout << "Enter your choice (1-" << MAX_CANDIDATES << "): ";

    if (!readInteger(choice)) {
        cout << "Invalid input! Enter a number.\n";
        return;
    }

    if (choice < 1 || choice > MAX_CANDIDATES) {
        cout << "Invalid candidate choice!\n";
        return;
    }

    // Save vote before updating memory
    ofstream file(VOTES_FILE, ios::app);

    if (!file) {
        cout << "Error: Unable to save vote!\n";
        return;
    }

    file << email << " " << choice << endl;
    file.close();

    if (!file) {
        cout << "Error while saving vote!\n";
        return;
    }

    candidates[choice - 1].votes++;

    cout << "Your vote for "
         << candidates[choice - 1].name
         << " has been recorded!\n";
}

// Show results
void showResults() {
    cout << "\n--- Voting Results ---\n";

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        cout << candidates[i].name
             << ": " << candidates[i].votes
             << " votes\n";
    }
}

// Main function
int main() {
    int userChoice = 0;
    bool authenticated = false;
    string loggedInEmail;

    loadVotes();

    // Authentication menu
    while (!authenticated) {
        cout << "\n--- User Authentication ---\n";
        cout << "1. Signup\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        if (!readInteger(userChoice)) {
            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (userChoice) {
            case 1:
                signup();
                break;

            case 2:
                authenticated = login(loggedInEmail);
                break;

            case 3:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }

    // Voting menu
    int menuOption = 0;

    do {
        cout << "\n--- Voting Menu ---\n";
        cout << "1. Vote\n";
        cout << "2. Show Results\n";
        cout << "3. Exit\n";
        cout << "Choose: ";

        if (!readInteger(menuOption)) {
            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (menuOption) {
            case 1:
                vote(loggedInEmail);
                break;

            case 2:
                showResults();
                break;

            case 3:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid option!\n";
        }

    } while (menuOption != 3);

    return 0;
}
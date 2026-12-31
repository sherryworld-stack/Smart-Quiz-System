#include <cctype>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "FileManager.h"
#include "Leaderboard.h"
#include "Question.h"
#include "QuestionBank.h"
#include "QuizEngine.h"
#include "UserManager.h"

using namespace std;

static string trimStr(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static string readNonEmptyLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return "";
        }
        line = trimStr(line);
        if (!line.empty()) {
            return line;
        }
        cout << "Invalid input. Field cannot be empty.\n";
    }
}

static int readIntInRange(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return minVal;
        }
        line = trimStr(line);
        stringstream ss(line);
        int value = 0;
        char extra = '\0';
        if ((ss >> value) && !(ss >> extra) && value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

static char readYesNo(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return 'N';
        }
        line = trimStr(line);
        if (line.size() == 1) {
            char c = static_cast<char>(toupper(static_cast<unsigned char>(line[0])));
            if (c == 'Y' || c == 'N') {
                return c;
            }
        }
        cout << "Invalid input. Enter Y or N.\n";
    }
}

static char readOptionABCD(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return 'A';
        }
        line = trimStr(line);
        if (line.size() == 1) {
            char c = static_cast<char>(toupper(static_cast<unsigned char>(line[0])));
            if (c == 'A' || c == 'B' || c == 'C' || c == 'D') {
                return c;
            }
        }
        cout << "Invalid input. Enter A, B, C, or D.\n";
    }
}

static void runPlayerSession(User* user, QuestionBank& bank,
                             Leaderboard& leaderboard, FileManager& files) {
    bool loggedIn = true;
    while (loggedIn) {
        user->showMenu(); // Polymorphic call
        int choice = readIntInRange("Select option (1-4): ", 1, 4);

        if (choice == 1) {
            vector<string> categories = bank.getCategories();
            if (categories.empty()) {
                cout << "No questions available yet. Contact Admin.\n";
                continue;
            }

            cout << "\nSelect Category:\n";
            cout << "0. All\n";
            for (size_t i = 0; i < categories.size(); i++) {
                cout << (i + 1) << ". " << categories[i] << "\n";
            }
            int catChoice = readIntInRange("Choice: ", 0, static_cast<int>(categories.size()));
            string selectedCat = (catChoice == 0) ? "All" : categories[catChoice - 1];

            cout << "\nSelect Difficulty:\n";
            cout << "0. All\n1. Easy\n2. Medium\n3. Hard\n";
            int diffChoice = readIntInRange("Choice: ", 0, 3);
            string selectedDiff = "All";
            if (diffChoice == 1) selectedDiff = "Easy";
            else if (diffChoice == 2) selectedDiff = "Medium";
            else if (diffChoice == 3) selectedDiff = "Hard";

            vector<Question> selected = bank.getQuestions(selectedCat, selectedDiff);
            if (selected.empty()) {
                cout << "\nNo questions found for " << selectedCat
                     << " / " << selectedDiff << ". Try another filter.\n";
                continue;
            }

            cout << "\nStarting quiz with " << selected.size()
                 << " question(s) [" << selectedCat << " | " << selectedDiff << "]...\n";

            QuizEngine engine;
            engine.loadQuestions(selected);

            time_t startTime = time(nullptr);
            while (engine.hasNextQuestion()) {
                engine.askNextQuestion();
            }
            time_t endTime = time(nullptr);
            double elapsed = difftime(endTime, startTime);

            engine.showResult();
            cout << "Time Taken      : " << static_cast<int>(elapsed) << " second(s)\n";

            leaderboard.addScore(user->getUsername(), engine.getScore(),
                                 selectedCat, selectedDiff);
            files.saveScores(leaderboard);
            cout << "Score saved to leaderboard!\n";

            if (readYesNo("\nReview your answers using Stack (LIFO)? (Y/N): ") == 'Y') {
                engine.reviewAnswers();
            }
        } else if (choice == 2) {
            leaderboard.displayTop10();
        } else if (choice == 3) {
            string target = readNonEmptyLine("Enter player username to search: ");
            leaderboard.searchPlayer(target);
        } else {
            loggedIn = false;
            cout << "Logged out.\n";
        }
    }
}

static void runAdminSession(User* user, QuestionBank& bank,
                            Leaderboard& leaderboard, FileManager& files) {
    bool loggedIn = true;
    while (loggedIn) {
        user->showMenu(); // Polymorphic call
        int choice = readIntInRange("Select option (1-7): ", 1, 7);

        if (choice == 1) {
            bank.displayAll();
        } else if (choice == 2) {
            int id = readIntInRange("Enter unique Question ID (1-9999): ", 1, 9999);
            if (bank.search(id) != nullptr) {
                cout << "Error: Question ID " << id << " already exists in BST.\n";
                continue;
            }
            string cat = readNonEmptyLine("Category (e.g. DSA, OOP, C++): ");
            string diff = readNonEmptyLine("Difficulty (Easy/Medium/Hard): ");
            string text = readNonEmptyLine("Question text: ");
            string opts[4];
            opts[0] = readNonEmptyLine("Option A: ");
            opts[1] = readNonEmptyLine("Option B: ");
            opts[2] = readNonEmptyLine("Option C: ");
            opts[3] = readNonEmptyLine("Option D: ");
            char correct = readOptionABCD("Correct Option (A-D): ");

            if (bank.insert(Question(id, cat, diff, text, opts, correct))) {
                files.saveQuestions(bank);
                cout << "Question added to BST and saved to questions.txt.\n";
            } else {
                cout << "Failed to insert question.\n";
            }
        } else if (choice == 3) {
            int id = readIntInRange("Enter Question ID to delete (1-9999): ", 1, 9999);
            if (bank.remove(id)) {
                files.saveQuestions(bank);
                cout << "Question ID " << id << " deleted from BST and file updated.\n";
            } else {
                cout << "Question ID " << id << " not found.\n";
            }
        } else if (choice == 4) {
            int id = readIntInRange("Enter Question ID to search (1-9999): ", 1, 9999);
            Question* q = bank.search(id);
            if (q == nullptr) {
                cout << "Question ID " << id << " not found.\n";
            } else {
                cout << "\n--- Question Found ---\n";
                q->display();
                cout << "Correct Option: " << q->getCorrectOption() << "\n";
            }
        } else if (choice == 5) {
            leaderboard.displayTop10();
        } else if (choice == 6) {
            string target = readNonEmptyLine("Enter player username to search: ");
            leaderboard.searchPlayer(target);
        } else {
            loggedIn = false;
            cout << "Admin logged out.\n";
        }
    }
}

int main() {
    QuestionBank bank;
    UserManager users;
    Leaderboard leaderboard;
    FileManager files;

    // Load persistent data from pipe-separated files (auto-seeds defaults on first run)
    files.loadQuestions(bank);
    files.loadUsers(users);
    files.loadScores(leaderboard);

    cout << "==============================================\n";
    cout << "       SMART QUIZ SYSTEM (DSA Lab P2)         \n";
    cout << "   SZABIST-ISB | Dept. of Robotics & AI       \n";
    cout << "==============================================\n";
    cout << "Loaded " << bank.size() << " question(s) into BST.\n";
 
   
    bool running = true;
    while (running) {
        cout << "\n=============== MAIN MENU ===============\n";
        cout << "1. Login\n";
        cout << "2. Register New Player\n";
        cout << "3. View Top 10 Leaderboard\n";
        cout << "4. Exit\n";
        cout << "=========================================\n";

        int choice = readIntInRange("Select option (1-4): ", 1, 4);

        if (choice == 1) {
            string username = readNonEmptyLine("Username: ");
            string password = readNonEmptyLine("Password: ");
            User* currentUser = users.login(username, password);
            if (currentUser == nullptr) {
                cout << "Invalid username or password.\n";
                continue;
            }
            if (currentUser->getRole() == "ADMIN") {
                runAdminSession(currentUser, bank, leaderboard, files);
            } else {
                runPlayerSession(currentUser, bank, leaderboard, files);
            }
            delete currentUser;
        } else if (choice == 2) {
            string username = readNonEmptyLine("Choose Username: ");
            string password = readNonEmptyLine("Choose Password: ");
            if (users.registerPlayer(username, password)) {
                files.saveUsers(users);
                cout << "Account created successfully! You can now log in.\n";
            } else {
                cout << "Registration failed: username '" << username << "' already exists.\n";
            }
        } else if (choice == 3) {
            leaderboard.displayTop10();
        } else {
            files.saveQuestions(bank);
            files.saveUsers(users);
            files.saveScores(leaderboard);
            running = false;
            cout << "All data saved. Goodbye!\n";
        }
    }

    return 0;
}

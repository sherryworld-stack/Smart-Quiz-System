#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Leaderboard.h"
#include "Question.h"
#include "QuestionBank.h"
#include "UserManager.h"

using namespace std;

// Pipe-separated (|) file persistence for questions, users, and scores
class FileManager {
private:
    string questionsFile;
    string usersFile;
    string scoresFile;

    static string sanitize(const string& input) {
        string out = input;
        for (size_t i = 0; i < out.size(); i++) {
            if (out[i] == '|') {
                out[i] = '/';
            }
            if (out[i] == '\r' || out[i] == '\n') {
                out[i] = ' ';
            }
        }
        return out;
    }

    static vector<string> split(const string& line, char delimiter) {
        vector<string> parts;
        string token;
        stringstream ss(line);
        while (getline(ss, token, delimiter)) {
            if (!token.empty() && token.back() == '\r') {
                token.pop_back();
            }
            parts.push_back(token);
        }
        return parts;
    }

    static void seedDefaultQuestions(QuestionBank& bank) {
        string q1[4] = {"FIFO", "LIFO", "Random", "Sorted"};
        string q2[4] = {"Stack", "Queue", "BST", "Graph"};
        string q3[4] = {"O(1)", "O(n)", "O(log n)", "O(n^2)"};
        string q4[4] = {"Preorder", "Inorder", "Postorder", "Level-order"};
        string q5[4] = {"Hash Table", "Linked List", "Stack", "Queue"};
        string q6[4] = {"Min-Heap", "Max-Heap", "Queue", "Array"};

        string q7[4] = {"Encapsulation", "Compilation", "Recursion", "Iteration"};
        string q8[4] = {"Single class only", "Multiple files only", "Base & Derived classes", "Pointers only"};
        string q9[4] = {"virtual", "static", "const", "inline"};
        string q10[4] = {"Hiding details", "Repeating code", "Sorting arrays", "Looping faster"};

        string q11[4] = {"std::vector", "std::pair", "std::string", "std::tuple"};
        string q12[4] = {"<iostream>", "<vector>", "<cctype>", "<fstream>"};
        string q13[4] = {";", ":", ".", ","};
        string q14[4] = {"g++ -std=c++11", "g++ -no-cpp", "g++ -only-c", "g++ -old"};
        string q15[4] = {"Destructor", "Getter", "Setter", "Macro"};

        // Balanced IDs for a cleaner BST shape
        bank.insert(Question(8,  "OOP", "Easy",   "What does inheritance connect?", q8, 'C'));
        bank.insert(Question(4,  "DSA", "Medium", "Which BST traversal outputs sorted order?", q4, 'B'));
        bank.insert(Question(12, "C++", "Easy",   "Which header provides file streams?", q12, 'D'));
        bank.insert(Question(2,  "DSA", "Easy",   "Which structure follows FIFO order?", q2, 'B'));
        bank.insert(Question(6,  "DSA", "Hard",   "Which heap keeps the highest score at root?", q6, 'B'));
        bank.insert(Question(10, "OOP", "Medium", "What is abstraction in OOP?", q10, 'A'));
        bank.insert(Question(14, "C++", "Medium", "Which flag enables C++11 in g++?", q14, 'A'));
        bank.insert(Question(1,  "DSA", "Easy",   "Which order does a Stack follow?", q1, 'B'));
        bank.insert(Question(3,  "DSA", "Medium", "What is the time complexity of Binary Search?", q3, 'C'));
        bank.insert(Question(5,  "DSA", "Hard",   "Which structure gives O(1) average lookup?", q5, 'A'));
        bank.insert(Question(7,  "OOP", "Easy",   "Binding data and functions together is called?", q7, 'A'));
        bank.insert(Question(9,  "OOP", "Hard",   "Which keyword enables runtime polymorphism?", q9, 'A'));
        bank.insert(Question(11, "C++", "Easy",   "Which STL container is a dynamic array?", q11, 'A'));
        bank.insert(Question(13, "C++", "Easy",   "What terminates a class definition in C++?", q13, 'A'));
        bank.insert(Question(15, "C++", "Hard",   "What frees heap memory when an object dies?", q15, 'A'));
    }

public:
    FileManager(const string& qFile = "questions.txt",
                const string& uFile = "users.txt",
                const string& sFile = "scores.txt")
        : questionsFile(qFile), usersFile(uFile), scoresFile(sFile) {}

    void loadQuestions(QuestionBank& bank) const {
        ifstream in(questionsFile.c_str());
        if (!in.is_open()) {
            seedDefaultQuestions(bank);
            saveQuestions(bank);
            return;
        }

        string line;
        int loaded = 0;
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, '|');
            if (parts.size() != 9) continue;

            int id = 0;
            stringstream idStream(parts[0]);
            if (!(idStream >> id)) continue;

            string opts[4] = {parts[4], parts[5], parts[6], parts[7]};
            char correct = parts[8].empty()
                ? 'A'
                : static_cast<char>(toupper(static_cast<unsigned char>(parts[8][0])));

            if (bank.insert(Question(id, parts[1], parts[2], parts[3], opts, correct))) {
                loaded++;
            }
        }
        in.close();

        if (loaded == 0) {
            seedDefaultQuestions(bank);
            saveQuestions(bank);
        }
    }

    void saveQuestions(const QuestionBank& bank) const {
        ofstream out(questionsFile.c_str());
        if (!out.is_open()) {
            cout << "Warning: Could not save " << questionsFile << ".\n";
            return;
        }
        vector<Question> all = bank.getAllQuestions();
        for (size_t i = 0; i < all.size(); i++) {
            out << all[i].getId() << "|"
                << sanitize(all[i].getCategory()) << "|"
                << sanitize(all[i].getDifficulty()) << "|"
                << sanitize(all[i].getText()) << "|"
                << sanitize(all[i].getOption(0)) << "|"
                << sanitize(all[i].getOption(1)) << "|"
                << sanitize(all[i].getOption(2)) << "|"
                << sanitize(all[i].getOption(3)) << "|"
                << all[i].getCorrectOption() << "\n";
        }
        out.close();
    }

    void loadUsers(UserManager& users) const {
        ifstream in(usersFile.c_str());
        if (!in.is_open()) {
            users.loadUser("admin", "admin123", "ADMIN");
            users.loadUser("manan", "1234", "PLAYER");
            saveUsers(users);
            return;
        }

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, '|');
            if (parts.size() != 3) continue;
            users.loadUser(parts[0], parts[1], parts[2]);
        }
        in.close();

        // Ensure default admin always exists
        if (!users.userExists("admin")) {
            users.loadUser("admin", "admin123", "ADMIN");
            saveUsers(users);
        }
    }

    void saveUsers(const UserManager& users) const {
        ofstream out(usersFile.c_str());
        if (!out.is_open()) {
            cout << "Warning: Could not save " << usersFile << ".\n";
            return;
        }
        vector<UserRecord> all = users.getAllUsers();
        for (size_t i = 0; i < all.size(); i++) {
            out << sanitize(all[i].username) << "|"
                << sanitize(all[i].password) << "|"
                << all[i].role << "\n";
        }
        out.close();
    }

    void loadScores(Leaderboard& leaderboard) const {
        ifstream in(scoresFile.c_str());
        if (!in.is_open()) return;

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, '|');
            if (parts.size() != 4) continue;

            int score = 0;
            stringstream scoreStream(parts[1]);
            if (!(scoreStream >> score)) continue;
            leaderboard.addScore(parts[0], score, parts[2], parts[3]);
        }
        in.close();
    }

    void saveScores(const Leaderboard& leaderboard) const {
        ofstream out(scoresFile.c_str());
        if (!out.is_open()) {
            cout << "Warning: Could not save " << scoresFile << ".\n";
            return;
        }
        const vector<ScoreEntry>& all = leaderboard.getAllScores();
        for (size_t i = 0; i < all.size(); i++) {
            out << sanitize(all[i].username) << "|"
                << all[i].score << "|"
                << sanitize(all[i].category) << "|"
                << sanitize(all[i].difficulty) << "\n";
        }
        out.close();
    }
};

#endif

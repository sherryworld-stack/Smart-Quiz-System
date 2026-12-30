#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <ctime>

using namespace std;

struct Question {
    string text;
    vector<string> options;
    char correctAnswer;
};

const string QUESTIONS_FILE = "questions.txt";
const string RESULTS_FILE = "results.txt";

vector<string> splitLine(const string& line, char delimiter) {
    vector<string> parts;
    string part;
    stringstream stream(line);

    while (getline(stream, part, delimiter)) {
        parts.push_back(part);
    }
    return parts;
}

vector<Question> loadQuestions() {
    vector<Question> questions;
    ifstream file(QUESTIONS_FILE);

    if (!file.is_open()) {
        cout << "\nError: Could not open " << QUESTIONS_FILE << ".\n";
        cout << "Make sure it is in the same folder as the program.\n";
        return questions;
    }

    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;

        if (line.empty() || line[0] == '#') {
            continue;
        }

        vector<string> parts = splitLine(line, '|');
        if (parts.size() != 6 || parts[5].empty()) {
            cout << "Skipping invalid question at line " << lineNumber << ".\n";
            continue;
        }

        char answer = parts[5][0];
        if (answer >= 'a' && answer <= 'z') {
            answer = static_cast<char>(answer - 'a' + 'A');
        }

        if (answer < 'A' || answer > 'D') {
            cout << "Skipping question with invalid answer at line "
                 << lineNumber << ".\n";
            continue;
        }

        Question q;
        q.text = parts[0];
        q.options = {parts[1], parts[2], parts[3], parts[4]};
        q.correctAnswer = answer;
        questions.push_back(q);
    }

    file.close();
    return questions;
}

string getTimestamp() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    if (localTime == nullptr) {
        return "Unknown time";
    }

    stringstream output;
    output << put_time(localTime, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

string cleanName(string name) {
    for (char& ch : name) {
        if (ch == '|') {
            ch = ' ';
        }
    }
    return name;
}

void saveResult(const string& studentName, int score, int total) {
    ofstream file(RESULTS_FILE, ios::app);

    if (!file.is_open()) {
        cout << "\nWarning: Could not save the result to "
             << RESULTS_FILE << ".\n";
        return;
    }

    file << getTimestamp() << " | "
         << cleanName(studentName) << " | "
         << score << "/" << total << '\n';

    file.close();
    cout << "Your result has been saved in " << RESULTS_FILE << ".\n";
}

void startQuiz() {
    vector<Question> questions = loadQuestions();

    if (questions.empty()) {
        cout << "\nNo valid questions found. Add questions to "
             << QUESTIONS_FILE << " first.\n";
        return;
    }

    string studentName;
    cout << "\nEnter your name: ";
    getline(cin, studentName);

    if (studentName.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Name cannot be empty. Quiz cancelled.\n";
        return;
    }

    int score = 0;
    cout << "\n========================================\n";
    cout << "             QUIZ STARTED\n";
    cout << "========================================\n";

    for (size_t i = 0; i < questions.size(); ++i) {
        cout << "\nQuestion " << (i + 1) << " of " << questions.size() << '\n';
        cout << questions[i].text << "\n";

        for (size_t j = 0; j < questions[i].options.size(); ++j) {
            cout << static_cast<char>('A' + j) << ". "
                 << questions[i].options[j] << '\n';
        }

        char choice;
        while (true) {
            cout << "Your answer (A/B/C/D): ";
            string input;
            getline(cin, input);

            if (input.size() == 1) {
                choice = input[0];
                if (choice >= 'a' && choice <= 'z') {
                    choice = static_cast<char>(choice - 'a' + 'A');
                }
                if (choice >= 'A' && choice <= 'D') {
                    break;
                }
            }
            cout << "Invalid choice. Please enter A, B, C, or D.\n";
        }

        if (choice == questions[i].correctAnswer) {
            cout << "Correct!\n";
            ++score;
        } else {
            cout << "Incorrect.\n";
        }
    }

    double percentage = 100.0 * score / questions.size();

    cout << "\n========================================\n";
    cout << "               QUIZ RESULT\n";
    cout << "========================================\n";
    cout << "Student: " << studentName << '\n';
    cout << "Score: " << score << " / " << questions.size() << '\n';
    cout << fixed << setprecision(1);
    cout << "Percentage: " << percentage << "%\n";
    saveResult(studentName, score, static_cast<int>(questions.size()));
}

void viewResults() {
    ifstream file(RESULTS_FILE);

    cout << "\n========================================\n";
    cout << "              SAVED RESULTS\n";
    cout << "========================================\n";

    if (!file.is_open()) {
        cout << "No results file found yet. Complete a quiz first.\n";
        return;
    }

    string line;
    bool hasResults = false;

    while (getline(file, line)) {
        if (!line.empty()) {
            cout << line << '\n';
            hasResults = true;
        }
    }

    if (!hasResults) {
        cout << "No results saved yet.\n";
    }

    file.close();
}

int main() {
    while (true) {
        cout << "\n========================================\n";
        cout << "          SMART QUIZ SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Start Quiz\n";
        cout << "2. View Saved Results\n";
        cout << "3. Exit\n";
        cout << "Choose an option (1-3): ";

        string input;
        getline(cin, input);

        if (input == "1") {
            startQuiz();
        } else if (input == "2") {
            viewResults();
        } else if (input == "3") {
            cout << "Thank you for using Smart Quiz System!\n";
            break;
        } else {
            cout << "Invalid menu option. Please choose 1, 2, or 3.\n";
        }
    }

    return 0;
}

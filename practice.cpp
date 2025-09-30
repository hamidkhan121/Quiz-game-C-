#include <iostream>
#include <string>
#include <vector>
using namespace std;

// --------------Question Class---------------
class Question {
private:
    string text;
    vector<string> option;
    int corOption;

public:
    Question(string qText, vector<string> qOptions, int correct)
        : text(qText), option(qOptions), corOption(correct) {}

    void displayQuestion() {
        cout << text << endl;
        for (int i = 0; i < option.size(); i++) {
            cout << i + 1 << ". " << option[i] << endl;
        }
    }

    bool checkAnswer(int answer) {
        return (answer - 1 == corOption);
    }
};

//------------ Base Class: User-------------
class User {
protected:
    string name;
public:
    User(string uName) : name(uName) {}
    virtual void showRole() {
        cout << "User: " << name << endl;
    }
    string getName() {
        return name;
    }
};

//-------------Derived Class: Player--------
class Player : public User {
private:
    int score;
public:
    Player(string pName) : User(pName), score(0) {}

    void increaseScore() {
        score++;
    }

    int getScore() {
        return score;
    }

    void showRole() override {
        cout << "Player: " << name << endl;
    }
};

//---------Quiz Class
class Quiz {
private:
    vector<Question> question;

public:
    void addQuestion(Question q) {
        question.push_back(q);
    }

    void startQuiz(Player &p) {
        cout << "Starting Quiz for: " << p.getName() << "..." << endl;
        for (int i = 0; i < question.size(); i++) {
            cout << "Question " << i + 1 << ":" << endl;
            question[i].displayQuestion();

            int answer;
            cout << "Enter the answer: ";
            cin >> answer;

            if (question[i].checkAnswer(answer)) {
                cout << "Correct!" << endl;
                p.increaseScore();
            } else {
                cout << "Wrong!" << endl;
            }
        }
    }

    void showResult(Player &p) {
        cout << "===== Quiz Result =====" << endl;
        cout << "Player: " << p.getName() << endl;
        cout << "Final Score: " << p.getScore() << "/" << question.size() << endl;
    }
};

// ---------------- Main ----------------
int main() {
    cout << "=====Welcome to the Quiz=====" << endl;
    string playName;
    cout << "Enter your Name: ";
    getline(cin, playName);

    Player player(playName);
    Quiz quiz;

    // Add sample Questions
    quiz.addQuestion(Question("What is the capital of Pakistan?",
                              {"Karachi", "Islamabad", "Lahore", "Peshawar"}, 1));
    quiz.addQuestion(Question("Which data type stores decimals in C++?",
                              {"int", "float", "char", "bool"}, 1));
    quiz.addQuestion(Question("Which OOP principle is 'inheritance'?",
                              {"Encapsulation", "Polymorphism", "Reusability", "Abstraction"}, 2));

    // Run quiz
    quiz.startQuiz(player);
    quiz.showResult(player);

    return 0;
}

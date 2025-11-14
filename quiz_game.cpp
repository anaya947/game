#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <limits>
#include <filesystem>
using namespace std;

struct Question {
    string question;
    vector<string> options;
    char correctAnswer;
    string category;
};

struct UserProgress {
    string username;
    map<string, int> categoryProgress;
    int totalScore;
    int highestScore;
    
    // Constructor to initialize with default values
    UserProgress() : totalScore(0), highestScore(0) {}
};

class QuizGame {
private:
    vector<Question> questions;
    UserProgress currentUser;
    string progressFile;

    const map<string, string> questionFiles = {
        {"Programming", "PROGRAMMING_questions.txt"},
        {"History", "HISTORY_questions.txt"},
        {"Math", "MATH_questions.txt"},
        {"General", "GENERAL_KNOWLEDGE_questions.txt"}
    };

    const map<string, string> optionsFiles = {
        {"Programming", "PROGRAMMING_options.txt"},
        {"History", "HISTORY_options.txt"},
        {"Math", "MATH_options.txt"},
        {"General", "GENERAL_KNOWLEDGE_options.txt"}
    };

    const map<string, string> answersFiles = {
        {"Programming", "PROGRAMMING_answers.txt"},
        {"History", "HISTORY_answers.txt"},
        {"Math", "MATH_answers.txt"},
        {"General", "GENERAL_KNOWLEDGE_answers.txt"}
    };

    string trim(const string& str) {
        size_t start = str.find_first_not_of(" \t\n\r");
        size_t end = str.find_last_not_of(" \t\n\r");
        return (start == string::npos) ? "" : str.substr(start, end - start + 1);
    }

    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    char findCorrectAnswerLetter(const vector<string>& options, const string& correctAnswer) {
        string trimmedCorrect = trim(correctAnswer);
        for (size_t i = 0; i < options.size(); ++i) {
            if (trim(options[i]) == trimmedCorrect) {
                return 'A' + i;
            }
        }
        return 'A';
    }

    bool fileExists(const string& filename) {
        ifstream file(filename);
        return file.good();
    }

    bool isProgressFileValid(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        string username;
        int totalScore, highestScore;
        if (!(file >> username >> totalScore >> highestScore)) {
            return false;
        }
        
        return !username.empty();
    }

    bool loadCategoryQuestions(const string& category) {
        string qFile = questionFiles.at(category);
        string oFile = optionsFiles.at(category);
        string aFile = answersFiles.at(category);

        ifstream qStream(qFile), oStream(oFile), aStream(aFile);
        
        if (!qStream.is_open() || !oStream.is_open() || !aStream.is_open()) {
            cout << "❌ Error loading files for " << category << " category!\n";
            return false;
        }

        string qLine, oLine, aLine;
        int loadedCount = 0;

        while (getline(qStream, qLine) && getline(oStream, oLine) && getline(aStream, aLine)) {
            Question q;
            q.category = category;
            q.question = trim(qLine);

            stringstream ss(oLine);
            string option;
            while (getline(ss, option, '|')) {
                q.options.push_back(trim(option));
            }

            q.correctAnswer = findCorrectAnswerLetter(q.options, aLine);
            questions.push_back(q);
            loadedCount++;
        }

        cout << "✅ Loaded " << loadedCount << " questions for " << category << "\n";
        return true;
    }

    vector<Question> getCategoryQuestions(const string& category) const {
        vector<Question> categoryQuestions;
        for (const auto& q : questions) {
            if (q.category == category) {
                categoryQuestions.push_back(q);
            }
        }
        return categoryQuestions;
    }

public:
    QuizGame() {
        loadAllQuestions();
    }

    void loadAllQuestions() {
        questions.clear();
        int totalLoaded = 0;

        for (const auto& pair : questionFiles) {
            if (loadCategoryQuestions(pair.first)) {
                totalLoaded += getCategoryQuestions(pair.first).size();
            }
        }

        cout << "\n🎯 Total questions loaded: " << totalLoaded << "\n\n";
    }

    void setProgressFile(const string& username) {
        progressFile = username + "_progress.txt";
    }

    bool loadUserProgress() {
        if (!fileExists(progressFile) || !isProgressFileValid(progressFile)) {
            return false;
        }

        ifstream file(progressFile);
        if (!file.is_open()) {
            return false;
        }

        file >> currentUser.username >> currentUser.totalScore >> currentUser.highestScore;
        currentUser.categoryProgress.clear();

        string category;
        int progress;
        while (file >> category >> progress) {
            currentUser.categoryProgress[category] = progress;
        }
        
        file.close();
        return true;
    }

    void saveUserProgress() {
        ofstream file(progressFile);
        if (file.is_open()) {
            file << currentUser.username << "\n"
                 << currentUser.totalScore << "\n" 
                 << currentUser.highestScore << "\n";
            
            for (const auto& pair : currentUser.categoryProgress) {
                file << pair.first << " " << pair.second << "\n";
            }
            file.close();
        }
    }

    void initializeNewUser(const string& username) {
        currentUser.username = username;
        currentUser.totalScore = 0;
        currentUser.highestScore = 0;
        currentUser.categoryProgress.clear();
        for(const auto& pair : questionFiles) {
            currentUser.categoryProgress[pair.first] = 0;
        }
    }

    void displayMenu() {
        cout << "\n" << string(40, '=') << "\n";
        cout << "           QUIZ GAME MENU\n";
        cout << string(40, '=') << "\n";
        cout << "1. Start New Game\n";
        cout << "2. Continue Game\n";
        cout << "3. View Highest Score\n";
        cout << "4. View Progress\n";
        cout << "5. Exit\n";
        cout << string(40, '=') << "\n";
        cout << "Enter choice (1-5): ";
    }

    void displayCategories() {
        cout << "\n" << string(35, '=') << "\n";
        cout << "      SELECT CATEGORY\n";
        cout << string(35, '=') << "\n";
        cout << "1. Programming\n";
        cout << "2. History\n";
        cout << "3. Mathematics\n";
        cout << "4. General Knowledge\n";
        cout << "5. Main Menu\n";
        cout << string(35, '=') << "\n";
        cout << "Enter choice (1-5): ";
    }

    string getCategoryName(int choice) {
        switch(choice) {
            case 1: return "Programming";
            case 2: return "History";
            case 3: return "Math";
            case 4: return "General";
            default: return "";
        }
    }

    void startNewGame() {
        cout << "\nEnter username: ";
        string username;
        cin >> username;
        
        setProgressFile(username);
        initializeNewUser(username);
        
        cout << "\n🎉 Welcome, " << currentUser.username << "!\n";
        cout << "💡 Press 'q' anytime to save & exit\n";
        playGame();
    }

    void continueGame() {
        cout << "\nEnter username: ";
        string username;
        cin >> username;
        
        setProgressFile(username);
        
        if (!loadUserProgress()) {
            cout << "\n❌ No saved game found for username: " << username << "\n";
            cout << "Starting new game instead...\n";
            initializeNewUser(username);
            playGame();
        } else {
            cout << "\n👋 Welcome back, " << currentUser.username << "!\n";
            cout << "📊 Current score: " << currentUser.totalScore << "\n";
            cout << "💡 Press 'q' anytime to save & exit\n";
            playGame();
        }
    }

    void playGame() {
        int choice;
        do {
            displayCategories();
            if (!(cin >> choice)) {
                clearInputBuffer();
                cout << "❌ Invalid input! Please enter a number.\n";
                continue;
            }

            if(choice >= 1 && choice <= 4) {
                playCategory(getCategoryName(choice));
            } else if(choice != 5) {
                cout << "❌ Invalid choice! Try again.\n";
            }
        } while(choice != 5);
        
        saveUserProgress();
    }

    void playCategory(const string& category) {
        vector<Question> categoryQuestions = getCategoryQuestions(category);
        if(categoryQuestions.empty()) {
            cout << "\n❌ No questions available for " << category << "!\n";
            return;
        }

        int& currentProgress = currentUser.categoryProgress[category];
        if(currentProgress >= (int)categoryQuestions.size()) {
            cout << "\n🎉 Completed all " << category << " questions!\n";
            return;
        }

        cout << "\n🚀 Starting " << category << " quiz...\n";
        cout << "📈 Progress: " << currentProgress << "/" << categoryQuestions.size() << "\n\n";

        int questionsToPlay = min(3, (int)categoryQuestions.size() - currentProgress);

        for(int i = 0; i < questionsToPlay; ++i) {
            const Question& q = categoryQuestions[currentProgress + i];
            if (!askQuestion(q, i + 1)) {
                return;
            }
            currentProgress++;
            saveUserProgress();
        }

        cout << "✅ Progress updated: " << currentProgress << "/" << categoryQuestions.size() << "\n";
    }

    bool askQuestion(const Question& q, int questionNum) {
        displayQuestion(q, questionNum);

        while (true) {
            cout << "Your answer (A/B/C/D) or 'q' to exit: ";
            char answer;
            cin >> answer;
            answer = toupper(answer);

            if (answer == 'Q') {
                cout << "💾 Saving progress...\n";
                return false;
            }

            if (answer >= 'A' && answer <= 'D') {
                if(answer == q.correctAnswer) {
                    cout << "✅ Correct! +10 points\n";
                    currentUser.totalScore += 10;
                    currentUser.highestScore = max(currentUser.highestScore, currentUser.totalScore);
                } else {
                    cout << "❌ Wrong! Correct answer: " << q.correctAnswer << "\n";
                }
                cout << "📊 Score: " << currentUser.totalScore << " | Best: " << currentUser.highestScore << "\n\n";
                return true;
            } else {
                cout << "❌ Invalid input! Please enter A, B, C, D, or Q.\n";
                clearInputBuffer();
            }
        }
    }

    void displayQuestion(const Question& q, int number) const {
        cout << "Question " << number << ": " << q.question << "\n";
        for(size_t i = 0; i < q.options.size(); ++i) {
            cout << "  " << char('A' + i) << ") " << q.options[i] << "\n";
        }
    }

    void viewHighestScore() {
        cout << "\nEnter username: ";
        string username;
        cin >> username;
        
        setProgressFile(username);
        
        if (!loadUserProgress()) {
            cout << "❌ No game data found for username: " << username << "\n";
        } else {
            cout << "\n" << string(35, '=') << "\n";
            cout << "      HIGHEST SCORE\n";
            cout << string(35, '=') << "\n";
            cout << "Player: " << currentUser.username << "\n";
            cout << "Highest Score: " << currentUser.highestScore << "\n";
            cout << string(35, '=') << "\n";
        }
    }

    void viewCategoryProgress() {
        cout << "\nEnter username: ";
        string username;
        cin >> username;
        
        setProgressFile(username);
        
        if (!loadUserProgress()) {
            cout << "❌ No game data found for username: " << username << "\n";
            return;
        }

        cout << "\n" << string(35, '=') << "\n";
        cout << "      PROGRESS REPORT\n";
        cout << string(35, '=') << "\n";
        cout << "Player: " << currentUser.username << "\n";
        cout << "Total Score: " << currentUser.totalScore << "\n";
        cout << "Highest Score: " << currentUser.highestScore << "\n\n";

        for(const auto& pair : questionFiles) {
            string category = pair.first;
            int progress = currentUser.categoryProgress[category];
            int total = getCategoryQuestions(category).size();
            cout << "📚 " << category << ": " << progress << "/" << total << " completed\n";
        }
        cout << string(35, '=') << "\n";
    }

    void run() {
        int choice;
        do {
            displayMenu();
            if (!(cin >> choice)) {
                clearInputBuffer();
                cout << "❌ Invalid input! Please enter a number.\n";
                continue;
            }

            switch(choice) {
                case 1: 
                    startNewGame(); 
                    break;
                case 2: 
                    continueGame(); 
                    break;
                case 3: 
                    viewHighestScore(); 
                    break;
                case 4: 
                    viewCategoryProgress(); 
                    break;
                case 5: 
                    cout << "\n👋 Thank you for playing!\n"; 
                    break;
                default: 
                    cout << "❌ Invalid choice! Try again.\n";
            }
        } while(choice != 5);
    }
};

int main() {
    cout << string(50, '=') << "\n";
    cout << "          WELCOME TO QUIZ GAME\n";
    cout << string(50, '=') << "\n";

    QuizGame game;
    game.run();
    return 0;
}
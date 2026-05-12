#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// ================= DATA MODELS =================

struct User {
    string name;
    string password;
    string studentID;
    int credits = 0;
};

struct Task {
    string title;
    string description;
    string owner;
    string worker;
    int reward = 0;
    bool isTaken = false;
    bool isCompleted = false;
};

// ================= GLOBAL STORAGE =================

vector<User> users;
vector<Task> tasks;
int currentUser = -1;

// ================= UTILITY =================

void header(const string &title) {
    cout << "\n=================================\n";
    cout << title << "\n";
    cout << "=================================\n";
}

int findUser(const string &name) {
    for (int i = 0; i < users.size(); i++)
        if (users[i].name == name) return i;
    return -1;
}

// ================= FILE SYSTEM (SAFE) =================

void saveUsers() {
    ofstream f("users.txt");
    for (auto &u : users)
        f << u.name << " " << u.password << " "
          << u.studentID << " " << u.credits << "\n";
}

void loadUsers() {
    ifstream f("users.txt");
    if (!f.is_open()) return;

    User u;
    while (f >> u.name >> u.password >> u.studentID >> u.credits)
        users.push_back(u);
}

void saveTasks() {
    ofstream f("tasks.txt");

    for (auto &t : tasks) {
        f << t.title << "|"
          << t.description << "|"
          << t.owner << "|"
          << t.worker << "|"
          << t.reward << "|"
          << t.isTaken << "|"
          << t.isCompleted << "\n";
    }
}

void loadTasks() {
    ifstream f("tasks.txt");
    if (!f.is_open()) return;

    string line;
    while (getline(f, line)) {
        stringstream ss(line);
        Task t;
        string temp;

        if (!getline(ss, t.title, '|')) continue;
        if (!getline(ss, t.description, '|')) continue;
        if (!getline(ss, t.owner, '|')) continue;
        if (!getline(ss, t.worker, '|')) continue;

        getline(ss, temp, '|');
        t.reward = stoi(temp);

        getline(ss, temp, '|');
        t.isTaken = stoi(temp);

        getline(ss, temp, '|');
        t.isCompleted = stoi(temp);

        tasks.push_back(t);
    }
}

// ================= AUTH =================

void registerUser() {
    header("REGISTER");

    User u;

    cout << "Username: ";
    cin >> u.name;

    if (findUser(u.name) != -1) {
        cout << "User already exists!\n";
        return;
    }

    cout << "Password: ";
    cin >> u.password;

    cout << "Student ID: ";
    cin >> u.studentID;

    users.push_back(u);
    saveUsers();

    cout << "Registration successful!\n";
}

bool login() {
    header("LOGIN");

    string n, p;

    cout << "Username: ";
    cin >> n;

    cout << "Password: ";
    cin >> p;

    for (int i = 0; i < users.size(); i++) {
        if (users[i].name == n && users[i].password == p) {
            currentUser = i;
            cout << "Login successful!\n";
            return true;
        }
    }

    cout << "Invalid credentials!\n";
    return false;
}

// ================= TASK SYSTEM =================

void postTask() {
    header("POST TASK");

    Task t;

    cin.ignore();

    cout << "Title: ";
    getline(cin, t.title);

    cout << "Description: ";
    getline(cin, t.description);

    cout << "Reward: ";
    cin >> t.reward;

    if (t.reward <= 0) {
        cout << "Invalid reward!\n";
        return;
    }

    t.owner = users[currentUser].name;

    tasks.push_back(t);
    saveTasks();

    cout << "Task posted successfully!\n";
}

void viewTasks() {
    header("AVAILABLE TASKS");

    if (tasks.empty()) {
        cout << "No tasks available.\n";
        return;
    }

    for (int i = 0; i < tasks.size(); i++) {
        if (!tasks[i].isTaken) {
            cout << "\nID: " << i;
            cout << "\nTitle: " << tasks[i].title;
            cout << "\nDescription: " << tasks[i].description;
            cout << "\nReward: " << tasks[i].reward;
            cout << "\n----------------------";
        }
    }
}

void acceptTask() {
    viewTasks();

    int id;
    cout << "\nEnter task ID: ";
    cin >> id;

    if (id < 0 || id >= tasks.size() || tasks[id].isTaken) {
        cout << "Invalid task!\n";
        return;
    }

    tasks[id].worker = users[currentUser].name;
    tasks[id].isTaken = true;

    saveTasks();

    cout << "Task accepted!\n";
}

void completeTask() {
    header("YOUR TASKS");

    bool found = false;

    for (int i = 0; i < tasks.size(); i++) {
        if (tasks[i].worker == users[currentUser].name &&
            tasks[i].isTaken &&
            !tasks[i].isCompleted) {

            cout << "ID: " << i << " | " << tasks[i].title << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No active tasks.\n";
        return;
    }

    int id;
    cout << "Enter task ID: ";
    cin >> id;

    if (id >= 0 && id < tasks.size()) {
        if (tasks[id].worker == users[currentUser].name &&
            !tasks[id].isCompleted) {

            tasks[id].isCompleted = true;
            users[currentUser].credits += tasks[id].reward;

            saveUsers();
            saveTasks();

            cout << "Task completed! +" << tasks[id].reward << " credits\n";
        }
    }
}

// ================= RANKING =================

void showRanking() {
    header("RANKING");

    vector<User> sorted = users;

    sort(sorted.begin(), sorted.end(),
         [](User a, User b) {
             return a.credits > b.credits;
         });

    for (int i = 0; i < sorted.size(); i++) {
        cout << i + 1 << ". " << sorted[i].name
             << " | " << sorted[i].credits << "\n";
    }
}

// ================= MENU =================

void menu() {
    int c;

    do {
        header("DASHBOARD");

        cout << "1. Post Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Accept Task\n";
        cout << "4. Complete Task\n";
        cout << "5. Ranking\n";
        cout << "6. Logout\n";
        cout << "Choice: ";

        cin >> c;

        switch (c) {
            case 1: postTask(); break;
            case 2: viewTasks(); break;
            case 3: acceptTask(); break;
            case 4: completeTask(); break;
            case 5: showRanking(); break;
            case 6: cout << "Logging out...\n"; break;
        }

    } while (c != 6);
}

// ================= MAIN =================

int main() {
    loadUsers();
    loadTasks();

    int choice;

    do {
        header("STUDENT TASK EXCHANGE SYSTEM");

        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        switch (choice) {
            case 1: registerUser(); break;
            case 2:
                if (login()) menu();
                break;
            case 3:
                saveUsers();
                saveTasks();
                cout << "System closed.\n";
                break;
        }

    } while (choice != 3);

    return 0;
}
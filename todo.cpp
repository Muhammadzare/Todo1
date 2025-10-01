#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

class Task {
private:
    int id;
    string title;
    string description;
    string deadline;
    bool isDone;

public:
    Task(int id_, string title_, string description_, string deadline_, bool isdone_ = false)
        : id(id_), title(title_), description(description_), deadline(deadline_), isDone(isdone_) {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getDescription() const { return description; }
    string getDeadline() const { return deadline; }
    bool getIsDone() const { return isDone; }

    void setTitle(string title_) { title = title_; }
    void setDescription(string description_) { description = description_; }
    void setDeadline(string deadline_) { deadline = deadline_; }
    void markAsDone() { isDone = true; }

    string serialize() const {
        return to_string(id) + "|" + title + "|" + description + "|" + deadline + "|" + (isDone ? "1" : "0");
    }

    static Task deserialize(string line) {
        size_t pos = 0;
        vector<string> parts;
        while ((pos = line.find('|')) != string::npos) {
            parts.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        parts.push_back(line);

        return Task(stoi(parts[0]), parts[1], parts[2], parts[3], parts[4] == "1");
    }

    void display() const {
        cout << setw(3) << id << " | "
             << setw(15) << title << " | "
             << setw(20) << description << " | "
             << setw(10) << deadline << " | "
             << (isDone ? "Done" : "Pending") << endl;
    }
};

class ToDoList {
private:
    vector<Task> tasks;
    int nextId;

public:
    ToDoList() : nextId(1) {}

    void addTask() {
        string title, description, deadline;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter title: "; getline(cin, title);
        cout << "Enter description: "; getline(cin, description);
        cout << "Enter deadline (YYYY-MM-DD): "; getline(cin, deadline);
        tasks.push_back(Task(nextId++, title, description, deadline));
        cout << "Task added successfully.\n";
    }

    void viewTasks(bool onlyDone = false, bool onlyPending = false) {
        cout << " ID | Title           | Description         | Deadline   | Status\n";
        cout << "-----------------------------------------------------------------\n";
        for (const auto &t : tasks) {
            if (onlyDone && !t.getIsDone()) continue;
            if (onlyPending && t.getIsDone()) continue;
            t.display();
        }
    }

    void markTaskAsDone() {
        int id;
        cout << "Enter task ID to mark as done: ";
        cin >> id;
        for (auto &t : tasks) {
            if (t.getId() == id) {
                t.markAsDone();
                cout << "Task marked as done.\n";
                return;
            }
        }
        cout << "Task not found.\n";
    }

    void deleteTask() {
        int id;
        cout << "Enter task ID to delete: ";
        cin >> id;
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->getId() == id) {
                tasks.erase(it);
                cout << "Task deleted.\n";
                return;
            }
        }
        cout << "Task not found.\n";
    }

    void editTask() {
        int id;
        cout << "Enter task ID to edit: ";
        cin >> id;
        for (auto &t : tasks) {
            if (t.getId() == id) {
                string title, description, deadline;
                cin.ignore();
                cout << "Enter new title: "; getline(cin, title);
                cout << "Enter new description: "; getline(cin, description);
                cout << "Enter new deadline: "; getline(cin, deadline);
                t.setTitle(title);
                t.setDescription(description);
                t.setDeadline(deadline);
                cout << "Task updated.\n";
                return;
            }
        }
        cout << "Task not found.\n";
    }

    void searchTasks() {
        string keyword;
        cin.ignore();
        cout << "Enter keyword to search: ";
        getline(cin, keyword);
        cout << " ID | Title           | Description         | Deadline   | Status\n";
        cout << "-----------------------------------------------------------------\n";
        for (const auto &t : tasks) {
            if (t.getTitle().find(keyword) != string::npos || t.getDescription().find(keyword) != string::npos) {
                t.display();
            }
        }
    }

    void saveToFile() {
        ofstream file("tasks.txt");
        for (const auto &t : tasks) {
            file << t.serialize() << endl;
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file("tasks.txt");
        if (!file.is_open()) return;
        string line;
        while (getline(file, line)) {
            tasks.push_back(Task::deserialize(line));
            nextId = max(nextId, tasks.back().getId() + 1);
        }
        file.close();
    }
};

int main() {
    ToDoList todo;
    todo.loadFromFile();

    int choice;
    do {
        cout << "\n===== ToDo List Menu =====\n";
        cout << "1. Add Task\n";
        cout << "2. View All Tasks\n";
        cout << "3. View Done Tasks\n";
        cout << "4. View Pending Tasks\n";
        cout << "5. Mark Task as Done\n";
        cout << "6. Delete Task\n";
        cout << "7. Edit Task\n";
        cout << "8. Search Task\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: todo.addTask(); 
            break;
            case 2: todo.viewTasks(); 
            break;
            case 3: todo.viewTasks(true, false); 
            break;
            case 4: todo.viewTasks(false, true); 
            break;
            case 5: todo.markTaskAsDone(); 
            break;
            case 6: todo.deleteTask(); 
            break;
            case 7: todo.editTask(); 
            break;
            case 8: todo.searchTasks(); 
            break;
            case 0: todo.saveToFile(); cout << "Goodbye!\n"; 
            break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
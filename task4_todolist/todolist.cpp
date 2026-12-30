#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    bool completed;
};

std::string sanitizeField(std::string s) {
    for (char& ch : s) {
        if (ch == '|') ch = '/';
    }
    return s;
}

void loadTasks(const std::string& filename, std::vector<Task>& tasks, int& next_id) {
    tasks.clear();
    next_id = 1;
    std::ifstream in(filename);
    if (!in.is_open()) return;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id_str, done_str, title;
        if (std::getline(ss, id_str, '|') &&
            std::getline(ss, done_str, '|') &&
            std::getline(ss, title)) {
            int id = std::stoi(id_str);
            bool done = (done_str == "1");
            tasks.push_back(Task{id, title, done});
            if (id >= next_id) next_id = id + 1;
        }
    }
}

bool saveTasks(const std::string& filename, const std::vector<Task>& tasks) {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) return false;
    for (const auto& t : tasks) {
        out << t.id << "|" << (t.completed ? 1 : 0) << "|" << sanitizeField(t.title) << "\n";
    }
    return true;
}

void viewTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "\nNo tasks found.\n\n";
        return;
    }
    std::cout << "\nID  | Status    | Task\n----+-----------+------------------------------\n";
    for (const auto& t : tasks) {
        std::cout << t.id << "   | "
                  << (t.completed ? "[DONE]   " : "[PENDING]") << " | "
                  << t.title << "\n";
    }
    std::cout << "\n";
}

int readIntInRange(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::cout << prompt;
        int val;
        if (std::cin >> val && val >= lo && val <= hi) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a valid number between " << lo << " and " << hi << ".\n";
    }
}

int main() {
    const std::string db_file = "tasks.txt";
    std::vector<Task> tasks;
    int next_id = 1;
    loadTasks(db_file, tasks, next_id);

    while (true) {
        std::cout << "1. Add Task\n2. View Tasks\n3. Mark Completed\n4. Delete Task\n5. Exit\n";
        int choice = readIntInRange("Choice: ", 1, 5);

        if (choice == 1) {
            std::cout << "Task title: ";
            std::string title;
            std::getline(std::cin, title);
            if (title.empty()) {
                std::cout << "Empty task ignored.\n";
                continue;
            }
            tasks.push_back(Task{next_id++, title, false});
            saveTasks(db_file, tasks);
            std::cout << "Saved.\n";
        } else if (choice == 2) {
            viewTasks(tasks);
        } else if (choice == 3) {
            int id = readIntInRange("Task ID to mark completed: ", 1, 1000000);
            bool found = false;
            for (auto& t : tasks) {
                if (t.id == id) {
                    t.completed = true;
                    found = true;
                    break;
                }
            }
            if (found) {
                saveTasks(db_file, tasks);
                std::cout << "Marked as completed.\n";
            } else {
                std::cout << "Task ID not found.\n";
            }
        } else if (choice == 4) {
            int id = readIntInRange("Task ID to delete: ", 1, 1000000);
            size_t before = tasks.size();
            for (size_t i = 0; i < tasks.size(); ++i) {
                if (tasks[i].id == id) {
                    tasks.erase(tasks.begin() + static_cast<long>(i));
                    break;
                }
            }
            if (tasks.size() < before) {
                saveTasks(db_file, tasks);
                std::cout << "Deleted.\n";
            } else {
                std::cout << "Task ID not found.\n";
            }
        } else {
            saveTasks(db_file, tasks);
            break;
        }
    }
    return 0;
}
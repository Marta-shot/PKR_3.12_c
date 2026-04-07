// PKR_3.12_part_1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Student {
    string surname;
    int grades[3];
};

struct Node {
    Student data;
    Node* next;
};

int safeInputInt(const string& prompt, int minVal = 0, int maxVal = 100) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "Input error. Please enter a number between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

float calculateAverage(const Student& s) {
    return (s.grades[0] + s.grades[1] + s.grades[2]) / 3.0f;
}

Node* findStudent(Node* head, const string& surname) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.surname == surname) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void addStudent(Node*& head) {
    Student newStudent;
    cout << "Enter student's surname: ";
    getline(cin, newStudent.surname);

    newStudent.grades[0] = safeInputInt("Grade for subject 1 (0-100): ", 0, 100);
    newStudent.grades[1] = safeInputInt("Grade for subject 2 (0-100): ", 0, 100);
    newStudent.grades[2] = safeInputInt("Grade for subject 3 (0-100): ", 0, 100);

    Node* newNode = new Node{ newStudent, head };
    head = newNode;
    cout << "Student added successfully!\n";
}

void removeStudent(Node*& head) {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }

    string surname;
    cout << "Enter surname to remove: ";
    getline(cin, surname);

    Node* current = head;
    Node* prev = nullptr;

    while (current != nullptr && current->data.surname != surname) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Student not found.\n";
        return;
    }

    if (prev == nullptr) {
        head = current->next;
    }
    else {
        prev->next = current->next;
    }

    delete current;
    cout << "Student removed successfully.\n";
}

void editStudent(Node* head) {
    string surname;
    cout << "Enter student's surname to edit: ";
    getline(cin, surname);

    Node* studentNode = findStudent(head, surname);
    if (studentNode != nullptr) {
        cout << "Student found. Enter new data:\n";
        studentNode->data.grades[0] = safeInputInt("New grade for subject 1: ", 0, 100);
        studentNode->data.grades[1] = safeInputInt("New grade for subject 2: ", 0, 100);
        studentNode->data.grades[2] = safeInputInt("New grade for subject 3: ", 0, 100);
        cout << "Data updated.\n";
    }
    else {
        cout << "Student not found.\n";
    }
}

void sortList(Node* head, int criterion) {
    if (!head || !head->next) return;

    bool swapped;
    Node* current;
    Node* lptr = nullptr;

    do {
        swapped = false;
        current = head;

        while (current->next != lptr) {
            bool condition = false;
            Student s1 = current->data;
            Student s2 = current->next->data;

            switch (criterion) {
            case 1: condition = s1.surname > s2.surname; break;
            case 2: condition = calculateAverage(s1) < calculateAverage(s2); break;
            case 3: condition = s1.grades[0] < s2.grades[0]; break;
            case 4: condition = s1.grades[1] < s2.grades[1]; break;
            case 5: condition = s1.grades[2] < s2.grades[2]; break;
            }

            if (condition) {
                swap(current->data, current->next->data);
                swapped = true;
            }
            current = current->next;
        }
        lptr = current;
    } while (swapped);

    cout << "List sorted successfully.\n";
}

void printList(Node* head) {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }
    cout << "--------------------------------------------------------\n";
    cout << left << setw(20) << "Surname" << setw(10) << "Subj.1" << setw(10) << "Subj.2" << setw(10) << "Subj.3" << "Average\n";
    cout << "--------------------------------------------------------\n";

    Node* current = head;
    while (current != nullptr) {
        cout << left << setw(20) << current->data.surname
            << setw(10) << current->data.grades[0]
            << setw(10) << current->data.grades[1]
            << setw(10) << current->data.grades[2]
            << fixed << setprecision(2) << calculateAverage(current->data) << "\n";
        current = current->next;
    }
    cout << "--------------------------------------------------------\n";
}

void saveToFile(Node* head) {
    string filename;
    cout << "Enter filename to save (e.g., data.txt): ";
    getline(cin, filename);

    ofstream file(filename);
    if (!file) {
        cout << "Error opening file for writing.\n";
        return;
    }

    Node* current = head;
    while (current != nullptr) {
        file << current->data.surname << "\n"
            << current->data.grades[0] << " "
            << current->data.grades[1] << " "
            << current->data.grades[2] << "\n";
        current = current->next;
    }
    file.close();
    cout << "Data saved successfully to " << filename << "\n";
}

void loadFromFile(Node*& head) {
    string filename;
    cout << "Enter filename to load: ";
    getline(cin, filename);

    ifstream file(filename);
    if (!file) {
        cout << "Error opening file! Check the filename.\n";
        return;
    }

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    Student tempStudent;
    while (getline(file, tempStudent.surname)) {
        file >> tempStudent.grades[0] >> tempStudent.grades[1] >> tempStudent.grades[2];
        file.ignore();

        Node* newNode = new Node{ tempStudent, head };
        head = newNode;
    }
    file.close();
    cout << "Data loaded successfully.\n";
}

int main() {
    Node* head = nullptr;
    int choice = 0;

    while (choice != 9) {
        cout << "\n=== STUDENT GROUP MENU (LINKED LIST) ===\n";
        cout << "1. Add student\n";
        cout << "2. Remove student\n";
        cout << "3. Edit student data\n";
        cout << "4. View list\n";
        cout << "5. Sort list\n";
        cout << "6. Save to file\n";
        cout << "7. Load from file\n";
        cout << "9. Exit\n";

        choice = safeInputInt("Your choice: ", 1, 9);

        switch (choice) {
        case 1: addStudent(head); break;
        case 2: removeStudent(head); break;
        case 3: editStudent(head); break;
        case 4: printList(head); break;
        case 5: {
            cout << "Criteria: 1-Alphabet, 2-Average, 3-Subj1, 4-Subj2, 5-Subj3.\n";
            int crit = safeInputInt("Choose criterion (1-5): ", 1, 5);
            sortList(head, crit);
            break;
        }
        case 6: saveToFile(head); break;
        case 7: loadFromFile(head); break;
        case 9: cout << "Exiting...\n"; break;
        default: cout << "Unknown command.\n";
        }
    }

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
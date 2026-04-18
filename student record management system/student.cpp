#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cctype>
using namespace std;

vector<int> roll;
vector<string> names;
vector<float> marks;

// 🔵 Convert to lowercase
string toLower(string s) {
    for(char &c : s) c = tolower(c);
    return s;
}

// 🔵 SAVE
void saveToFile() {
    ofstream file("students.txt");
    for(int i = 0; i < roll.size(); i++) {
        file << roll[i] << "," << names[i] << "," << marks[i] << endl;
    }
}

// 🔵 LOAD (FIXED)
void loadFromFile() {
    ifstream file("students.txt");
    string line;

    roll.clear();
    names.clear();
    marks.clear();

    while(getline(file, line)) {
        if(line.empty()) continue;

        int p1 = line.find(",");
        int p2 = line.find(",", p1 + 1);

        int r = stoi(line.substr(0, p1));
        string n = line.substr(p1 + 1, p2 - p1 - 1);
        float m = stof(line.substr(p2 + 1));

        roll.push_back(r);
        names.push_back(n);
        marks.push_back(m);
    }
}

// 🟢 Grade
char getGrade(float m) {
    if(m >= 90) return 'A';
    else if(m >= 75) return 'B';
    else if(m >= 50) return 'C';
    else return 'F';
}

int main() {
    int choice;
    loadFromFile();

    while(true) {
        cout << "\n===== Student Record System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search by Roll\n";
        cout << "4. Delete Student\n";
        cout << "5. Edit Student\n";
        cout << "6. Sort by Marks\n";
        cout << "7. Search by Name\n";
        cout << "8. Show Statistics\n";
        cout << "9. Total Students\n";
        cout << "10. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        // 🔥 FIX INVALID INPUT
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter numbers only.\n";
            continue;
        }

        // 👉 ADD
        if(choice == 1) {
            int r;
            string n;
            float m;

            cout << "Enter Roll No: ";
            cin >> r;

            bool exists = false;
            for(int i = 0; i < roll.size(); i++) {
                if(roll[i] == r) exists = true;
            }

            if(exists) {
                cout << "Roll number already exists!\n";
                continue;
            }

            cout << "Enter Name: ";
            cin >> n;

            cout << "Enter Marks: ";
            cin >> m;

            roll.push_back(r);
            names.push_back(n);
            marks.push_back(m);

            saveToFile();
            cout << "Student added successfully!\n";
        }

        // 👉 DISPLAY
        else if(choice == 2) {
            if(roll.empty()) {
                cout << "No records available\n";
            } else {
                for(int i = 0; i < roll.size(); i++) {
                    cout << "Roll: " << roll[i]
                         << " | Name: " << names[i]
                         << " | Marks: " << marks[i]
                         << " | Grade: " << getGrade(marks[i]) << endl;
                }
            }
        }

        // 👉 SEARCH BY ROLL
        else if(choice == 3) {
            int searchRoll;
            cout << "Enter Roll No: ";
            cin >> searchRoll;

            bool found = false;

            for(int i = 0; i < roll.size(); i++) {
                if(roll[i] == searchRoll) {
                    cout << "Found: " << names[i]
                         << " | Marks: " << marks[i]
                         << " | Grade: " << getGrade(marks[i]) << endl;
                    found = true;
                }
            }

            if(!found) cout << "Student not found\n";
        }

        // 👉 DELETE
        else if(choice == 4) {
            int delRoll;
            cout << "Enter Roll No: ";
            cin >> delRoll;

            bool found = false;

            for(int i = 0; i < roll.size(); i++) {
                if(roll[i] == delRoll) {
                    roll.erase(roll.begin() + i);
                    names.erase(names.begin() + i);
                    marks.erase(marks.begin() + i);

                    saveToFile();
                    cout << "Student deleted successfully!\n";
                    found = true;
                    break;
                }
            }

            if(!found) cout << "Student not found\n";
        }

        // 👉 EDIT
        else if(choice == 5) {
            int editRoll;
            cout << "Enter Roll No: ";
            cin >> editRoll;

            bool found = false;

            for(int i = 0; i < roll.size(); i++) {
                if(roll[i] == editRoll) {
                    cout << "Enter new Name: ";
                    cin >> names[i];

                    cout << "Enter new Marks: ";
                    cin >> marks[i];

                    saveToFile();
                    cout << "Student updated successfully!\n";
                    found = true;
                    break;
                }
            }

            if(!found) cout << "Student not found\n";
        }

        // 👉 SORT
        else if(choice == 6) {
            for(int i = 0; i < marks.size(); i++) {
                for(int j = i + 1; j < marks.size(); j++) {
                    if(marks[i] < marks[j]) {
                        swap(marks[i], marks[j]);
                        swap(roll[i], roll[j]);
                        swap(names[i], names[j]);
                    }
                }
            }
            cout << "Sorted by marks\n";
        }

        // 👉 SEARCH BY NAME (CASE-INSENSITIVE)
        else if(choice == 7) {
            string searchName;
            cout << "Enter Name: ";
            cin >> searchName;

            string searchLower = toLower(searchName);
            bool found = false;

            for(int i = 0; i < names.size(); i++) {
                if(toLower(names[i]) == searchLower) {
                    cout << "Roll: " << roll[i]
                         << " | Marks: " << marks[i] << endl;
                    found = true;
                }
            }

            if(!found) cout << "Student not found\n";
        }

        // 👉 STATISTICS
        else if(choice == 8) {
            if(marks.empty()) {
                cout << "No data available\n";
                continue;
            }

            float sum = 0, maxMarks = marks[0];

            for(int i = 0; i < marks.size(); i++) {
                sum += marks[i];
                if(marks[i] > maxMarks)
                    maxMarks = marks[i];
            }

            cout << "Average Marks: " << sum / marks.size() << endl;
            cout << "Highest Marks: " << maxMarks << endl;
        }

        // 👉 COUNT
        else if(choice == 9) {
            cout << "Total Students: " << roll.size() << endl;
        }

        // 👉 EXIT
        else if(choice == 10) {
            cout << "Exiting...\n";
            break;
        }

        else {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}
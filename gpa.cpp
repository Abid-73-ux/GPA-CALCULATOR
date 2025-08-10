#include <iostream>
#include <string>
using namespace std;

int main() {
    char choice;

    while (true) {
        cout<<"Welcome to GPA calculator\n";
        cout << "\n=== GPA Calculator ===\n";
        cout << "Press S to Start Calculating or E to Exit: ";
        cin >> choice;

        if (choice == 'E' || choice == 'e') {
            cout << "Exiting program. Goodbye!\n";
            break;
        } 
        else if (choice == 'S' || choice == 's') {
            int numCourses;

            cout << "Enter number of courses (1-10): ";
            cin >> numCourses;
            if (numCourses < 1 || numCourses > 10) {
                cout << "Invalid number of courses. Going back to start.\n";
                continue;
            }

            string grades[50];  
            int credits[50];
            string  validGrades[] = {"A+","A","A-","B+","B","B-","C+","C","C-","D+","D","F"};
            double gradePoints[] = {4.0,4.0,3.7,3.3,3.0,2.7,2.3,2.0,1.7,1.3,1.0,0.0};

            double totalCredits = 0;
            double totalGradePoints = 0;

            bool invalidInput = false;

            for (int i = 0; i < numCourses; i++) {
                cout << "Enter grade for course " << i+1 << " (A+,A,A-,B+,B,B-,C+,C,C-,D+,D,F): ";
                cin >> grades[i];

                bool valid = false;
                for (int j = 0; j < 12; j++) {
                    if (grades[i] == validGrades[j]) {
                        valid = true;
                        break;
                    }
                }
                if (!valid) {
                    cout << "Invalid grade. Going back to start.\n";
                    invalidInput = true;
                    break;
                }

                // Robust input for credit hours
                while (true) {
                    cout << "Enter credit hours for course " << i+1 << ": ";
                    cin >> credits[i];

                    if (cin.fail() || credits[i] <= 0) {
                        cout << "Invalid credit hours. Please enter a positive integer.\n";
                        cin.clear();
                        cin.ignore(10000, '\n');
                        continue;
                    }
                    break;
                }

                totalCredits += credits[i];

                // Change upper bound to 12 here as well
                for (int j = 0; j < 12; j++) {
                    if (grades[i] == validGrades[j]) {
                        totalGradePoints += gradePoints[j] * credits[i];
                        break;
                    }
                }
            }

            if (invalidInput) {
                continue;
            }

            double gpa = totalGradePoints / totalCredits;

            cout << "\nTotal Credits: " << totalCredits << endl;
            cout << "Semester GPA: " << gpa << endl;

            cout << "\nCalculate again? (Y/N): ";
            cin >> choice;

            if (!(choice == 'Y' || choice == 'y')) {
                cout << "Thank you! Goodbye.\n";
                break;
            }
        }
        else {
            cout << "Invalid option. Going back to start.\n";
        }
    }

    return 0;
}

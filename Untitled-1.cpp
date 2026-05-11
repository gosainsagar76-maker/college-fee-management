#include <iostream>
#include <fstream>
using namespace std;

class FitnessApp {
private:
    string name;
    int age;
    float weight, height;
    string goal;

public:
    void getUserData() {
        cout << "Enter your name: ";
        cin >> name;
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter weight (kg): ";
        cin >> weight;
        cout << "Enter height (cm): ";
        cin >> height;

        cout << "Enter your goal (weight_loss / muscle_gain / maintain): ";
        cin >> goal;
    }

    void showWorkoutPlan() {
        cout << "\n--- Workout Plan ---\n";
        if (goal == "weight_loss") {
            cout << "Monday: Cardio (30 mins)\n";
            cout << "Tuesday: Running + Abs\n";
            cout << "Wednesday: Cycling\n";
            cout << "Thursday: HIIT\n";
            cout << "Friday: Jogging\n";
        }
        else if (goal == "muscle_gain") {
            cout << "Monday: Chest\n";
            cout << "Tuesday: Back\n";
            cout << "Wednesday: Legs\n";
            cout << "Thursday: Shoulders\n";
            cout << "Friday: Arms\n";
        }
        else {
            cout << "Daily: Light exercise + Yoga\n";
        }
    }

    void showDietPlan() {
        cout << "\n--- Diet Plan ---\n";
        if (goal == "weight_loss") {
            cout << "Breakfast: Oats + Fruits\n";
            cout << "Lunch: Salad + Roti\n";
            cout << "Dinner: Soup + Vegetables\n";
        }
        else if (goal == "muscle_gain") {
            cout << "Breakfast: Eggs + Milk\n";
            cout << "Lunch: Rice + Chicken\n";
            cout << "Dinner: Paneer + Roti\n";
        }
        else {
            cout << "Balanced Diet: Fruits, Vegetables, Protein\n";
        }
    }

    void saveToFile() {
        ofstream file("fitness_data.txt", ios::app);
        file << "Name: " << name << endl;
        file << "Age: " << age << endl;
        file << "Weight: " << weight << endl;
        file << "Height: " << height << endl;
        file << "Goal: " << goal << endl;
        file << "----------------------\n";
        file.close();
    }

    void showMenu() {
        int choice;
        do {
            cout << "\n===== Fitness & Diet App =====\n";
            cout << "1. Enter User Data\n";
            cout << "2. Show Workout Plan\n";
            cout << "3. Show Diet Plan\n";
            cout << "4. Save Data\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: getUserData(); break;
                case 2: showWorkoutPlan(); break;
                case 3: showDietPlan(); break;
                case 4: saveToFile(); cout << "Data Saved!\n"; break;
                case 5: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 5);
    }
};

int main() {
    FitnessApp app;
    app.showMenu();
    return 0;
}
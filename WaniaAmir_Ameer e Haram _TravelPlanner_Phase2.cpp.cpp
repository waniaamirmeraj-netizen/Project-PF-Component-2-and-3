#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Named constants for array sizes
const int DEST_SIZE = 4;
const int ACT_SIZE = 5;

// Constants for validation limits
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// Function Prototypes 
void viewDestinations(const string names[], const int accom[], const int trans[], const int food[]);
void lookupActivityCost(const string destNames[], const string actNames[], const int actCosts[][ACT_SIZE]);
int linearSearch(const string arr[], int size, const string& key);

void planTrip(const string destNames[], const int accom[], const int trans[], const int food[],
    const string actNames[], const int actCosts[][ACT_SIZE]);

int main() {
    // 1D Arrays for destination data 
    string destinationNames[DEST_SIZE] = { "Murree", "Hunza", "Swat", "Naran" };
    int accommodationRate[DEST_SIZE] = { 9000, 12000, 8000, 10000 };
    int transportRate[DEST_SIZE] = { 4000, 15000, 6000, 8000 };
    int foodRate[DEST_SIZE] = { 3000, 3000, 2000, 2500 };

    // 1D Array for activity names
    string activityNames[ACT_SIZE] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

    // 2D Array for activity costs by destination 
    int activityCost[DEST_SIZE][ACT_SIZE] = {
        { 500, 1000, 800, 300, 1500 },   // Murree
        { 700, 1200, 1500, 400, 2000 },  // Hunza
        { 400, 900, 1000, 350, 1800 },   // Swat
        { 600, 1500, 1200, 300, 2200 }   // Naran
    };

    int choice;
    do {
        // Main Menu 
        cout << "\n=============== SMART TRAVEL PLANNER ===============\n";
        cout << "1. Plan a trip\n";
        cout << "2. View available destinations\n";
        cout << "3. Look up activity cost\n";
        cout << "4. Exit\n";
        cout << "Enter a choice (1-4): ";
        cin >> choice;

        if (choice < 1 || choice > 4) {
            cout << "Invalid choice! Please enter a choice between 1 and 4.\n";
        }
        else if (choice == 1) {
            planTrip(destinationNames, accommodationRate, transportRate, foodRate, activityNames, activityCost);
        }
        else if (choice == 2) {
            viewDestinations(destinationNames, accommodationRate, transportRate, foodRate);
        }
        else if (choice == 3) {
            lookupActivityCost(destinationNames, activityNames, activityCost);
        }
        else if (choice == 4) {
            cout << "Goodbye!\n";
        }
    } while (choice != 4);

    return 0;
}

// Linear Search Function 
int linearSearch(const string arr[], int size, const string& key) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i; // Found matching 
        }
    }
    return -1; // Not found
}

// View available destinations
void viewDestinations(const string names[], const int accom[], const int trans[], const int food[]) {
    cout << "\n=============== AVAILABLE DESTINATIONS ===============\n";
    for (int i = 0; i < DEST_SIZE; i++) {
        cout << (i + 1) << ". " << left << setw(8) << names[i]
            << " | Accommodation: " << setw(6) << accom[i] << "/night"
            << " | Transport: " << setw(6) << trans[i]
            << " | Food: " << setw(5) << food[i] << "/day\n";
    }
}

// Option 3: Look up activity cost 
void lookupActivityCost(const string destNames[], const string actNames[], const int actCosts[][ACT_SIZE]) {
    string searchDest, searchAct;

    cout << "\nEnter destination name: ";
    cin >> searchDest;
    cout << "Enter activity name: ";
    cin >> searchAct;

    int destIndex = linearSearch(destNames, DEST_SIZE, searchDest);
    int actIndex = linearSearch(actNames, ACT_SIZE, searchAct);

    if (destIndex != -1 && actIndex != -1) {
        cout << "Cost shown: PKR " << actCosts[destIndex][actIndex] << " per person\n";
    }
    else {
        if (destIndex == -1) {
            cout << "Destination not found\n";
        }
        if (actIndex == -1) {
            cout << "Activity not found\n";
        }
    }
}

// Option 1: Plan a Trip 
void planTrip(const string destNames[], const int accom[], const int trans[], const int food[],
    const string actNames[], const int actCosts[][ACT_SIZE]) {

    int destChoice, travellers, days;
    double budget;

    // 1. Destination selection
    cout << "\n=============== DESTINATION ===============\n";
    cout << "Select a destination (1-" << DEST_SIZE << "):\n";
    for (int i = 0; i < DEST_SIZE; i++) {
        cout << (i + 1) << ". " << destNames[i] << "\n";
    }
    cin >> destChoice;
    while (destChoice < 1 || destChoice > DEST_SIZE) {
        cout << "Invalid entry. Select a destination again (1-" << DEST_SIZE << "):\n";
        cin >> destChoice;
    }
    int destIdx = destChoice - 1;

    // 2. Travellers collection
    cout << "\n=============== TRAVELLERS ===============\n";
    cout << "Enter the number of travellers (1-" << MAX_TRAVELLERS << "):\n";
    cin >> travellers;
    while (travellers < 1 || travellers > MAX_TRAVELLERS) {
        cout << "Invalid entry. Enter travellers again (1-" << MAX_TRAVELLERS << "):\n";
        cin >> travellers;
    }

    // 3. Duration collection
    cout << "\n=============== TRIP DURATION ===============\n";
    cout << "Enter the number of trip days (1-" << MAX_DAYS << "):\n";
    cin >> days;
    while (days < 1 || days > MAX_DAYS) {
        cout << "Invalid entry. Enter trip days again (1-" << MAX_DAYS << "):\n";
        cin >> days;
    }

    // 4. Activity collection
    bool selected[ACT_SIZE] = { false };
    int actChoice;
    int totalActCostPerPerson = 0;
    string selectedActivitiesStr = "";

    do {
        cout << "\n=============== ACTIVITIES LIST ===============\n";
        cout << "0. Done/No more activities\n";
        for (int j = 0; j < ACT_SIZE; j++) {
            cout << (j + 1) << ". " << actNames[j] << " - " << actCosts[destIdx][j] << " PKR\n";
        }
        cout << "Choose an activity (0-" << ACT_SIZE << "): ";
        cin >> actChoice;

        while (actChoice < 0 || actChoice > ACT_SIZE) {
            cout << "Invalid choice! Enter again: ";
            cin >> actChoice;
        }

        if (actChoice != 0) {
            int actIdx = actChoice - 1;
            if (!selected[actIdx]) {
                selected[actIdx] = true;
                totalActCostPerPerson += actCosts[destIdx][actIdx];
                if (selectedActivitiesStr != "") selectedActivitiesStr += ", ";
                selectedActivitiesStr += actNames[actIdx];
                cout << "Added: " << actNames[actIdx] << "\n";
            }
            else {
                cout << "Already added\n"; 
            }
        }
    } while (actChoice != 0);

    // 5. Budget Collection
    cout << "\n=============== BUDGET ===============\n";
    cout << "Enter a budget (PKR):\n";
    cin >> budget;
    while (budget <= 0) {
        cout << "Invalid entry. Enter a budget greater than 0:\n";
        cin >> budget;
    }

    // Calculation Rules 
    int nights = days - 1;
    int rooms = (travellers + 1) / 2; 

    double accommodationTotal = rooms * accom[destIdx] * nights;
    double transportTotal = travellers * trans[destIdx];
    double foodTotal = travellers * food[destIdx] * days;
    double activitiesTotal = travellers * totalActCostPerPerson;
    double totalCost = accommodationTotal + transportTotal + foodTotal + activitiesTotal;

    // Display summary output
    cout << "\n=============== TRIP SUMMARY ===============\n";
    cout << "Destination: " << destNames[destIdx] << "\n";
    cout << "Travellers: " << travellers << "\n";
    cout << "Duration: " << days << " days (" << nights << " nights)\n";
    cout << "Selected Activities: " << (selectedActivitiesStr == "" ? "None" : selectedActivitiesStr) << "\n";
    cout << "--------------------------------------------\n";
    cout << "Accommodation Cost: PKR " << accommodationTotal << "\n";
    cout << "Transport Cost:     PKR " << transportTotal << "\n";
    cout << "Food Cost:          PKR " << foodTotal << "\n";
    cout << "Activities Cost:    PKR " << activitiesTotal << "\n";
    cout << "Total Estimated Cost: PKR " << totalCost << "\n";
    cout << "Budget:             PKR " << budget << "\n";
    cout << "--------------------------------------------\n";

    if (totalCost <= budget) {
        cout << "Expected status: WITHIN BUDGET - remaining PKR " << (budget - totalCost) << "\n";
    }
    else {
        cout << "Expected status: OVER BUDGET - exceeded by PKR " << (totalCost - budget) << "\n";
    }
}

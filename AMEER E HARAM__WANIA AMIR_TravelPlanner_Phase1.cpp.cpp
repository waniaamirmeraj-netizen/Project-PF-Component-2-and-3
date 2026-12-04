// AMEER E HARAM__WANIA AMIR_TravelPlanner_Phase1.cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Global Constants for Input Limits
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

// Function Prototypes
void viewDestinations();
void collectTripInputs(double& budget, int& destination, int& travellers, int& duration,
    double& activities, string& destName, string& selectedActivities);
int destinationmenu(int destination, string& destName);
double activitiesmenu(int activityChoice, string& selectedActivities);
void calculateTripCosts(int destination, int travellers, int duration, double activities, double budget,
    double& accommodationCost, double& transportCost, double& foodCost,
    double& activitiesCost, double& totalCost, double& budgetStatus);
double calcAccommodation(int travellers, int duration, double accRate);
double calcTransport(int travellers, double transRate);
double calcFood(int travellers, int duration, double foodRate);
double calcActivities(int travellers, double activitiesRate);
double calcTotal(double accommodationCost, double transportCost, double foodCost, double activitiesCost);
double calStatus(double totalCost, double budget);
void displaysummary(string destName, int travellers, int duration, string selectedActivities,
    double budget, double accommodationCost, double transportCost, double foodCost,
    double activitiesCost, double totalCost, double budgetStatus);

// MAIN PROGRAM
int main()
{
    int choice;
    do
    {
        cout << "\n=============== SMART TRAVEL PLANNER ===============\n";
        cout << "1. Plan a trip\n";
        cout << "2. View available destinations\n";
        cout << "3. Exit\n";
        cout << "Enter a choice (1-3): ";
        cin >> choice;
        while (choice < 1 || choice > 3)
        {
            cout << "\n=============== SMART TRAVEL PLANNER ===============\n";
            cout << "1. Plan a trip\n";
            cout << "2. View available destinations\n";
            cout << "3. Exit\n";
            cout << "Invalid choice!Please enter 1, 2, or 3.\n" << endl;
            cin >> choice;
        }

        if (choice == 1)
        {
            double budget = 0, activities = 0;int destination = 0, travellers = 0, duration = 0;string destName = "", selectedActivities = "";
            double accommodationCost = 0, transportCost = 0, foodCost = 0, activitiesCost = 0, totalCost = 0, budgetStatus = 0;

            collectTripInputs(budget, destination, travellers, duration, activities, destName, selectedActivities);

            calculateTripCosts(destination, travellers, duration, activities, budget,
                accommodationCost, transportCost, foodCost, activitiesCost, totalCost, budgetStatus);

            displaysummary(destName, travellers, duration, selectedActivities,
                budget, accommodationCost, transportCost, foodCost, activitiesCost, totalCost, budgetStatus);
        }

        else if (choice == 2)
        {
            viewDestinations();
        }

        else if (choice == 3)
        {
            cout << "Goodbye!\n";
        }

    } while (choice != 3);

    return(0);
}

// VIEW AVAILABLE DESTINATIONS
void viewDestinations()
{
    cout << "\n=============== AVAILABLE DESTINATIONS ===============\n";
    cout << "1. Murree | Accommodation: 9,000/night  | Transport: 4,000  | Food: 3,000/day\n";
    cout << "2. Hunza  | Accommodation: 12,000/night | Transport: 15,000 | Food: 3,000/day\n";
    cout << "3. Swat   | Accommodation: 8,000/night  | Transport: 6,000  | Food: 2,000/day\n";
    cout << "4. Naran  | Accommodation: 10,000/night | Transport: 8,000  | Food: 2,500/day\n";
}

// INPUT COLLECTION & VALIDATION
void collectTripInputs(double& budget, int& destination, int& travellers, int& duration, double& activities, string& destName, string& selectedActivities)
{
    //  Destination Input & Menu
    cout << "\n=============== DESTINATION ===============\n";
    cout << "Select a destination (1-4):\n1. Murree \n2. Hunza \n3. Swat \n4. Naran \n";
    cin >> destination;
    destination = destinationmenu(destination, destName);

    //  Travellers Input & Validation
    cout << "\n=============== TRAVELLERS ===============\n";
    cout << "Enter the number of travellers (1-" << MAX_TRAVELLERS << "):\n";
    cin >> travellers;
    while (travellers < 1 || travellers > MAX_TRAVELLERS)
    {
        cout << "Invalid entry. Enter travellers again (1-" << MAX_TRAVELLERS << "):\n";
        cin >> travellers;
    }

    //  Duration Input & Validation
    cout << "\n=============== TRIP DURATION ===============\n";
    cout << "Enter the number of trip days (1-" << MAX_DAYS << "):\n";
    cin >> duration;
    while (duration < 1 || duration > MAX_DAYS)
    {
        cout << "Invalid entry. Enter trip days again (1-" << MAX_DAYS << "):\n";
        cin >> duration;
    }

    //  Activities Input & Menu
    int activityChoice;
    cout << "\n=============== ACTIVITIES LIST ===============\n";
    cout << "Choose an activity (0-5):\n"
        << "0. Done/No more activities\n"
        << "1. Sightseeing - 600 PKR\n"
        << "2. Hiking - 1,200 PKR\n"
        << "3. Boating - 1,100 PKR\n"
        << "4. Museum - 350 PKR\n"
        << "5. Adventure - 1,800 PKR\n";
    cin >> activityChoice;
    activities = activitiesmenu(activityChoice, selectedActivities);

    // 6. Budget Input & Validation
    cout << "\n=============== BUDGET ===============\n";
    cout << "Enter a budget (PKR):\n";
    cin >> budget;
    while (budget <= 0)
    {
        cout << "Invalid entry. Enter a budget greater than 0:\n";
        cin >> budget;
    }
}

// DESTINATION MENU & RATES
int destinationmenu(int destination, string& destName)
{
    while (destination < 1 || destination > 4)
    {
        cout << "\n=============== DESTINATION ===============\n";
        cout << "Invalid entry. Select a destination again (1-4):\n1. Murree \n2. Hunza \n3. Swat \n4. Naran \n" << endl;
        cin >> destination;
    }
    switch (destination) {
    case 1:
        destName = "Murree";
        cout << "1. Murree: Transport 4,000 | Accommodation 9,000/night | Food 3,000/day\n" << endl;
        break;
    case 2:
        destName = "Hunza";
        cout << "2. Hunza: Transport 15,000 | Accommodation 12,000/night | Food 3,000/day\n" << endl;
        break;
    case 3:
        destName = "Swat";
        cout << "3. Swat: Transport 6,000 | Accommodation 8,000/night | Food 2,000/day\n" << endl;
        break;
    case 4:
        destName = "Naran";
        cout << "4. Naran: Transport 8,000 | Accommodation 10,000/night | Food 2,500/day\n" << endl;
        break;
    }
    return destination;
}

// ACTIVITIES MENU
double activitiesmenu(int activityChoice, string& selectedActivities)
{
    double totalActivitiesRate = 0;
    bool act1 = false, act2 = false, act3 = false, act4 = false, act5 = false;
    selectedActivities = "";

    do
    {
        while (activityChoice < 0 || activityChoice > 5)
        {
            cout << "\n=============== ACTIVITIES LIST ===============\n";
            cout << "Invalid entry. Choose an activity (0-5) again:\n"
                << "0. Done/No more activities\n"
                << "1. Sightseeing - 600 PKR\n"
                << "2. Hiking - 1,200 PKR\n"
                << "3. Boating - 1,100 PKR\n"
                << "4. Museum - 350 PKR\n"
                << "5. Adventure - 1,800 PKR\n";
            cin >> activityChoice;
        }
        switch (activityChoice)
        {
        case 0:cout << "Done/No more activities" << endl;
            break;
        case 1:
            if (!act1) {
                totalActivitiesRate += 600;
                act1 = true;
                if (selectedActivities != "") selectedActivities += ", ";
                selectedActivities += "Sightseeing";
                cout << "Added: Sightseeing\n";
            }
            else cout << "You already selected this activity!\n";
            break;
        case 2:
            if (!act2) {
                totalActivitiesRate += 1200;
                act2 = true;
                if (selectedActivities != "") selectedActivities += ", ";
                selectedActivities += "Hiking";
                cout << "Added: Hiking\n";
            }
            else cout << "You already selected this activity!\n";
            break;
        case 3:
            if (!act3) {
                totalActivitiesRate += 1100;
                act3 = true;
                if (selectedActivities != "") selectedActivities += ", ";
                selectedActivities += "Boating";
                cout << "Added: Boating\n";
            }
            else cout << "You already selected this activity!\n";
            break;
        case 4:
            if (!act4) {
                totalActivitiesRate += 350;
                act4 = true;
                if (selectedActivities != "") selectedActivities += ", ";
                selectedActivities += "Museum";
                cout << "Added: Museum\n";
            }
            else cout << "You already selected this activity!\n";
            break;
        case 5:
            if (!act5) {
                totalActivitiesRate += 1800;
                act5 = true;
                if (selectedActivities != "") selectedActivities += ", ";
                selectedActivities += "Adventure";
                cout << "Added: Adventure\n";
            }
            else cout << "You already selected this activity!\n";
            break;
        }
        if (activityChoice != 0)
        {
            cout << "\n=============== ACTIVITIES LIST ===============\n";
            cout << "Choose another activity (0-5):\n"
                << "0. Done/No more activities\n"
                << "1. Sightseeing - 600 PKR\n"
                << "2. Hiking - 1,200 PKR\n"
                << "3. Boating - 1,100 PKR\n"
                << "4. Museum - 350 PKR\n"
                << "5. Adventure - 1,800 PKR\n";
            cin >> activityChoice;
        }
    } while (activityChoice != 0);

    if (selectedActivities == "") {
        selectedActivities = "None";
    }
    return totalActivitiesRate;
}

// TRIP COST CALCULATIONS
void calculateTripCosts(int destination, int travellers, int duration, double activities, double budget,
    double& accommodationCost, double& transportCost, double& foodCost,
    double& activitiesCost, double& totalCost, double& budgetStatus)
{
    double accRate = 0, transRate = 0, foodRate = 0;
    switch (destination)
    {
    case 1: accRate = 9000; transRate = 4000; foodRate = 3000;
        break;
    case 2: accRate = 12000; transRate = 15000; foodRate = 3000;
        break;
    case 3: accRate = 8000; transRate = 6000; foodRate = 2000;
        break;
    case 4: accRate = 10000; transRate = 8000; foodRate = 2500;
        break;
    }

    accommodationCost = calcAccommodation(travellers, duration, accRate);
    transportCost = calcTransport(travellers, transRate);
    foodCost = calcFood(travellers, duration, foodRate);
    activitiesCost = calcActivities(travellers, activities);
    totalCost = calcTotal(accommodationCost, transportCost, foodCost, activitiesCost);
    budgetStatus = calStatus(totalCost, budget);
}

// ACCOMMODATION CALCULATION
double calcAccommodation(int travellers, int duration, double accRate)
{
    int rooms = (travellers + 1) / 2;
    int nights = duration - 1;
    return rooms * nights * accRate;
}

// TRANSPORT CALCULATION
double calcTransport(int travellers, double transRate)
{
    return travellers * transRate;
}

// FOOD CALCULATION
double calcFood(int travellers, int duration, double foodRate)
{
    return travellers * duration * foodRate;
}

// ACTIVITIES CALCULATION
double calcActivities(int travellers, double activitiesRate)
{
    return travellers * activitiesRate;
}

// TOTAL TRIP COST CALCULATION
double calcTotal(double accommodationCost, double transportCost, double foodCost, double activitiesCost)
{
    return accommodationCost + transportCost + foodCost + activitiesCost;
}

// BUDGET STATUS CHECKER
double calStatus(double totalCost, double budget)
{
    if (totalCost <= budget)
    {
        return budget - totalCost;
    }
    else
    {
        return totalCost - budget;
    }
}

// FINAL SUMMARY DISPLAY
void displaysummary(string destName, int travellers, int duration, string selectedActivities,
    double budget, double accommodationCost, double transportCost, double foodCost,
    double activitiesCost, double totalCost, double budgetStatus)
{
    cout << fixed << setprecision(0);
    cout << "\n=============== TRIP SUMMARY ===============\n";
    cout << "DESTINATION:          " << destName << endl;
    cout << "TRAVELLERS:           " << travellers << endl;
    cout << "DURATION (DAYS):      " << duration << endl;
    cout << "SELECTED ACTIVITIES:  " << selectedActivities << endl;
    cout << "=============== BREAKDOWN COST ===============\n";
    cout << "ACCOMMODATION COST:   " << accommodationCost << endl;
    cout << "TRANSPORT COST:       " << transportCost << endl;
    cout << "FOOD COST:            " << foodCost << endl;
    cout << "ACTIVITIES COST:      " << activitiesCost << endl;
    cout << "=============== TOTAL COST ===============\n";
    cout << "TOTAL COST:           " << totalCost << endl;
    cout << "BUDGET GIVEN:         " << budget << endl;
    if (totalCost <= budget)
    {
        cout << "WITHIN BUDGET - remaining PKR " << budgetStatus << endl;
    }
    else
    {
        cout << "OVER BUDGET - exceeded by PKR " << budgetStatus << endl;
    }
}
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype> // FIX: needed for tolower

using namespace std;

// STRUCT = route data
struct Route {
    string start;
    string destination;
    string vehicle;
    int fare;
    int time;
};

// CLEAN FUNCTION (removes spaces)
string clean(string s) {
    s.erase(remove(s.begin(), s.end(), ' '), s.end());
    return s;
}

// LOWERCASE FUNCTION (NEW FIX)
string toLowerCase(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return tolower(c); });
    return s;
}

// SAVE ROUTE
void saveRoute(Route r) {

    ofstream file("routes.txt", ios::app);

    file << r.start << ","
         << r.destination << ","
         << r.vehicle << ","
         << r.fare << ","
         << r.time << "\n";

    file.close();
}

// LOAD ROUTES
vector<Route> loadRoutes() {

    vector<Route> routes;
    ifstream file("routes.txt");

    string line;

    while (getline(file, line)) {

        if (line.empty()) continue;

        stringstream ss(line);

        Route r;
        string fareStr, timeStr;

        getline(ss, r.start, ',');
        getline(ss, r.destination, ',');
        getline(ss, r.vehicle, ',');
        getline(ss, fareStr, ',');
        getline(ss, timeStr, ',');

        r.start = clean(r.start);
        r.destination = clean(r.destination);
        r.vehicle = clean(r.vehicle);
        fareStr = clean(fareStr);
        timeStr = clean(timeStr);

        try {
            r.fare = stoi(fareStr);
            r.time = stoi(timeStr);
            routes.push_back(r);
        }
        catch (...) {
            cout << "Skipping invalid line.\n";
        }
    }

    return routes;
}

// DISPLAY SINGLE ROUTE
void show(Route r) {

    cout << "\n---------------------------------\n";
    cout << "Start        : " << r.start << endl;
    cout << "Destination  : " << r.destination << endl;
    cout << "Vehicle      : " << r.vehicle << endl;
    cout << "Fare         : PHP " << r.fare << endl;
    cout << "Time         : " << r.time << " mins\n";
}

// ADD ROUTE
void addRoute() {

    Route r;
    cin.ignore();

    cout << "\n=== ADD ROUTE ===\n";

    cout << "Start Location: ";
    getline(cin, r.start);

    cout << "Destination: ";
    getline(cin, r.destination);

    cout << "Vehicle: ";
    getline(cin, r.vehicle);

    cout << "Fare: ";
    cin >> r.fare;

    cout << "Time (mins): ";
    cin >> r.time;

    saveRoute(r);

    cout << "\nRoute saved successfully!\n";
}

// VIEW ROUTES
void viewRoutes() {

    vector<Route> routes = loadRoutes();

    cout << "\n========== ALL ROUTES ==========\n\n";

    if (routes.empty()) {
        cout << "No data found.\n";
        return;
    }

    cout << left
         << setw(18) << "START"
         << setw(25) << "DESTINATION"
         << setw(15) << "VEHICLE"
         << setw(10) << "FARE"
         << setw(10) << "TIME" << endl;

    cout << "---------------------------------------------------------------------\n";

    for (Route r : routes) {

        string start = r.start;
        string dest = r.destination;

        if (start.find("Sitio") != string::npos)
            start.erase(0, 5);

        if (dest.find("Sitio") != string::npos)
            dest.erase(0, 5);

        cout << left
             << setw(18) << start
             << setw(25) << dest
             << setw(15) << r.vehicle
             << setw(10) << r.fare
             << setw(10) << r.time
             << endl;
    }
}

// RECOMMEND ROUTE
void recommendRoute() {

    vector<Route> routes = loadRoutes();

    string startInput, destInput;

    cin.ignore();

    cout << "\n=== ROUTE RECOMMENDATION ===\n";

    cout << "Enter Start Location: ";
    getline(cin, startInput);

    cout << "Enter Destination: ";
    getline(cin, destInput);

    // FIX: normalize input
    startInput = toLowerCase(clean(startInput));
    destInput = toLowerCase(clean(destInput));

    vector<Route> matches;

    for (Route r : routes) {

        string start = toLowerCase(clean(r.start));
        string dest = toLowerCase(clean(r.destination));

        if (start == startInput && dest == destInput) {
            matches.push_back(r);
        }
    }

    if (matches.empty()) {
        cout << "\nNo matching route found.\n";
        return;
    }

    Route fastest = matches[0];
    Route cheapest = matches[0];

    for (Route r : matches) {

        if (r.time < fastest.time)
            fastest = r;

        if (r.fare < cheapest.fare)
            cheapest = r;
    }

    cout << "\n=== OPTIONS ===\n";

    cout << "\nFASTEST ROUTE:";
    show(fastest);

    cout << "\nCHEAPEST ROUTE:";
    show(cheapest);

    int choice;

    cout << "\nChoose (1 = Fastest, 2 = Cheapest): ";
    cin >> choice;

    cout << "\n=== FINAL ROUTE ===\n";

    if (choice == 1) {
        show(fastest);
        cout << "\nBe safe to your ride. Thank you for using the system.\n";
    }
    else if (choice == 2) {
        show(cheapest);
        cout << "\nBe safe to your ride. Thank you for using the system.\n";
    }
    else {
        cout << "Invalid choice.\n";
    }
}

// MAIN MENU
int main() {

    int choice;

    while (true) {

        cout << "\n=================================\n";
        cout << " COMMUTE ROUTE SYSTEM\n";
        cout << "=================================\n";

        cout << "\n1. Add Route";
        cout << "\n2. View Routes";
        cout << "\n3. Recommend Route";
        cout << "\n4. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addRoute();
                break;

            case 2:
                viewRoutes();
                break;

            case 3:
                recommendRoute();
                break;

            case 4:
                cout << "\nGoodbye!\n";
                return 0;

            default:
                cout << "\nInvalid choice.\n";
        }
    }
}
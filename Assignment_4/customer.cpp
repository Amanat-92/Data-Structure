#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

queue<string> normalCalls;
priority_queue<pair<int, string>> urgentCalls;
stack<string> resolvedHistory;

void addNormalCall() {
    string name;
    cout << "Enter customer name: ";
    getline(cin >> ws, name);
    normalCalls.push(name);
    cout << "Normal call added for " << name << ".\n";
}

void addUrgentCall() {
    string name;
    int priority;
    cout << "Enter customer name: ";
    getline(cin >> ws, name);
    cout << "Enter urgency level (1 = Low, 2 = Medium, 3 = High): ";
    cin >> priority;

    urgentCalls.push({priority, name});
    cout << "Urgent call added for " << name << " (Priority " << priority << ").\n";
}

void processNextCall() {
    if (!urgentCalls.empty()) {
        pair<int, string> current = urgentCalls.top();
        urgentCalls.pop();
        string record = current.second + " (Urgent - Priority " + to_string(current.first) + ")";
        cout << "Processing: " << record << "\n";
        resolvedHistory.push(record);
    } 
    else if (!normalCalls.empty()) {
        string current = normalCalls.front();
        normalCalls.pop();
        string record = current + " (Normal Call)";
        cout << "Processing: " << record << "\n";
        resolvedHistory.push(record);
    } 
    else {
        cout << "No pending calls to process.\n";
    }
}

void viewResolvedHistory() {
    if (resolvedHistory.empty()) {
        cout << "No resolved calls yet.\n";
        return;
    }

    cout << "\n--- Recently Resolved Calls (Latest First) ---\n";
    stack<string> temp = resolvedHistory;
    while (!temp.empty()) {
        cout << "- " << temp.top() << "\n";
        temp.pop();
    }
}

void runIVR(int menuLevel) {
    int choice;

    if (menuLevel == 0) {
        cout << "\n--- Automated IVR System ---\n";
        cout << "1. Billing Support\n";
        cout << "2. Technical Support\n";
        cout << "0. Exit IVR\n";
        cout << "Select option: ";
        cin >> choice;

        if (choice == 1) runIVR(1);
        else if (choice == 2) runIVR(2);
        else if (choice == 0) {
            cout << "Exiting IVR...\n";
            return;
        } else {
            cout << "Invalid choice. Try again.\n";
            runIVR(0);
        }
    } 
    else if (menuLevel == 1) {
        cout << "\n[Billing Support]\n";
        cout << "1. Check Last Bill\n";
        cout << "2. Dispute a Charge\n";
        cout << "0. Go Back to Main IVR\n";
        cout << "Select option: ";
        cin >> choice;

        if (choice == 1) cout << ">> Your last bill has been sent via SMS.\n";
        else if (choice == 2) cout << ">> Billing dispute ticket created.\n";
        else if (choice == 0) {
            runIVR(0);
            return;
        }
        runIVR(1);
    } 
    else if (menuLevel == 2) {
        cout << "\n[Technical Support]\n";
        cout << "1. Internet Not Working\n";
        cout << "2. Reset Account Password\n";
        cout << "0. Go Back to Main IVR\n";
        cout << "Select option: ";
        cin >> choice;

        if (choice == 1) cout << ">> Please restart your router for 30 seconds.\n";
        else if (choice == 2) cout << ">> Password reset link sent to your email.\n";
        else if (choice == 0) {
            runIVR(0);
            return;
        }
        runIVR(2);
    }
}

int main() {
    int choice;

    do {
        cout << "\n===== Smart Customer Service System =====\n";
        cout << "1. Add Normal Call (Queue)\n";
        cout << "2. Add Urgent Call (Priority Queue)\n";
        cout << "3. Process Next Call\n";
        cout << "4. View Resolved History (Stack)\n";
        cout << "5. Launch Automated IVR (Recursion)\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addNormalCall(); break;
            case 2: addUrgentCall(); break;
            case 3: processNextCall(); break;
            case 4: viewResolvedHistory(); break;
            case 5: runIVR(0); break;
            case 6: cout << "Shutting down system...\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

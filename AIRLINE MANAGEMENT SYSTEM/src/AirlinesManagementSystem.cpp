#include <iostream>
#include <string>
using namespace std;

/*
   Airlines Management System
   Data Structure Used: Singly Linked List
*/

// ======================= STRUCTURES =======================

struct Flight {
    string flightNumber;
    string destination;
    string aircraftType;
    int departureTime;
    int duration;
    Flight* next;
};

struct Client {
    string name;
    string flightNumber;
    string ticketClass;
    Client* next;
};

// ======================= CLASS =======================

class AirlinesManagement {
private:
    Flight* flightHead;
    Client* clientHead;

    bool flightExists(string flightNum) {
        Flight* temp = flightHead;
        while (temp) {
            if (temp->flightNumber == flightNum)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void appendFlight(Flight* newFlight) {
        if (!flightHead) {
            flightHead = newFlight;
            return;
        }
        Flight* temp = flightHead;
        while (temp->next)
            temp = temp->next;
        temp->next = newFlight;
    }

    void appendClient(Client* newClient) {
        if (!clientHead) {
            clientHead = newClient;
            return;
        }
        Client* temp = clientHead;
        while (temp->next)
            temp = temp->next;
        temp->next = newClient;
    }

public:
    AirlinesManagement() {
        flightHead = NULL;
        clientHead = NULL;
    }

    // ================= ADD FLIGHT =================
    void addFlight(string flightNum, string dest, string aircraft, int depTime, int duration) {
        Flight* newFlight = new Flight();
        newFlight->flightNumber = flightNum;
        newFlight->destination = dest;
        newFlight->aircraftType = aircraft;
        newFlight->departureTime = depTime;
        newFlight->duration = duration;
        newFlight->next = NULL;

        appendFlight(newFlight);
        cout << "? Flight added successfully!\n";
    }

    // ================= REGISTER CLIENT =================
    void registerClient(string name, string flightNum, string ticketClass) {
        if (!flightExists(flightNum)) {
            cout << "? Flight does not exist!\n";
            return;
        }

        Client* newClient = new Client();
        newClient->name = name;
        newClient->flightNumber = flightNum;
        newClient->ticketClass = ticketClass;
        newClient->next = NULL;

        appendClient(newClient);
        cout << "? Client registered successfully!\n";
    }

    // ================= DELETE FLIGHT =================
    void deleteFlight(string flightNum) {
        Flight* temp = flightHead;
        Flight* prev = NULL;

        while (temp) {
            if (temp->flightNumber == flightNum) {
                if (prev == NULL)
                    flightHead = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "? Flight deleted successfully!\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "? Flight not found!\n";
    }

    // ================= DELETE CLIENT =================
    void deleteClient(string clientName) {
        Client* temp = clientHead;
        Client* prev = NULL;

        while (temp) {
            if (temp->name == clientName) {
                if (prev == NULL)
                    clientHead = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "? Client deleted successfully!\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "? Client not found!\n";
    }

    // ================= DISPLAY FLIGHTS =================
    void displayFlights() {
        if (!flightHead) {
            cout << "No flights available.\n";
            return;
        }

        cout << "\n===== FLIGHT LIST =====\n";
        Flight* temp = flightHead;
        while (temp) {
            cout << "Flight: " << temp->flightNumber
                 << " | Destination: " << temp->destination
                 << " | Aircraft: " << temp->aircraftType
                 << " | Departure: " << temp->departureTime
                 << " | Duration: " << temp->duration << " mins\n";
            temp = temp->next;
        }
    }

    // ================= DISPLAY CLIENTS =================
    void displayClients() {
        if (!clientHead) {
            cout << "No clients registered.\n";
            return;
        }

        cout << "\n===== CLIENT LIST =====\n";
        Client* temp = clientHead;
        while (temp) {
            cout << "Name: " << temp->name
                 << " | Flight: " << temp->flightNumber
                 << " | Class: " << temp->ticketClass << endl;
            temp = temp->next;
        }
    }

    // ================= GUI MENU =================
    void showMenu() {
        cout << "\n==============================\n";
        cout << "   AIRLINES MANAGEMENT GUI\n";
        cout << "==============================\n";
        cout << "1. Add Flight\n";
        cout << "2. Register Client\n";
        cout << "3. Delete Flight\n";
        cout << "4. Delete Client\n";
        cout << "5. Display Flights\n";
        cout << "6. Display Clients\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
    }
};

// ======================= MAIN =======================

int main() {
    AirlinesManagement system;
    int choice;

    // Default flights
    system.addFlight("FL101", "New York", "Boeing 737", 830, 360);
    system.addFlight("FL202", "London", "Airbus A320", 1430, 420);

    do {
        system.showMenu();
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string f, d, a;
            int t, dur;
            cout << "Flight Number: "; getline(cin, f);
            cout << "Destination: "; getline(cin, d);
            cout << "Aircraft: "; getline(cin, a);
            cout << "Departure Time: "; cin >> t;
            cout << "Duration: "; cin >> dur;
            system.addFlight(f, d, a, t, dur);
        }
        else if (choice == 2) {
            string n, f, c;
            cout << "Client Name: "; getline(cin, n);
            cout << "Flight Number: "; getline(cin, f);
            cout << "Ticket Class: "; getline(cin, c);
            system.registerClient(n, f, c);
        }
        else if (choice == 3) {
            string f;
            cout << "Enter Flight Number to Delete: ";
            getline(cin, f);
            system.deleteFlight(f);
        }
        else if (choice == 4) {
            string n;
            cout << "Enter Client Name to Delete: ";
            getline(cin, n);
            system.deleteClient(n);
        }
        else if (choice == 5) system.displayFlights();
        else if (choice == 6) system.displayClients();
        else if (choice == 7) cout << "Exiting system...\n";
        else cout << "Invalid choice!\n";

    } while (choice != 7);

    return 0;
}


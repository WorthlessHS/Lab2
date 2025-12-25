#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

enum RoomType { STANDARD = 1, DELUXE, SUITE };

string roomTypeToString(RoomType type) {
    switch (type) {
    case STANDARD: return "Standard";
    case DELUXE: return "Deluxe";
    case SUITE: return "Suite";
    default: return "Unknown";
    }
}

class Room {
    int id;
    RoomType type;
    double price;
    bool occupied;
public:
    Room(int id, RoomType type, double price)
        : id(id), type(type), price(price), occupied(false) {}

    int getId() const { return id; }
    double getPrice() const { return price; }
    RoomType getType() const { return type; }
    bool isOccupied() const { return occupied; }

    void occupy() { occupied = true; }
    void freeRoom() { occupied = false; }

    void showInfo() const {
        cout << "Room ID: " << id
            << " | Type: " << roomTypeToString(type)
            << " | Price: " << price
            << " | Status: " << (occupied ? "Occupied" : "Available") << endl;
    }

    ~Room() {
        cout << "Releasing memory for room " << id << endl;
    }
};

class Client {
    string surname;
    int roomId;
public:
    Client(string surname, int roomId) : surname(surname), roomId(roomId) {}

    string getSurname() const { return surname; }
    int getRoomId() const { return roomId; }

    void showInfo() const {
        cout << "Client: " << surname << ", Room: " << roomId << endl;
    }

    ~Client() {
        cout << "Deleting client data: " << surname << endl;
    }
};

class Hotel {
    vector<Room> rooms;
    vector<Client> clients;
public:
    bool roomExists(int id) const {
        for (const auto& room : rooms)
            if (room.getId() == id)
                return true;
        return false;
    }

    void addRoom(int id, RoomType type, double price) {
        if (roomExists(id)) {
            cout << "Room with this ID already exists. Please use a unique ID.\n";
            return;
        }
        rooms.emplace_back(id, type, price);
        cout << "Room " << id << " added successfully.\n";
    }

    void registerClient(const string& surname, int roomId) {
        for (auto& room : rooms) {
            if (room.getId() == roomId) {
                if (room.isOccupied()) {
                    cout << "The room is already occupied.\n";
                    return;
                }
                room.occupy();
                clients.emplace_back(surname, roomId);
                cout << "Client " << surname << " checked into room " << roomId << endl;
                return;
            }
        }
        cout << "No such room exists.\n";
    }

    void checkOutClient(const string& surname) {
        for (size_t i = 0; i < clients.size(); ++i) {
            if (clients[i].getSurname() == surname) {
                int roomId = clients[i].getRoomId();
                for (auto& room : rooms) {
                    if (room.getId() == roomId) {
                        room.freeRoom();
                        cout << "Client " << surname << " has checked out from room " << roomId << endl;
                        break;
                    }
                }
                clients.erase(clients.begin() + i);
                return;
            }
        }
        cout << "Client not found.\n";
    }

    void showFreeRooms() const {
        cout << "\nAvailable rooms:\n";
        bool found = false;
        for (const auto& room : rooms) {
            if (!room.isOccupied()) {
                room.showInfo();
                found = true;
            }
        }
        if (!found) cout << "No available rooms.\n";
    }

    void showClientCost(const string& surname) const {
        for (const auto& client : clients) {
            if (client.getSurname() == surname) {
                int id = client.getRoomId();
                for (const auto& room : rooms) {
                    if (room.getId() == id) {
                        cout << "Cost of stay for " << surname
                            << ": " << room.getPrice() << " USD.\n";
                        return;
                    }
                }
            }
        }
        cout << "Client not found.\n";
    }

    void showAllRooms() const {
        cout << "\nAll rooms:\n";
        for (const auto& room : rooms)
            room.showInfo();
    }

    ~Hotel() {
        cout << "Closing the hotel. Releasing resources...\n";
    }
};

int safeIntInput(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal)
            return value;
        cout << "Input error! Try again (range: " << minVal << " - " << maxVal << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double safeDoubleInput(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal)
            return value;
        cout << "Input error! Try again (range: " << minVal << " - " << maxVal << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    Hotel hotel;
    int choice;

    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Add a room\n";
        cout << "2. Show all rooms\n";
        cout << "3. Register a client \n";
        cout << "4. Show available rooms\n";
        cout << "5. Show client stay cost\n";
        cout << "6. Check out a client\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
        case 1: {
            int id = safeIntInput("Enter room ID: ", 1, 9999);
            int t = safeIntInput("Enter type (1-Standard, 2-Deluxe, 3-Suite): ", 1, 3);
            double price = safeDoubleInput("Enter price: ", 0.0, 100000.0);
            hotel.addRoom(id, static_cast<RoomType>(t), price);
            break;
        }
        case 2:
            hotel.showAllRooms();
            break;
        case 3: {
            string surname;
            cout << "Enter client name: ";
            cin >> surname;
            int id = safeIntInput("Enter room ID: ", 1, 9999);
            hotel.registerClient(surname, id);
            break;
        }
        case 4:
            hotel.showFreeRooms();
            break;
        case 5: {
            string surname;
            cout << "Enter client name: ";
            cin >> surname;
            hotel.showClientCost(surname);
            break;
        }
        case 6: {
            string surname;
            cout << "Enter client name to check out: ";
            cin >> surname;
            hotel.checkOutClient(surname);
            break;
        }
        case 0:
            cout << "Exiting the program...\n";
            break;
        default:
            cout << "Invalid menu item.\n";
        }
    } while (choice != 0);

    return 0;
}

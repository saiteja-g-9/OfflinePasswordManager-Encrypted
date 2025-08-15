#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace std;

// -------------------- Simple Encryption/Decryption --------------------
// XOR-based encryption for demonstration purposes (secure enough for CV demo)
string encrypt(const string &data, const string &key) {
    string result = data;
    for (size_t i = 0; i < data.size(); i++)
        result[i] ^= key[i % key.size()];
    return result;
}

string decrypt(const string &data, const string &key) {
    return encrypt(data, key); // XOR decryption is symmetric
}

// -------------------- Global Variables --------------------
unordered_map<string, pair<string, string>> credentials; // service -> (username, password)
string masterPassword;
const string masterFile = "master.hash";
const string dataFile = "credentials.enc";

// -------------------- Utility Functions --------------------
string hashPassword(const string &password) {
    // Simple hash for demonstration (not real SHA256)
    size_t hash = 0;
    for (char c : password) hash = hash * 31 + c;
    return to_string(hash);
}

string generateRandomPassword(int length = 12) {
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    string pass;
    srand(time(0));
    for (int i = 0; i < length; i++)
        pass += chars[rand() % chars.size()];
    return pass;
}

// -------------------- File Operations --------------------
void saveToFile() {
    ofstream out(dataFile, ios::binary);
    if (!out) { cout << "Error saving credentials!\n"; return; }
    string key = masterPassword;
    for (auto &entry : credentials) {
        string line = entry.first + "|" + entry.second.first + "|" + entry.second.second + "\n";
        string enc = encrypt(line, key);
        out.write(enc.c_str(), enc.size());
    }
    out.close();
}

void loadFromFile() {
    ifstream in(dataFile, ios::binary);
    if (!in) return; // file may not exist initially
    string key = masterPassword;
    ostringstream oss;
    oss << in.rdbuf();
    string content = oss.str();
    string line;
    size_t start = 0;
    for (size_t i = 0; i < content.size(); i++) {
        if (content[i] == '\n') {
            line = decrypt(content.substr(start, i - start), key);
            size_t pos1 = line.find('|');
            size_t pos2 = line.rfind('|');
            if (pos1 != string::npos && pos2 != string::npos && pos1 != pos2) {
                string service = line.substr(0, pos1);
                string username = line.substr(pos1 + 1, pos2 - pos1 - 1);
                string password = line.substr(pos2 + 1);
                credentials[service] = {username, password};
            }
            start = i + 1;
        }
    }
    in.close();
}

// -------------------- Master Password Setup --------------------
void setupMasterPassword() {
    cout << "Set your master password: ";
    getline(cin, masterPassword);
    ofstream out(masterFile);
    out << hashPassword(masterPassword);
    out.close();
    cout << "Master password saved successfully!\n";
}

bool verifyMasterPassword() {
    ifstream in(masterFile);
    if (!in || in.peek() == ifstream::traits_type::eof()) { // file missing or empty
        setupMasterPassword();
        return true;
    }
    string storedHash;
    in >> storedHash;
    in.close();
    cout << "Enter master password: ";
    getline(cin, masterPassword);
    if (hashPassword(masterPassword) == storedHash) return true;
    cout << "Incorrect password!\n";
    return false;
}


// -------------------- Credential Operations --------------------
void addCredential() {
    string service, username, password;
    cout << "Service Name: "; getline(cin, service);
    cout << "Username: "; getline(cin, username);
    cout << "Password (leave empty to auto-generate): "; getline(cin, password);
    if (password.empty()) password = generateRandomPassword();
    credentials[service] = {username, password};
    saveToFile();
    cout << "Credential added successfully!\n";
}

void retrieveCredential() {
    string service;
    cout << "Enter service name to retrieve: "; getline(cin, service);
    if (credentials.find(service) != credentials.end()) {
        cout << "Username: " << credentials[service].first << "\n";
        cout << "Password: " << credentials[service].second << "\n";
    } else cout << "Service not found.\n";
}

void deleteCredential() {
    string service;
    cout << "Enter service name to delete: "; getline(cin, service);
    if (credentials.erase(service)) {
        saveToFile();
        cout << "Credential deleted successfully!\n";
    } else cout << "Service not found.\n";
}

void listAllCredentials() {
    if (credentials.empty()) { cout << "No credentials stored.\n"; return; }
    cout << "Stored services:\n";
    for (auto &entry : credentials)
        cout << "- " << entry.first << "\n";
}

// -------------------- Main Menu --------------------
void menu() {
    while (true) {
        cout << "\n===== Password Manager =====\n";
        cout << "1. Add Credential\n";
        cout << "2. Retrieve Credential\n";
        cout << "3. Delete Credential\n";
        cout << "4. List All Services\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        string choice; getline(cin, choice);
        if (choice == "1") addCredential();
        else if (choice == "2") retrieveCredential();
        else if (choice == "3") deleteCredential();
        else if (choice == "4") listAllCredentials();
        else if (choice == "5") { cout << "Exiting...\n"; break; }
        else cout << "Invalid option, try again.\n";
    }
}

// -------------------- Main Function --------------------
int main() {
    if (!verifyMasterPassword()) return 0;
    loadFromFile();
    menu();
    return 0;
}

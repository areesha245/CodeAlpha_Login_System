/*
    Login and Registration System
    Developed as part of CodeAlpha Internship
    Language: C++

    How it works:
    - User credentials are saved in "users.txt"
    - Each line in the file: username:password
    - Password is stored using a simple encode for basic security
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
string encodePassword(string password) {
    string encoded = password;
    for (int i = 0; i < (int)encoded.length(); i++) {
        encoded[i] = encoded[i] + 3;  // shift each character
    }
    return encoded;
}
bool userExists(string username) {
    ifstream file("users.txt");
    if (!file) return false;  // file doesn't exist yet = no users
    string line;
    while (getline(file, line)) {
        string storedUser = line.substr(0, line.find(':'));
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}
void registerUser() {
    string username, password, confirmPassword;
    cout << "\n--- Register ---" << endl;
    // Get username
    cout << "Enter username: ";
    cin >> username;
    // Username must be at least 3 characters
    if (username.length() < 3) {
        cout << "Username must be at least 3 characters long." << endl;
        return;
    }
    // Check for duplicate username
    if (userExists(username)) {
        cout << "Username already taken. Please choose another." << endl;
        return;
    }
    // Get password
    cout << "Enter password: ";
    cin >> password;
    // Password must be at least 4 characters
    if (password.length() < 4) {
        cout << "Password must be at least 4 characters long." << endl;
        return;
    }
    // Confirm password
    cout << "Confirm password: ";
    cin >> confirmPassword;
    if (password != confirmPassword) {
        cout << "Passwords do not match. Registration failed." << endl;
        return;
    }
    // Save to file
    ofstream file("users.txt", ios::app); 
    // append mode
    if (!file) {
        cout << "Error: Could not open file for saving." << endl;
        return;
    }
    string encoded = encodePassword(password);
    file << username << ":" << encoded << endl;
    file.close();
    cout << "Registration successful! You can now log in." << endl;
}
// Login an existing user
void loginUser() {
    string username, password;
    cout << "\n--- Login ---" << endl;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    // Check if user exists first
    if (!userExists(username)) {
        cout << "Username not found. Please register first." << endl;
        return;
    }
    // Now verify the password
    string encoded = encodePassword(password);
    ifstream file("users.txt");
    if (!file) {
        cout << "Error: Could not open users file." << endl;
        return;
    }
    string line;
    bool loginSuccess = false;
    while (getline(file, line)) {
        string storedUser = line.substr(0, line.find(':'));
        string storedPass = line.substr(line.find(':') + 1);

        if (storedUser == username && storedPass == encoded) {
            loginSuccess = true;
            break;
        }
    }
    file.close();
    if (loginSuccess) {
        cout << "Login successful! Welcome, " << username << "!" << endl;
    }
    else {
        cout << "Incorrect password. Please try again." << endl;
    }
}
// Main menu-
int main() {
    int choice;
    cout << "===============================" << endl;
    cout << "  Login and Registration System" << endl;
    cout << "===============================" << endl;
    while (true) {
        cout << "\n1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            registerUser();
        }
        else if (choice == 2) {
            loginUser();
        }
        else if (choice == 3) {
            cout << "Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1, 2, or 3." << endl;
        }
    }
    return 0;
}

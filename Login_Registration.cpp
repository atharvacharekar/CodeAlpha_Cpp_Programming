
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>

using namespace std;

const string FILE_NAME = "users.txt";
const int SALT_SIZE = 16;
const int HASH_SIZE = 32;
const int ITERATIONS = 100000;

// Convert binary data into hexadecimal string
string toHex(const unsigned char* data, int length) {
    stringstream ss;

    for (int i = 0; i < length; i++) {
        ss << hex << setw(2) << setfill('0')
           << (int)data[i];
    }

    return ss.str();
}

// Convert hexadecimal string into binary data
bool fromHex(const string& hex, unsigned char* output,
             int length) {
    if (hex.length() != length * 2) {
        return false;
    }

    for (int i = 0; i < length; i++) {
        unsigned int value;

        stringstream ss;
        ss << hex.substr(i * 2, 2);

        if (!(ss >> std::hex >> value)) {
            return false;
        }

        output[i] = static_cast<unsigned char>(value);
    }

    return true;
}

// Generate a secure random salt
bool generateSalt(unsigned char* salt) {
    return RAND_bytes(salt, SALT_SIZE) == 1;
}

// Generate secure password hash using PBKDF2
bool hashPassword(const string& password,
                  const unsigned char* salt,
                  unsigned char* hash) {

    return PKCS5_PBKDF2_HMAC(
        password.c_str(),
        static_cast<int>(password.length()),
        salt,
        SALT_SIZE,
        ITERATIONS,
        EVP_sha256(),
        HASH_SIZE,
        hash
    ) == 1;
}

// Check whether username already exists
bool userExists(const string& username) {
    ifstream file(FILE_NAME);

    string savedUsername, salt, savedHash;

    while (file >> savedUsername >> salt >> savedHash) {
        if (savedUsername == username) {
            return true;
        }
    }

    return false;
}

// Registration Function
void registerUser() {
    string username, password;

    unsigned char salt[SALT_SIZE];
    unsigned char passwordHash[HASH_SIZE];

    cout << "\n===== REGISTRATION =====\n";

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    // Validate username and password
    if (username.length() < 3 ||
        username.length() > 20 ||
        password.length() < 8) {

        cout << "\nInvalid username or password!\n";
        cout << "Username must be 3-20 characters.\n";
        cout << "Password must contain at least 8 characters.\n";

        return;
    }

    // Check duplicate username
    if (userExists(username)) {
        cout << "\nUsername already exists!\n";
        return;
    }

    // Generate salt
    if (!generateSalt(salt)) {
        cout << "\nError generating secure salt!\n";
        return;
    }

    // Generate password hash
    if (!hashPassword(password, salt, passwordHash)) {
        cout << "\nError generating password hash!\n";
        return;
    }

    // Store username, salt and hash in file
    ofstream file(FILE_NAME, ios::app);

    if (!file) {
        cout << "\nError opening file!\n";
        return;
    }

    file << username << " "
         << toHex(salt, SALT_SIZE) << " "
         << toHex(passwordHash, HASH_SIZE) << endl;

    if (!file) {
        cout << "\nError saving user details!\n";
        return;
    }

    file.close();

    cout << "\nRegistration successful!\n";
}

// Login Function
void loginUser() {
    string username, password;

    string savedUsername, savedSalt, savedHash;

    unsigned char salt[SALT_SIZE];
    unsigned char storedHash[HASH_SIZE];
    unsigned char enteredHash[HASH_SIZE];

    cout << "\n===== LOGIN =====\n";

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo registered users found!\n";
        return;
    }

    // Read saved credentials
    while (file >> savedUsername >> savedSalt >> savedHash) {

        if (savedUsername == username) {

            file.close();

            // Convert saved salt and hash
            if (!fromHex(savedSalt, salt, SALT_SIZE) ||
                !fromHex(savedHash, storedHash, HASH_SIZE)) {

                cout << "\nInvalid stored credentials!\n";
                return;
            }

            // Generate hash for entered password
            if (!hashPassword(password, salt, enteredHash)) {
                cout << "\nError verifying password!\n";
                return;
            }

            // Compare password hashes securely
            if (CRYPTO_memcmp(enteredHash,
                              storedHash,
                              HASH_SIZE) == 0) {

                cout << "\nLogin successful!\n";
                cout << "Welcome, " << username << "!\n";

            } else {
                cout << "\nIncorrect password!\n";
            }

            return;
        }
    }

    file.close();

    cout << "\nUsername not found!\n";
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n================================\n";
        cout << "   LOGIN AND REGISTRATION SYSTEM\n";
        cout << "================================\n";

        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";

        cout << "================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(10000, '\n');

            continue;
        }

        switch (choice) {

            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}

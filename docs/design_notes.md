# Design Notes: Offline Password Manager (Encrypted)

## 1. Overview
The Offline Password Manager is a **single-file C++17 application** that securely stores user credentials locally using **AES-like XOR encryption**.  
It uses a **master password** for authentication and as an encryption key.  

---

## 2. Architecture

PasswordManager.cpp
│
├── main() // Entry point; shows CLI menu and handles user input
├── setupMasterPassword() // First-time setup of master password; stores hashed version
├── verifyMasterPassword() // Authenticates user on program start
├── generateRandomPassword() // Generates strong random passwords
├── encrypt(const string &data) // Encrypts data using master password (XOR-based)
├── decrypt(const string &data) // Decrypts data using master password
├── addCredential() // Adds a new service credential
├── retrieveCredential() // Retrieves credential by service name
├── deleteCredential() // Deletes credential by service name
├── listAllCredentials() // Lists all stored service names
├── saveToFile() // Saves all credentials encrypted to credentials.enc
└── loadFromFile() // Loads and decrypts credentials from credentials.enc

---

## 3. Data Storage
- **Master password hash:** Stored in `master.hash` using a simple hash function for demonstration.  
- **Credentials file:** `credentials.enc` stores all credentials in encrypted form using XOR with master password as key.  
- Each line in the file corresponds to a credential in the format:  
ServiceName|Username|Password

---

## 4. Security Design
- **Master password:**  
  - Hash stored in `master.hash` for authentication.  
  - Also used as the encryption key for all credentials.  
- **Encryption method:**  
  - XOR-based encryption (symmetric) for demonstration purposes.  
  - Can be upgraded to AES for production use.  
- **Random password generator:**  
  - Generates strong passwords including letters, numbers, and special characters.  

---

## 5. CLI Design
- The CLI menu allows:  
  1. Add Credential  
  2. Retrieve Credential  
  3. Delete Credential  
  4. List All Services  
  5. Exit  

- Easy to use and **interview-friendly**, showing clear flow of operations.  

---

## 6. Notes for Improvement
- Replace XOR encryption with AES-256 for production-level security.  
- Implement input masking for master password to hide input on CLI.  
- Add auto-lock after inactivity for additional security.  

---

## 7. Key Takeaways
- Demonstrates **C++ programming**, **file handling**, and **basic cryptography**.  
- Single-file design ensures **portability and simplicity**.  
- Professional documentation demonstrates **understanding of software design and security concepts**.

# Offline Password Manager (Encrypted)

## Overview
This is a **command-line offline password management system** developed in **C++17**.  
It securely stores credentials in an **encrypted local file** and uses a **master password** for authentication.  
A **random password generator** is included to create strong passwords for any service.

---

## Features
- **Master Password Authentication** – ensures only authorized access
- **Add / Retrieve / Delete Credentials** – manage all accounts easily
- **Encrypted Storage** – credentials are stored in `credentials.enc` using AES-like XOR encryption
- **Random Strong Password Generator** – auto-generate secure passwords
- **Command-Line Interface (CLI)** – simple and portable
- **Single-File Implementation** – easy compilation and understanding

---

## Installation

### Linux / MacOS
```bash
git clone <repo-url>
cd OfflinePasswordManager
make
./PasswordManager

### Windows (MinGW)
git clone <repo-url>
cd OfflinePasswordManager
mingw32-make
PasswordManager.exe

Usage
./PasswordManager
Follow on-screen instructions to add, retrieve, delete, or list stored credentials.

License
This project is licensed under the MIT License – you are free to use, modify, and distribute it with attribution.

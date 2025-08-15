# Demo Screenshots: Offline Password Manager

This folder contains screenshots demonstrating the functionality of the Offline Password Manager (Encrypted). 

---

## 1️⃣ Master Password Setup
- On first run, the program prompts for a master password.
- Example:
Set your master password: MyMaster123!
Master password saved successfully!

---

## 2️⃣ CLI Menu
- After authentication, the main menu is displayed:

===== Password Manager =====
1. Add Credential
2. Retrieve Credential
3. Delete Credential
4. List All Services
5. Exit
Choose an option:

---

## 3️⃣ Adding a Credential
- Add a new service with username and password (or auto-generate password):
Service Name: Gmail
Username: saiteja.g@example.com
Password (leave empty to auto-generate):
Credential added successfully!

---

## 4️⃣ Listing All Services
- Shows all stored service names without revealing passwords:
Stored services:
- Gmail

---

## 5️⃣ Retrieving a Credential
- Retrieve credentials for a specific service:
Enter service name to retrieve: Gmail
Username: saiteja.g@example.com
Password: jK8#pL9vWzR! <- auto-generated password

---

## 6️⃣ Deleting a Credential
- Delete a credential by service name:
Enter service name to delete: GitHub
Credential deleted successfully!

---

## 7️⃣ Exiting the Program
- Select **5** from the main menu:
Exiting...
> ✅ All credentials remain safely encrypted in `credentials.enc`.

# ATM System Client Management (C++)

A simple, secure, and fully functional **ATM System Console Application** built using C++. The application simulates a real automated teller machine where clients can log in using their account numbers and PIN codes, perform financial transactions, and have their balances updated instantly in a backend flat-file database (`Clients.txt`).

---

## 🖥️ ATM Main Menu Options

Once the client successfully logs into the system, they are presented with a secure dashboard containing the following interactive operations:

1.  **[1] Quick Withdraw:** Provides a fast, one-click withdrawal interface with pre-defined cash amounts ranging from 20 to 1000 credits to speed up everyday transactions.
2.  **[2] Normal Withdraw:** Allows the client to enter a custom amount to withdraw, featuring built-in smart validation rules (such as checking if the balance is sufficient and ensuring the entered amount is a multiple of 5).
3.  **[3] Deposit:** Enables clients to securely deposit custom positive funds instantly into their account balance.
4.  **[4] Check Balance:** A dedicated screen to securely review the current real-time account balance without initiating any transaction.
5.  **[5] Logout:** Securely logs the current client out of the session and returns back to the main Login screen for the next user.

---

## 🚀 Features

*   **Secure Authentication:** Validates clients against credentials stored in a dedicated file database.
*   **Persistent Data Storage:** Uses custom parsing logic to read/write records separated by specific delimiters (`#//#`), ensuring immediate updates upon transactions.
*   **Transaction Confirmation:** Prompts users for confirmation before completing financial changes to prevent accidental operations.
*   **Dynamic Data Handlers:** Implements dynamic parsing vectors to handle multiple clients smoothly and efficiently.

---

## 🛠️ Built With

*   **Language:** C++
*   **Database:** Flat File (`Clients.txt`)
*   **Concepts Used:** Data Structures (`struct`), Enumerations (`enum`), File Stream Handling (`fstream`), Vectors (`std::vector`), and String Parsing.

---

## 📂 File Format (`Clients.txt`)

The system handles data dynamically utilizing a unique string delimiter `#//#`. Make sure to create a `Clients.txt` in the same directory as the executable with the following format:

```text
ACC100#//#1234#//#John Doe#//#0912345678#//#5000.000000
ACC200#//#5678#//#Jane Doe#//#0987654321#//#250.500000
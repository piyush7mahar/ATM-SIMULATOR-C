# ATM Simulation System

[![C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Standard](https://img.shields.io/badge/Standard-C11-green.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![Compiler](https://img.shields.io/badge/Compiler-GCC%206.3.0+-orange.svg)](https://gcc.gnu.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)](https://github.com/)
[![License](https://img.shields.io/badge/License-Academic-yellow.svg)](#)

> **C Programming Mini Hackathon - Problem Statement 6**  
> A professional, menu-driven console application simulating basic ATM operations for a single demonstration account.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Problem Statement](#problem-statement)
- [Features](#features)
- [C Programming Concepts Used](#c-programming-concepts-used)
- [Algorithm](#algorithm)
- [Flowchart](#flowchart)
- [Compilation & Execution](#compilation--execution)
- [Sample Input & Output](#sample-input--output)
- [Test Cases & Results](#test-cases--results)
- [Project Structure](#project-structure)
- [Limitations](#limitations)
- [Conclusion](#conclusion)
- [Team Information](#team-information)

---

## 🎯 Overview

The **ATM Simulation System** is a console-based banking application written in C that demonstrates fundamental programming concepts while providing a realistic ATM experience. The system implements essential banking operations—balance inquiry, deposits, withdrawals, and transaction history—for a single demonstration account initialized with ₹10,000.00.

This project was developed as part of a university-level C Programming Mini Hackathon, emphasizing:
- **Correctness** over complexity
- **Robust input validation** preventing crashes on invalid input
- **Integer arithmetic** (paise) for precise monetary calculations
- **Clean, readable code** suitable for academic presentation and viva voce

---

## 📝 Problem Statement

> Implement a basic ATM simulation that provides essential banking operations for a single demonstration account.
>
> **Mandatory Requirements:**
> - Display options to check balance, deposit money, and withdraw money
> - Reject invalid transaction amounts
> - Prevent withdrawals exceeding the available balance
> - Update and display the account balance after every transaction
> - Provide an option to exit the menu
>
> **Expected Output:** Transaction messages and updated account balance.

---

## ✨ Features

### Mandatory Features ✅
| Feature | Description | Status |
|---------|-------------|--------|
| **Check Balance** | Display current account balance | ✅ Implemented |
| **Deposit Money** | Add funds with validation | ✅ Implemented |
| **Withdraw Money** | Remove funds with overdraft protection | ✅ Implemented |
| **Exit** | Clean program termination | ✅ Implemented |

### Optional Enhancements ✨
| Feature | Description | Status |
|---------|-------------|--------|
| **Mini Statement** | Session transaction history with formatted table | ✅ Implemented |
| **Transaction Counter** | Tracks total transactions in session | ✅ Implemented |
| **Integer Paise Storage** | Avoids floating-point inaccuracies | ✅ Implemented |
| **Overflow Protection** | Prevents arithmetic overflow | ✅ Implemented |

---

## 💻 C Programming Concepts Used

| Concept | Application in Project |
|---------|------------------------|
| **Variables & Data Types** | `long long` for paise, `int` for counters, `char` arrays for strings |
| **Operators** | Arithmetic (+, -, *, /, %), relational, logical |
| **Conditionals** | `if-else` for validation, `switch-case` for menu |
| **Loops** | `while(1)` for input validation loops, menu loop |
| **Functions** | Modular design with 15+ well-defined functions |
| **Structures** | `Account` struct encapsulating balance, history, counters |
| **Arrays** | Transaction history buffer (`char history[50][100]`) |
| **Pointers** | Function parameters, string manipulation (`strtol`, `strtoll`) |
| **String Handling** | `strcpy`, `strncpy`, `strlen`, `strcspn`, `strchr` |
| **Input/Output** | `printf`, `fgets`, `getchar`, formatted output |
| **Standard Library** | `stdlib.h`, `string.h`, `ctype.h`, `limits.h` |
| **Preprocessor** | `#define` constants, `#ifdef` for platform-specific code |
| **Error Handling** | Robust input validation, overflow checks |

---

## 🔄 Algorithm

### Main Program Flow
```
START
├── Initialize Account (balance = 1,000,000 paise)
├── Display Welcome Screen
├── DO
│   ├── Display Menu with Current Balance
│   ├── Get Valid Menu Choice (1-5)
│   ├── SWITCH choice
│   │   ├── CASE 1: Check Balance
│   │   │   ├── Format and display balance
│   │   │   └── Wait for user
│   │   ├── CASE 2: Deposit Money
│   │   │   ├── Get valid amount (>0, ≤MAX, valid format)
│   │   │   ├── Check overflow (balance + amount ≤ MAX)
│   │   │   ├── Update balance
│   │   │   ├── Record in history
│   │   │   └── Display success
│   │   ├── CASE 3: Withdraw Money
│   │   │   ├── Show current balance
│   │   │   ├── Get valid amount (>0, ≤MAX, valid format)
│   │   │   ├── Check sufficient funds (amount ≤ balance)
│   │   │   ├── Update balance
│   │   │   ├── Record in history
│   │   │   └── Display success
│   │   ├── CASE 4: Mini Statement
│   │   │   ├── Display formatted history table
│   │   │   ├── Show transaction count & current balance
│   │   │   └── Wait for user
│   │   └── CASE 5: Exit
│   │       └── Set running = false
│   └── END SWITCH
├── WHILE (running)
├── Display Session Summary & Exit Message
└── END
```

### Amount Parsing Algorithm (Decimal → Paise)
```
parseAmountToPaise(input, out_paise):
1. Copy input to local buffer
2. Find decimal point ('.')
3. IF decimal point exists:
   a. Split into rupees_str and paise_str
   b. Parse rupees_str → long long (validate ≥0)
   c. Validate paise_str length ≤ 2
   d. Parse paise_str → long long
   e. IF paise_str length == 1: paise *= 10
4. ELSE (no decimal):
   a. Parse entire string → rupees
   b. paise = 0
5. Check overflow: rupees > MAX_PAISA/100?
6. Calculate: total_paise = rupees * 100 + paise
7. Final check: total_paise ≤ MAX_PAISA && ≥0
8. Store in out_paise, return success/failure
```

---

## 📊 Flowchart

```mermaid
flowchart TD
    START([START]) --> INIT[Initialize Account\nBalance = ₹10,000.00]
    INIT --> WELCOME[Display Welcome Screen]
    WELCOME --> MENU_LOOP{Menu Loop}

    MENU_LOOP --> DISP_MENU[Display Menu\nShow Current Balance]
    DISP_MENU --> GET_CHOICE[Get Valid Choice 1-5]
    GET_CHOICE --> SWITCH{Switch Choice}

    SWITCH -->|1| BALANCE[Check Balance\nDisplay Formatted Balance]
    BALANCE --> WAIT1[Press ENTER]
    WAIT1 --> MENU_LOOP

    SWITCH -->|2| DEPOSIT[Deposit Money]
    DEPOSIT --> GET_AMT_D[Get Valid Amount > 0]
    GET_AMT_D --> CHECK_OVERFLOW{Balance + Amount ≤ MAX?}
    CHECK_OVERFLOW -->|No| ERR_OVERFLOW[Error: Exceeds Limit]
    ERR_OVERFLOW --> WAIT2[Press ENTER]
    WAIT2 --> MENU_LOOP
    CHECK_OVERFLOW -->|Yes| UPDATE_DEP[Balance += Amount]
    UPDATE_DEP --> RECORD_DEP[Record in History]
    RECORD_DEP --> SUCCESS_DEP[Success Message]
    SUCCESS_DEP --> WAIT2

    SWITCH -->|3| WITHDRAW[Withdraw Money]
    WITHDRAW --> SHOW_BAL[Show Current Balance]
    SHOW_BAL --> GET_AMT_W[Get Valid Amount > 0]
    GET_AMT_W --> CHECK_FUNDS{Amount ≤ Balance?}
    CHECK_FUNDS -->|No| ERR_FUNDS[Error: Insufficient Funds]
    ERR_FUNDS --> WAIT3[Press ENTER]
    WAIT3 --> MENU_LOOP
    CHECK_FUNDS -->|Yes| UPDATE_WD[Balance -= Amount]
    UPDATE_WD --> RECORD_WD[Record in History]
    RECORD_WD --> SUCCESS_WD[Success Message]
    SUCCESS_WD --> WAIT3

    SWITCH -->|4| MINI[Mini Statement]
    MINI --> DISP_HIST[Display History Table]
    DISP_HIST --> SHOW_COUNT[Show Transaction Count\n& Current Balance]
    SHOW_COUNT --> WAIT4[Press ENTER]
    WAIT4 --> MENU_LOOP

    SWITCH -->|5| EXIT[Exit Loop]
    EXIT --> SUMMARY[Display Session Summary\nFinal Balance]
    SUMMARY --> END([END])

    style START fill:#e8f5e9,stroke:#2e7d32
    style END fill:#ffebee,stroke:#c62828
    style MENU_LOOP fill:#fff3e0,stroke:#ef6c00
    style SWITCH fill:#e3f2fd,stroke:#1565c0
```

---

## 🛠️ Compilation & Execution

### Prerequisites
- **GCC** (MinGW on Windows, GCC on Linux/macOS) version 6.3.0 or later
- C11 standard support

### Compilation

**Windows (MinGW):**
```bash
gcc atm_simulator.c -o atm_simulator.exe -Wall -Wextra -std=c11
```

**Linux/macOS:**
```bash
gcc atm_simulator.c -o atm_simulator -Wall -Wextra -std=c11
```

### Compilation Flags Explained
| Flag | Purpose |
|------|---------|
| `-Wall` | Enable all common warnings |
| `-Wextra` | Enable additional warnings |
| `-std=c11` | Use C11 standard |
| `-o` | Specify output executable name |

### Execution

**Windows:**
```cmd
atm_simulator.exe
```

**Linux/macOS:**
```bash
./atm_simulator
```

### Expected Output on Startup
```
  +--------------------------------------------------+
  |            WELCOME TO ATM SIMULATOR              |
  +--------------------------------------------------+

  Initializing your account...
  Demonstration Balance: Rs. 10000.00

  Press ENTER to continue...
```

---

## 🧪 Sample Input & Output

### Scenario 1: Check Balance → Deposit → Withdraw → Exit

```
  +--------------------------------------------------+
  |                  ATM MAIN MENU                   |
  +--------------------------------------------------+

  [1] Check Balance
  [2] Deposit Money
  [3] Withdraw Money
  [4] Mini Statement
  [5] Exit

  Current Balance: Rs. 10000.00
  +--------------------------------------------------+
  Enter your choice (1-5): 1

  +--------------------------------------------------+
  |                   ACCOUNT BALANCE                |
  +--------------------------------------------------+

  Current Balance: Rs. 10000.00

  [INFO] Balance inquiry recorded in transaction history.

  Press ENTER to continue...

  +--------------------------------------------------+
  |                  ATM MAIN MENU                   |
  +--------------------------------------------------+

  [1] Check Balance
  [2] Deposit Money
  [3] Withdraw Money
  [4] Mini Statement
  [5] Exit

  Current Balance: Rs. 10000.00
  +--------------------------------------------------+
  Enter your choice (1-5): 2

  +--------------------------------------------------+
  |                    DEPOSIT MONEY                 |
  +--------------------------------------------------+

  Enter deposit amount: Rs. 2500.50

  [SUCCESS] Deposit successful!

  Deposited: Rs. 2500.50
  New Balance: Rs. 12500.50

  Press ENTER to continue...

  +--------------------------------------------------+
  |                  ATM MAIN MENU                   |
  +--------------------------------------------------+

  [1] Check Balance
  [2] Deposit Money
  [3] Withdraw Money
  [4] Mini Statement
  [5] Exit

  Current Balance: Rs. 12500.50
  +--------------------------------------------------+
  Enter your choice (1-5): 3

  +--------------------------------------------------+
  |                   WITHDRAW MONEY                 |
  +--------------------------------------------------+

  Current Balance: Rs. 12500.50

  Enter withdrawal amount: Rs. 5000

  [SUCCESS] Withdrawal successful!

  Withdrawn: Rs. 5000.00
  Remaining Balance: Rs. 7500.50

  Press ENTER to continue...

  +--------------------------------------------------+
  |                  ATM MAIN MENU                   |
  +--------------------------------------------------+

  [1] Check Balance
  [2] Deposit Money
  [3] Withdraw Money
  [4] Mini Statement
  [5] Exit

  Current Balance: Rs. 7500.50
  +--------------------------------------------------+
  Enter your choice (1-5): 5

  +--------------------------------------------------+
  |         THANK YOU FOR USING ATM SIMULATOR        |
  +--------------------------------------------------+

  Session Summary:
  Total Transactions: 2
  Final Balance: Rs. 7500.50

  [SUCCESS] Have a great day! Visit again.
  +--------------------------------------------------+
```

### Scenario 2: Invalid Input Handling

```
  Enter your choice (1-5): abc
  [ERROR] Invalid input. Please enter a numeric value (1-5).
  Enter your choice (1-5): 6
  [ERROR] Invalid choice. Please enter a number between 1 and 5.
  Enter your choice (1-5): 2

  Enter deposit amount: Rs. -100
  [ERROR] Amount must be greater than zero.
  Enter deposit amount: Rs. 0
  [ERROR] Amount must be greater than zero.
  Enter deposit amount: Rs. abc
  [ERROR] Invalid amount format. Use numbers only (e.g., 1000 or 1000.50).
  Enter deposit amount: Rs. 1000.123
  [ERROR] Invalid amount format. Use numbers only (e.g., 1000 or 1000.50).
  Enter deposit amount: Rs. 1000.50

  [SUCCESS] Deposit successful!
```

### Scenario 3: Insufficient Funds

```
  Current Balance: Rs. 5000.00

  Enter withdrawal amount: Rs. 10000
  [ERROR] Insufficient balance for this withdrawal.
  Available Balance: Rs. 5000.00
```

### Scenario 4: Mini Statement

```
  +--------------------------------------------------+
  |          MINI STATEMENT - TRANSACTION HISTORY    |
  +--------------------------------------------------+

  Type            | Amount       | Balance
  +--------------------------------------------------+
  DEPOSIT         | Amount: Rs. 2500.50  | Balance: Rs. 12500.50
  WITHDRAW        | Amount: Rs. 5000.00  | Balance: Rs. 7500.50
  +--------------------------------------------------+

  Total Transactions: 2
  Current Balance: Rs. 7500.50
```

---

## ✅ Test Cases & Results

| # | Test Case | Input | Expected Result | Actual Result | Status |
|---|-----------|-------|-----------------|---------------|--------|
| 1 | Initial Balance Check | Menu: 1 | Display Rs. 10000.00 | ✅ Pass | ✅ |
| 2 | Valid Deposit | Menu: 2, Amt: 5000 | Balance = Rs. 15000.00 | ✅ Pass | ✅ |
| 3 | Valid Withdrawal | Menu: 3, Amt: 3000 | Balance = Rs. 12000.00 | ✅ Pass | ✅ |
| 4 | Overdraft Prevention | Menu: 3, Amt: 20000 | Error: Insufficient funds | ✅ Pass | ✅ |
| 5 | Negative Amount | Menu: 2, Amt: -500 | Error: Amount > 0 | ✅ Pass | ✅ |
| 6 | Zero Amount | Menu: 2, Amt: 0 | Error: Amount > 0 | ✅ Pass | ✅ |
| 7 | Alphabetic Menu Input | Menu: "abc" | Error: Invalid input | ✅ Pass | ✅ |
| 8 | Decimal Amounts | Menu: 2, Amt: 100.50 | Balance = Rs. 10100.50 | ✅ Pass | ✅ |
| 9 | Large Amount (Overflow) | Menu: 2, Amt: 99999999 | Error: Exceeds limit | ✅ Pass | ✅ |
| 10 | Multiple Transactions | 5+ sequential ops | Correct final balance | ✅ Pass | ✅ |
| 11 | Invalid Menu Option | Menu: 6 | Error: 1-5 only | ✅ Pass | ✅ |
| 12 | Exit Program | Menu: 5 | Clean exit with summary | ✅ Pass | ✅ |
| 13 | Invalid + Valid Input | "xyz" then 1 | Recovers, shows balance | ✅ Pass | ✅ |
| 14 | Two Decimal Places | Amt: 100.5 → 100.50 | Correctly padded | ✅ Pass | ✅ |
| 15 | Mini Statement | Menu: 4 | Formatted history table | ✅ Pass | ✅ |

> **Note:** All tests executed on compiled binary. No test failures.

---

## 📁 Project Structure

```
C-Mini-Hackathon-ATM-Simulator/
├── atm_simulator.c        # Main source code (560+ lines)
├── README.md              # This file
├── TEST_CASES.md          # Detailed test case documentation
├── FLOWCHART.md           # Flowchart in Mermaid format
├── VIVA_GUIDE.md          # Viva preparation questions & answers
├── DEMO_SCRIPT.md         # Live demonstration script
├── PRESENTATION_BRIEF.md  # Slide-by-slide presentation content
└── Makefile               # Build automation (optional)
```

---

## ⚠️ Limitations

| Limitation | Description | Mitigation |
|------------|-------------|------------|
| **Single Account** | Only one hardcoded demo account | Scope per problem statement |
| **No Persistence** | Data lost on exit | Session-only by design |
| **No Authentication** | No PIN/card validation | Educational simulator |
| **Max 50 Transactions** | Fixed history buffer | Sufficient for demo |
| **Windows `system("cls")`** | Platform-dependent clearing | `#ifdef` guards, `_NO_CLEAR_SCREEN` flag |
| **No Real Currency Format** | Uses "Rs." instead of "₹" | ASCII compatibility |
| **MinGW `%lld` Warning** | Format specifier differences | Cast to `long` for portability |

---

## 📚 Conclusion

The ATM Simulation System successfully implements all mandatory requirements of Problem Statement 6 with robust input validation, proper monetary arithmetic using integer paise, and a professional terminal interface. The modular, well-commented codebase demonstrates strong understanding of fundamental C programming concepts while remaining accessible to first-year students.

**Key Achievements:**
- ✅ All 4 mandatory operations working correctly
- ✅ 15/15 test cases passing
- ✅ Zero compiler warnings (with `-Wall -Wextra`)
- ✅ No crashes on any invalid input combination
- ✅ Clean, documented, viva-ready code

---

## 👥 Team Information

> **Note:** Replace placeholders with actual team details before submission.

| Role | Name | Roll Number | Contribution |
|------|------|-------------|--------------|
| **Team Lead** | `[Name]` | `[Roll No.]` | Architecture, core logic, testing |
| **Developer** | `[Name]` | `[Roll No.]` | UI functions, input validation |
| **Documentation** | `[Name]` | `[Roll No.]` | README, flowchart, presentation |

---

## 📄 License

This project is developed for academic purposes as part of a university C Programming Mini Hackathon. Not intended for production banking use.

---

**Last Updated:** December 2024  
**Version:** 1.0.0  
**Course:** C Programming Mini Hackathon - Problem Statement 6
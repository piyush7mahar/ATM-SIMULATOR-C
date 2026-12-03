# ATM Simulator - Live Demonstration Script

**Project:** C Mini Hackathon - ATM Simulation System  
**Duration:** 5-7 minutes  
**Audience:** Faculty evaluators  
**Goal:** Demonstrate all mandatory + optional features clearly

---

## 🎬 Demo Overview

| Phase | Duration | Focus |
|-------|----------|-------|
| 1. Launch & Welcome | 30 sec | Professional startup |
| 2. Balance Check | 30 sec | Mandatory feature |
| 3. Deposit | 45 sec | Mandatory + validation |
| 4. Withdrawal | 45 sec | Mandatory + overdraft protection |
| 5. Error Handling | 60 sec | Robustness showcase |
| 6. Mini Statement | 45 sec | Optional enhancement |
| 7. Exit & Summary | 30 sec | Clean termination |

**Total: ~5 minutes**

---

## 🖥️ Pre-Demo Setup

```bash
# 1. Compile (if not already done)
gcc atm_simulator.c -o atm_simulator.exe -Wall -Wextra -std=c11

# 2. Verify executable exists
ls -la atm_simulator.exe

# 3. Clear screen for clean start
cls  # or clear
```

---

## 📋 Step-by-Step Demo Script

### STEP 1: Launch Program (30 seconds)

**Command:**
```bash
./atm_simulator.exe
```

**What Audience Sees:**
```
  +--------------------------------------------------+
  |            WELCOME TO ATM SIMULATOR              |
  +--------------------------------------------------+

  Initializing your account...
  Demonstration Balance: Rs. 10000.00

  Press ENTER to continue...
```

**Say:** *"The program starts with a clean welcome screen showing the initial demonstration balance of ₹10,000 as required. All amounts are stored internally as integer paise to avoid floating-point errors."*

**Action:** Press ENTER

---

### STEP 2: Check Balance (30 seconds)

**What Audience Sees:**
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
```

**Say:** *"The main menu uses a switch-case statement as required. It shows the current balance at all times. Let me check the balance."*

**Action:** Type `1` + ENTER

**Result:**
```
  +--------------------------------------------------+
  |                   ACCOUNT BALANCE                |
  +--------------------------------------------------+

  Current Balance: Rs. 10000.00

  [INFO] Balance inquiry recorded in transaction history.

  Press ENTER to continue...
```

**Say:** *"Balance displayed correctly. Note that balance inquiries are informational and don't count as modifying transactions."*

**Action:** Press ENTER (back to menu)

---

### STEP 3: Deposit Money (45 seconds)

**Action:** Type `2` + ENTER

**What Audience Sees:**
```
  +--------------------------------------------------+
  |                    DEPOSIT MONEY                 |
  +--------------------------------------------------+

  Enter deposit amount: Rs. 2500.50
```

**Say:** *"Now I'll deposit ₹2,500.50. Notice the decimal input - our parser handles this correctly by converting to paise internally."*

**Action:** Type `2500.50` + ENTER

**Result:**
```
  [SUCCESS] Deposit successful!

  Deposited: Rs. 2500.50
  New Balance: Rs. 12500.50

  Press ENTER to continue...
```

**Say:** *"Deposit successful. Balance updated from ₹10,000 to ₹12,500.50. The transaction is recorded in history."*

**Action:** Press ENTER (back to menu)

---

### STEP 4: Withdraw Money (45 seconds)

**Action:** Type `3` + ENTER

**What Audience Sees:**
```
  +--------------------------------------------------+
  |                   WITHDRAW MONEY                 |
  +--------------------------------------------------+

  Current Balance: Rs. 12500.50

  Enter withdrawal amount: Rs. 5000
```

**Say:** *"Withdrawal screen shows current balance first. I'll withdraw ₹5,000."*

**Action:** Type `5000` + ENTER

**Result:**
```
  [SUCCESS] Withdrawal successful!

  Withdrawn: Rs. 5000.00
  Remaining Balance: Rs. 7500.50

  Press ENTER to continue...
```

**Say:** *"Withdrawal successful. Remaining balance ₹7,500.50. Notice the arithmetic is exact - no floating-point rounding."*

**Action:** Press ENTER (back to menu)

---

### STEP 5: Error Handling Demo (60 seconds)

**Say:** *"Now let me demonstrate the robust input validation that prevents crashes."*

#### 5a: Insufficient Funds
**Action:** Type `3` + ENTER → `10000` + ENTER

**Result:**
```
  [ERROR] Insufficient balance for this withdrawal.
  Available Balance: Rs. 7500.50

  Press ENTER to continue...
```

**Say:** *"Overdraft prevented with clear error message."*

#### 5b: Negative Amount
**Action:** Press ENTER → Type `2` + ENTER → `-500` + ENTER

**Result:**
```
  [ERROR] Amount must be greater than zero.
  Enter deposit amount: Rs. 
```

**Say:** *"Negative amounts rejected immediately."*

#### 5c: Zero Amount
**Action:** Type `0` + ENTER

**Result:**
```
  [ERROR] Amount must be greater than zero.
  Enter deposit amount: Rs. 
```

**Say:** *"Zero also rejected."*

#### 5d: Invalid Characters in Amount
**Action:** Type `abc` + ENTER

**Result:**
```
  [ERROR] Invalid amount format. Use numbers only (e.g., 1000 or 1000.50).
  Enter deposit amount: Rs. 
```

**Say:** *"Alphabetic input caught - no crash, clean re-prompt."*

#### 5e: Excess Decimal Places
**Action:** Type `100.123` + ENTER

**Result:**
```
  [ERROR] Invalid amount format. Use numbers only (e.g., 1000 or 1000.50).
```

**Say:** *"More than 2 decimal places rejected - currency precision enforced."*

#### 5f: Valid Recovery
**Action:** Type `1000` + ENTER

**Result:**
```
  [SUCCESS] Deposit successful!
  Deposited: Rs. 1000.00
  New Balance: Rs. 8500.50
```

**Say:** *"After multiple invalid attempts, valid input works perfectly. The input buffer is properly managed."*

**Action:** Press ENTER (back to menu)

#### 5g: Invalid Menu Choice
**Action:** Type `6` + ENTER → `0` + ENTER → `abc` + ENTER

**Result:**
```
  [ERROR] Invalid choice. Please enter a number between 1 and 5.
  [ERROR] Invalid choice. Please enter a number between 1 and 5.
  [ERROR] Invalid input. Please enter a numeric value (1-5).
```

**Say:** *"Menu input fully validated - out of range and non-numeric both handled."*

---

### STEP 6: Mini Statement (45 seconds)

**Action:** Type `4` + ENTER

**What Audience Sees:**
```
  +--------------------------------------------------+
  |          MINI STATEMENT - TRANSACTION HISTORY    |
  +--------------------------------------------------+

  Type            | Amount       | Balance
  +--------------------------------------------------+
  DEPOSIT         | Amount: Rs. 2500.50  | Balance: Rs. 12500.50
  WITHDRAW        | Amount: Rs. 5000.00  | Balance: Rs. 7500.50
  DEPOSIT         | Amount: Rs. 1000.00  | Balance: Rs. 8500.50
  +--------------------------------------------------+

  Total Transactions: 3
  Current Balance: Rs. 8500.50

  Press ENTER to continue...
```

**Say:** *"Optional enhancement: Mini statement shows all transactions in a formatted table with running balance. Three transactions recorded - two deposits, one withdrawal. Balance inquiries not counted."*

**Action:** Press ENTER (back to menu)

---

### STEP 7: Exit & Session Summary (30 seconds)

**Action:** Type `5` + ENTER

**What Audience Sees:**
```
  +--------------------------------------------------+
  |         THANK YOU FOR USING ATM SIMULATOR        |
  +--------------------------------------------------+

  Session Summary:
  Total Transactions: 3
  Final Balance: Rs. 8500.50

  [SUCCESS] Have a great day! Visit again.
  +--------------------------------------------------+
```

**Say:** *"Clean exit with session summary showing total modifying transactions (3) and final balance (₹8,500.50). Program terminates gracefully."*

---

## 🎯 Key Talking Points During Demo

| Moment | Emphasize |
|--------|-----------|
| Launch | "Integer paise storage - no floating point" |
| Menu | "Switch-case as required, balance always visible" |
| Deposit | "Decimal parsed correctly: 2500.50 → 250050 paise" |
| Withdraw | "Overdraft protection with clear message" |
| Errors | "No crash on ANY invalid input - fgets + strtol" |
| Mini Statement | "Optional: formatted history with running balance" |
| Exit | "Session summary, clean termination" |

---

## 🔧 Backup Plan (If Live Demo Fails)

### Pre-recorded Output (copy-paste ready):
```
See SAMPLE_OUTPUT.md for complete transcript
```

### Screenshots (if available):
- Place in `screenshots/` folder
- Reference in presentation

### Code Walkthrough Alternative:
If executable fails, open `atm_simulator.c` and walk through:
1. `main()` → initialization
2. `runATMMenu()` → switch-case
3. `parseAmountToPaise()` → decimal handling
4. `depositMoney()` / `withdrawMoney()` → validation

---

## ✅ Demo Checklist (Verify Before Presentation)

- [ ] Executable compiled with `-Wall -Wextra -std=c11` (0 warnings)
- [ ] Test all 5 menu options work
- [ ] Test error cases: negative, zero, overdraft, invalid chars
- [ ] Test decimal amounts: 100.50, 100.5, 100
- [ ] Test mini statement shows history
- [ ] Test exit shows correct summary
- [ ] Terminal window sized appropriately (80+ columns)
- [ ] Font size readable for audience
- [ ] Backup plan ready (printed output / code walkthrough)

---

## 🗣️ Sample Q&A Responses

**Q: "What happens if I enter a huge number?"**
**A:** "Our MAX_PAISA constant (₹99,999,999.99) prevents overflow. Try it - it shows 'Amount exceeds maximum allowed value.'"

**Q: "Can it handle 100.5 (one decimal)?"**
**A:** "Yes, it auto-pads to 100.50. The parser multiplies single-digit paise by 10."

**Q: "Why not use scanf?"**
**A:** "scanf leaves newline in buffer causing infinite loops. fgets reads entire line, strtol validates precisely."

**Q: "Is the balance stored as float?"**
**A:** "No, as long long paise. 1000000 = ₹10,000.00 exactly. No rounding errors ever."

**Q: "How many transactions in history?"**
**A:** "Up to 50 in this session. Fixed array - no dynamic allocation needed for demo scope."

---

## 📱 Windows-Specific Notes

```cmd
# If cls doesn't work in your terminal:
# Compile with: gcc ... -D_NO_CLEAR_SCREEN
# Or run in cmd.exe / PowerShell (not Git Bash)

# To run:
atm_simulator.exe

# To test with input file:
atm_simulator.exe < test_input.txt
```

---

**Demo Ready!** 🎬

*Remember: Speak clearly, point to screen, explain WHY not just WHAT.*
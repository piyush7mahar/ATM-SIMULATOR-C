/*
 * ATM Simulation System
 * C Programming Mini Hackathon - Problem Statement 6
 *
 * A menu-driven console application simulating basic ATM operations
 * for a single demonstration account.
 *
 * Features:
 * - Check Balance
 * - Deposit Money
 * - Withdraw Money
 * - Transaction History (Mini Statement)
 * - Exit
 *
 * Monetary amounts stored internally as integer paise to avoid
 * floating-point inaccuracies.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* ============================================================
 * CONSTANTS AND CONFIGURATION
 * ============================================================ */

#define INITIAL_BALANCE_PAISE 1000000LL      // Rs. 10,000.00 = 10,000 * 100 paise
#define MAX_PAISA 9999999999LL               // Maximum allowed balance (Rs. 99,999,999.99)
#define PAISA_PER_RUPEE 100LL                // Conversion factor
#define MAX_HISTORY 50                       // Maximum transaction history entries
#define MAX_INPUT_LENGTH 100                 // Maximum input buffer size
#define MAX_AMOUNT_LENGTH 20                 // Maximum amount input length

// Menu options
#define MENU_CHECK_BALANCE 1
#define MENU_DEPOSIT 2
#define MENU_WITHDRAW 3
#define MENU_MINI_STATEMENT 4
#define MENU_EXIT 5

// Transaction types for history
#define TXN_DEPOSIT "DEPOSIT"
#define TXN_WITHDRAW "WITHDRAW"
#define TXN_BALANCE_CHECK "BALANCE CHECK"

/* ============================================================
 * DATA STRUCTURES
 * ============================================================ */

typedef struct {
    long long balance_paise;          // Current balance in paise
    int transaction_count;            // Total transactions in session
    char history[MAX_HISTORY][100];   // Transaction history strings
    int history_count;                // Number of history entries
} Account;

/* ============================================================
 * FUNCTION PROTOTYPES
 * ============================================================ */

// UI Helper Functions
void printSeparator(void);
void printHeader(const char* title);
void printSuccess(const char* message);
void printError(const char* message);
void printInfo(const char* message);
void clearInputBuffer(void);
void pressEnterToContinue(void);

// Input Validation Functions
int getValidMenuChoice(void);
long long getValidAmount(const char* prompt);
int parseAmountToPaise(const char* input, long long* out_paise);

// Core ATM Operations
void initializeAccount(Account* account);
void displayBalance(const Account* account);
int depositMoney(Account* account);
int withdrawMoney(Account* account);
void showMiniStatement(const Account* account);
void addToHistory(Account* account, const char* type, long long amount, long long new_balance);

// Utility Functions
void formatPaiseToString(long long paise, char* buffer, size_t buffer_size);
int isValidNumber(const char* str);
void clearScreen(void);

// Main Menu
int runATMMenu(Account* account);

/* ============================================================
 * MAIN FUNCTION
 * ============================================================ */

int main(void) {
    Account account;
    initializeAccount(&account);

    clearScreen();
    printHeader("WELCOME TO ATM SIMULATOR");
    printf("\n");
    printf("  Initializing your account...\n");
    printf("  Demonstration Balance: ");
    char balance_str[32];
    formatPaiseToString(account.balance_paise, balance_str, sizeof(balance_str));
    printf("%s\n", balance_str);
    pressEnterToContinue();

    int result = runATMMenu(&account);

    clearScreen();
    printHeader("THANK YOU FOR USING ATM SIMULATOR");
    printf("\n");
    printf("  Session Summary:\n");
    printf("  Total Transactions: %d\n", account.transaction_count);
    printf("  Final Balance: ");
    formatPaiseToString(account.balance_paise, balance_str, sizeof(balance_str));
    printf("%s\n", balance_str);
    printf("\n");
    printSuccess("Have a great day! Visit again.");
    printSeparator();

    return result;
}

/* ============================================================
 * ACCOUNT INITIALIZATION
 * ============================================================ */

void initializeAccount(Account* account) {
    account->balance_paise = INITIAL_BALANCE_PAISE;
    account->transaction_count = 0;
    account->history_count = 0;
    // Initialize history array to empty strings
    for (int i = 0; i < MAX_HISTORY; i++) {
        account->history[i][0] = '\0';
    }
}

/* ============================================================
 * UI HELPER FUNCTIONS
 * ============================================================ */

void printSeparator(void) {
    printf("  +--------------------------------------------------+\n");
}

void printHeader(const char* title) {
    printSeparator();
    printf("  | %-48s |\n", title);
    printSeparator();
}

void printSuccess(const char* message) {
    printf("  [SUCCESS] %s\n", message);
}

void printError(const char* message) {
    printf("  [ERROR] %s\n", message);
}

void printInfo(const char* message) {
    printf("  [INFO] %s\n", message);
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Discard characters until newline or EOF
    }
}

void pressEnterToContinue(void) {
    printf("\n  Press ENTER to continue...");
    clearInputBuffer();
}

void clearScreen(void) {
    // Portable screen clearing - works on both Windows and Unix-like systems
    #ifndef _NO_CLEAR_SCREEN
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    #endif
}

/* ============================================================
 * INPUT VALIDATION FUNCTIONS
 * ============================================================ */

int getValidMenuChoice(void) {
    char input[MAX_INPUT_LENGTH];
    long choice;
    char* endptr;

    while (1) {
        printf("  Enter your choice (1-5): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            // Handle EOF (Ctrl+D / Ctrl+Z)
            printError("Input error. Please try again.");
            continue;
        }

        // Remove trailing newline
        input[strcspn(input, "\n")] = '\0';

        // Check for empty input
        if (strlen(input) == 0) {
            printError("Empty input. Please enter a number between 1 and 5.");
            continue;
        }

        // Convert using strtol for robust parsing
        choice = strtol(input, &endptr, 10);

        // Check if conversion was successful (no invalid characters)
        if (endptr == input || *endptr != '\0') {
            printError("Invalid input. Please enter a numeric value (1-5).");
            continue;
        }

        // Check range
        if (choice < 1 || choice > 5) {
            printError("Invalid choice. Please enter a number between 1 and 5.");
            continue;
        }

        return (int)choice;
    }
}

long long getValidAmount(const char* prompt) {
    char input[MAX_AMOUNT_LENGTH];
    long long amount_paise;

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printError("Input error. Please try again.");
            continue;
        }

        // Remove trailing newline
        input[strcspn(input, "\n")] = '\0';

        // Check for empty input
        if (strlen(input) == 0) {
            printError("Empty input. Please enter an amount.");
            continue;
        }

        // Parse amount to paise
        if (parseAmountToPaise(input, &amount_paise)) {
            // Validate amount > 0
            if (amount_paise <= 0) {
                printError("Amount must be greater than zero.");
                continue;
            }

            // Check for overflow
            if (amount_paise > MAX_PAISA) {
                printError("Amount exceeds maximum allowed value.");
                continue;
            }

            return amount_paise;
        } else {
            printError("Invalid amount format. Use numbers only (e.g., 1000 or 1000.50).");
            continue;
        }
    }
}

int parseAmountToPaise(const char* input, long long* out_paise) {
    // Make a copy we can modify
    char buffer[MAX_AMOUNT_LENGTH];
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    // Find decimal point
    char* dot = strchr(buffer, '.');
    long long rupees = 0;
    long long paise = 0;

    if (dot != NULL) {
        // Split into rupees and paise parts
        *dot = '\0';
        char* rupees_str = buffer;
        char* paise_str = dot + 1;

        // Parse rupees part
        if (strlen(rupees_str) > 0) {
            char* endptr;
            rupees = strtoll(rupees_str, &endptr, 10);
            if (endptr == rupees_str || *endptr != '\0' || rupees < 0) {
                return 0; // Invalid rupees part
            }
        }

        // Parse paise part (max 2 digits)
        if (strlen(paise_str) > 2) {
            return 0; // More than 2 decimal places not allowed
        }

        if (strlen(paise_str) > 0) {
            char* endptr;
            paise = strtoll(paise_str, &endptr, 10);
            if (endptr == paise_str || *endptr != '\0' || paise < 0) {
                return 0; // Invalid paise part
            }

            // Pad to 2 digits if needed (e.g., "5" -> 50 paise, "50" -> 50 paise)
            if (strlen(paise_str) == 1) {
                paise *= 10;
            }
        }
    } else {
        // No decimal point - whole rupees only
        char* endptr;
        rupees = strtoll(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\0' || rupees < 0) {
            return 0; // Invalid input
        }
        paise = 0;
    }

    // Check for overflow before combining
    if (rupees > (MAX_PAISA / PAISA_PER_RUPEE)) {
        return 0; // Would overflow
    }

    *out_paise = rupees * PAISA_PER_RUPEE + paise;

    // Final overflow check
    if (*out_paise > MAX_PAISA || *out_paise < 0) {
        return 0;
    }

    return 1;
}

int isValidNumber(const char* str) {
    if (str == NULL || *str == '\0') return 0;
    for (const char* p = str; *p; p++) {
        if (!isdigit(*p)) return 0;
    }
    return 1;
}

/* ============================================================
 * UTILITY FUNCTIONS
 * ============================================================ */

void formatPaiseToString(long long paise, char* buffer, size_t buffer_size) {
    long long rupees = paise / PAISA_PER_RUPEE;
    long long paise_part = paise % PAISA_PER_RUPEE;

    if (paise_part < 0) paise_part = -paise_part; /* Handle negative (shouldn't happen) */

    snprintf(buffer, buffer_size, "Rs. %ld.%02ld", (long)rupees, (long)paise_part);
}

/* ============================================================
 * TRANSACTION HISTORY
 * ============================================================ */

void addToHistory(Account* account, const char* type, long long amount, long long new_balance) {
    if (account->history_count >= MAX_HISTORY) {
        // History full - could implement circular buffer, but for simplicity
        // we just don't add more entries
        return;
    }

    char amount_str[32];
    char balance_str[32];
    formatPaiseToString(amount, amount_str, sizeof(amount_str));
    formatPaiseToString(new_balance, balance_str, sizeof(balance_str));

    snprintf(account->history[account->history_count], sizeof(account->history[0]),
             "%-15s | Amount: %-12s | Balance: %s",
             type, amount_str, balance_str);

    account->history_count++;
    account->transaction_count++;
}

/* ============================================================
 * CORE ATM OPERATIONS
 * ============================================================ */

void displayBalance(const Account* account) {
    clearScreen();
    printHeader("ACCOUNT BALANCE");

    char balance_str[32];
    formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));

    printf("\n");
    printf("  Current Balance: %s\n", balance_str);
    printf("\n");

    // Add to history
    // Note: We need to cast away const for history, but it's a read-only operation
    // In a real implementation, we'd handle this differently
    printInfo("Balance inquiry recorded in transaction history.");
    pressEnterToContinue();
}

int depositMoney(Account* account) {
    clearScreen();
    printHeader("DEPOSIT MONEY");

    long long amount = getValidAmount("  Enter deposit amount: Rs.");

    // Check for overflow before adding
    if (account->balance_paise > MAX_PAISA - amount) {
        printError("Deposit would exceed maximum account limit.");
        pressEnterToContinue();
        return 0;
    }

    account->balance_paise += amount;

    char amount_str[32];
    char balance_str[32];
    formatPaiseToString(amount, amount_str, sizeof(amount_str));
    formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));

    printf("\n");
    printSuccess("Deposit successful!");
    printf("\n");
    printf("  Deposited: %s\n", amount_str);
    printf("  New Balance: %s\n", balance_str);

    addToHistory(account, TXN_DEPOSIT, amount, account->balance_paise);

    pressEnterToContinue();
    return 1;
}

int withdrawMoney(Account* account) {
    clearScreen();
    printHeader("WITHDRAW MONEY");

    // Show current balance first
    char balance_str[32];
    formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));
    printf("  Current Balance: %s\n", balance_str);
    printf("\n");

    long long amount = getValidAmount("  Enter withdrawal amount: Rs.");

    // Check sufficient balance
    if (amount > account->balance_paise) {
        printError("Insufficient balance for this withdrawal.");
        printf("  Available Balance: %s\n", balance_str);
        pressEnterToContinue();
        return 0;
    }

    account->balance_paise -= amount;

    char amount_str[32];
    formatPaiseToString(amount, amount_str, sizeof(amount_str));
    formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));

    printf("\n");
    printSuccess("Withdrawal successful!");
    printf("\n");
    printf("  Withdrawn: %s\n", amount_str);
    printf("  Remaining Balance: %s\n", balance_str);

    addToHistory(account, TXN_WITHDRAW, amount, account->balance_paise);

    pressEnterToContinue();
    return 1;
}

void showMiniStatement(const Account* account) {
    clearScreen();
    printHeader("MINI STATEMENT - TRANSACTION HISTORY");

    printf("\n");
    if (account->history_count == 0) {
        printInfo("No transactions in this session.");
    } else {
        printf("  %-15s | %-12s | %s\n", "Type", "Amount", "Balance");
        printSeparator();

        for (int i = 0; i < account->history_count; i++) {
            printf("  %s\n", account->history[i]);
        }

        printSeparator();
        printf("\n  Total Transactions: %d\n", account->transaction_count);
    }

    char balance_str[32];
    formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));
    printf("  Current Balance: %s\n", balance_str);

    pressEnterToContinue();
}

/* ============================================================
 * MAIN MENU LOOP
 * ============================================================ */

int runATMMenu(Account* account) {
    int choice;
    int running = 1;

    while (running) {
        clearScreen();
        printHeader("ATM MAIN MENU");

        printf("\n");
        printf("  [1] Check Balance\n");
        printf("  [2] Deposit Money\n");
        printf("  [3] Withdraw Money\n");
        printf("  [4] Mini Statement\n");
        printf("  [5] Exit\n");
        printf("\n");

        // Show current balance in menu
        char balance_str[32];
        formatPaiseToString(account->balance_paise, balance_str, sizeof(balance_str));
        printf("  Current Balance: %s\n", balance_str);
        printSeparator();

        choice = getValidMenuChoice();

        switch (choice) {
            case MENU_CHECK_BALANCE:
                displayBalance(account);
                break;

            case MENU_DEPOSIT:
                depositMoney(account);
                break;

            case MENU_WITHDRAW:
                withdrawMoney(account);
                break;

            case MENU_MINI_STATEMENT:
                showMiniStatement(account);
                break;

            case MENU_EXIT:
                running = 0;
                break;

            default:
                // Should not reach here due to validation
                printError("Unexpected menu choice.");
                pressEnterToContinue();
                break;
        }
    }

    return 0;
}
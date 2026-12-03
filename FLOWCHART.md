# ATM Simulator - Flowchart Documentation

**Project:** C Mini Hackathon - ATM Simulation System  
**Format:** Mermaid.js (renderable in GitHub, VS Code, Notion, etc.)  
**Version:** 1.0

---

## Main Program Flowchart

```mermaid
flowchart TD
    START([START]) --> INIT[/Initialize Account\nbalance = 1,000,000 paise\ntransactions = 0\nhistory_count = 0/]
    INIT --> WELCOME[/Display Welcome Screen\nShow Initial Balance/]
    WELCOME --> MENU_LOOP{Menu Loop\nrunning = true}

    MENU_LOOP --> DISP_MENU[/Display Menu\nShow Current Balance/]
    DISP_MENU --> GET_CHOICE[/Get Valid Menu Choice\n1-5 with validation/]
    GET_CHOICE --> SWITCH{Switch Choice}

    %% Case 1: Check Balance
    SWITCH -->|1| BALANCE[/Check Balance/]
    BALANCE --> FMT_BAL[/Format Balance\nto String/]
    FMT_BAL --> DISP_BAL[/Display Formatted Balance/]
    DISP_BAL --> WAIT_BAL[/Press ENTER to Continue/]
    WAIT_BAL --> MENU_LOOP

    %% Case 2: Deposit
    SWITCH -->|2| DEPOSIT[/Deposit Money/]
    DEPOSIT --> GET_AMT_D[/Get Valid Amount\n> 0, ≤ MAX, valid format/]
    GET_AMT_D --> VALID_AMT_D{Valid Amount?}
    VALID_AMT_D -->|No| ERR_AMT_D[/Show Error\nRe-prompt/]
    ERR_AMT_D --> GET_AMT_D
    VALID_AMT_D -->|Yes| CHECK_OVERFLOW{Balance + Amount ≤ MAX_PAISA?}
    CHECK_OVERFLOW -->|No| ERR_OVERFLOW[/Error: Exceeds Limit/]
    ERR_OVERFLOW --> WAIT_DEP[/Press ENTER/]
    WAIT_DEP --> MENU_LOOP
    CHECK_OVERFLOW -->|Yes| UPDATE_DEP[Balance += Amount]
    UPDATE_DEP --> RECORD_DEP[/Add to History\nDEPOSIT, amount, new_balance/]
    RECORD_DEP --> SUCC_DEP[/Success Message\nShow New Balance/]
    SUCC_DEP --> WAIT_DEP

    %% Case 3: Withdraw
    SWITCH -->|3| WITHDRAW[/Withdraw Money/]
    WITHDRAW --> SHOW_CURR[/Show Current Balance/]
    SHOW_CURR --> GET_AMT_W[/Get Valid Amount\n> 0, ≤ MAX, valid format/]
    GET_AMT_W --> VALID_AMT_W{Valid Amount?}
    VALID_AMT_W -->|No| ERR_AMT_W[/Show Error\nRe-prompt/]
    ERR_AMT_W --> GET_AMT_W
    VALID_AMT_W -->|Yes| CHECK_FUNDS{Amount ≤ Balance?}
    CHECK_FUNDS -->|No| ERR_FUNDS[/Error: Insufficient Funds\nShow Available Balance/]
    ERR_FUNDS --> WAIT_WD[/Press ENTER/]
    WAIT_WD --> MENU_LOOP
    CHECK_FUNDS -->|Yes| UPDATE_WD[Balance -= Amount]
    UPDATE_WD --> RECORD_WD[/Add to History\nWITHDRAW, amount, new_balance/]
    RECORD_WD --> SUCC_WD[/Success Message\nShow Remaining Balance/]
    SUCC_WD --> WAIT_WD

    %% Case 4: Mini Statement
    SWITCH -->|4| MINI[/Mini Statement/]
    MINI --> CHECK_HIST{History Count > 0?}
    CHECK_HIST -->|No| EMPTY_HIST[/Info: No Transactions/]
    CHECK_HIST -->|Yes| DISP_TABLE[/Display History Table\nType | Amount | Balance/]
    EMPTY_HIST --> SHOW_COUNT[/Show Transaction Count\n& Current Balance/]
    DISP_TABLE --> SHOW_COUNT
    SHOW_COUNT --> WAIT_MINI[/Press ENTER/]
    WAIT_MINI --> MENU_LOOP

    %% Case 5: Exit
    SWITCH -->|5| EXIT[/Set running = false/]
    EXIT --> SUMMARY[/Display Session Summary\nTotal Transactions\nFinal Balance/]
    SUMMARY --> GOODBYE[/Exit Message/]
    GOODBYE --> END([END])

    %% Styling
    classDef startEnd fill:#e8f5e9,stroke:#2e7d32,stroke-width:2px
    classDef process fill:#e3f2fd,stroke:#1565c0,stroke-width:2px
    classDef decision fill:#fff3e0,stroke:#ef6c00,stroke-width:2px
    classDef io fill:#fce4ec,stroke:#c2185b,stroke-width:2px
    classDef error fill:#ffebee,stroke:#c62828,stroke-width:2px

    class START,END startEnd
    class INIT,WELCOME,DISP_MENU,FMT_BAL,DISP_BAL,SHOW_CURR,UPDATE_DEP,RECORD_DEP,SUCC_DEP,UPDATE_WD,RECORD_WD,SUCC_WD,DISP_TABLE,SHOW_COUNT,SUMMARY,GOODBYE process
    class MENU_LOOP,GET_CHOICE,SWITCH,VALID_AMT_D,CHECK_OVERFLOW,VALID_AMT_W,CHECK_FUNDS,CHECK_HIST decision
    class GET_AMT_D,GET_AMT_W,WAIT_BAL,WAIT_DEP,WAIT_WD,WAIT_MINI io
    class ERR_AMT_D,ERR_OVERFLOW,ERR_AMT_W,ERR_FUNDS,EMPTY_HIST error
```

---

## Detailed Function Flowcharts

### 1. getValidMenuChoice() - Input Validation Loop

```mermaid
flowchart TD
    START([START]) --> LOOP{Loop Forever}
    LOOP --> PROMPT[/Prompt: Enter choice 1-5/]
    PROMPT --> READ[/fgets input/]
    READ --> CHECK_EOF{EOF?}
    CHECK_EOF -->|Yes| ERR_EOF[/Error: Input Error/]
    ERR_EOF --> LOOP
    CHECK_EOF -->|No| TRIM[/Trim Newline/]
    TRIM --> CHECK_EMPTY{Empty?}
    CHECK_EMPTY -->|Yes| ERR_EMPTY[/Error: Empty Input/]
    ERR_EMPTY --> LOOP
    CHECK_EMPTY -->|No| STRTOL[/strtol to long/]
    STRTOL --> CHECK_CONV{endptr == input || *endptr != '\0'?}
    CHECK_CONV -->|Yes| ERR_NAN[/Error: Not a Number/]
    ERR_NAN --> LOOP
    CHECK_CONV -->|No| CHECK_RANGE{choice < 1 || choice > 5?}
    CHECK_RANGE -->|Yes| ERR_RANGE[/Error: Out of Range/]
    ERR_RANGE --> LOOP
    CHECK_RANGE -->|No| RETURN[/Return choice/]
    RETURN --> END([END])

    classDef startEnd fill:#e8f5e9,stroke:#2e7d32
    classDef process fill:#e3f2fd,stroke:#1565c0
    classDef decision fill:#fff3e0,stroke:#ef6c00
    classDef io fill:#fce4ec,stroke:#c2185b
    classDef error fill:#ffebee,stroke:#c62828

    class START,END startEnd
    class PROMPT,READ,TRIM,STRTOL,RETURN process
    class CHECK_EOF,CHECK_EMPTY,CHECK_CONV,CHECK_RANGE decision
    class ERR_EOF,ERR_EMPTY,ERR_NAN,ERR_RANGE error
```

### 2. parseAmountToPaise() - Decimal to Integer Conversion

```mermaid
flowchart TD
    START([START\ninput, out_paise]) --> COPY[/Copy input to buffer/]
    COPY --> FIND_DOT[/Find '.' character/]
    FIND_DOT --> HAS_DOT{dot != NULL?}

    %% Has decimal point
    HAS_DOT -->|Yes| SPLIT[/Split at '.':\nrupees_str, paise_str/]
    SPLIT --> PARSE_R[/strtoll rupees_str/]
    PARSE_R --> VALID_R{Valid & ≥0?}
    VALID_R -->|No| RET_FALSE1[/Return FALSE/]
    VALID_R -->|Yes| CHECK_PAISLEN{strlen(paise_str) > 2?}
    CHECK_PAISLEN -->|Yes| RET_FALSE2[/Return FALSE/]
    CHECK_PAISLEN -->|No| PARSE_P[/strtoll paise_str/]
    PARSE_P --> VALID_P{Valid & ≥0?}
    VALID_P -->|No| RET_FALSE3[/Return FALSE/]
    VALID_P -->|Yes| PAD_PAIS{strlen == 1?}
    PAD_PAIS -->|Yes| MUL10[paise *= 10]
    PAD_PAIS -->|No| NOPAD

    %% No decimal point
    HAS_DOT -->|No| PARSE_R2[/strtoll entire buffer/]
    PARSE_R2 --> VALID_R2{Valid & ≥0?}
    VALID_R2 -->|No| RET_FALSE4[/Return FALSE/]
    VALID_R2 -->|Yes| SET_PAIS0[paise = 0]

    %% Combine and validate
    MUL10 --> CHECK_RUPEE_MAX
    NOPAD --> CHECK_RUPEE_MAX
    SET_PAIS0 --> CHECK_RUPEE_MAX
    CHECK_RUPEE_MAX[/rupees > MAX_PAISA/100?/]
    CHECK_RUPEE_MAX -->|Yes| RET_FALSE5[/Return FALSE/]
    CHECK_RUPEE_MAX -->|No| CALC[/total = rupees*100 + paise/]
    CALC --> CHECK_FINAL{total ≤ MAX && ≥0?}
    CHECK_FINAL -->|No| RET_FALSE6[/Return FALSE/]
    CHECK_FINAL -->|Yes| STORE[*out_paise = total/]
    STORE --> RET_TRUE[/Return TRUE/]
    RET_TRUE --> END([END])

    RET_FALSE1 --> END
    RET_FALSE2 --> END
    RET_FALSE3 --> END
    RET_FALSE4 --> END
    RET_FALSE5 --> END
    RET_FALSE6 --> END

    classDef startEnd fill:#e8f5e9,stroke:#2e7d32
    classDef process fill:#e3f2fd,stroke:#1565c0
    classDef decision fill:#fff3e0,stroke:#ef6c00
    classDef error fill:#ffebee,stroke:#c62828

    class START,END startEnd
    class COPY,FIND_DOT,SPLIT,PARSE_R,PARSE_P,MUL10,PARSE_R2,SET_PAIS0,CALC,STORE process
    class HAS_DOT,VALID_R,CHECK_PAISLEN,VALID_P,PAD_PAIS,VALID_R2,CHECK_RUPEE_MAX,CHECK_FINAL decision
    class RET_FALSE1,RET_FALSE2,RET_FALSE3,RET_FALSE4,RET_FALSE5,RET_FALSE6 error
```

### 3. depositMoney() - Deposit Operation

```mermaid
flowchart TD
    START([START\nAccount*]) --> CLEAR[/Clear Screen/]
    CLEAR --> HEADER[/Print DEPOSIT MONEY Header/]
    HEADER --> GET_AMT[/getValidAmount prompt/]
    GET_AMT --> CHECK_OVER{balance + amount > MAX_PAISA?}
    CHECK_OVER -->|Yes| ERR_OVER[/Error: Exceeds Limit/]
    ERR_OVER --> WAIT[/Press ENTER/]
    WAIT --> RET_FALSE[/Return 0/]
    RET_FALSE --> END([END])
    CHECK_OVER -->|No| UPDATE[balance += amount]
    UPDATE --> FMT_AMT[/Format amount/]
    FMT_AMT --> FMT_BAL[/Format new balance/]
    FMT_BAL --> SUCC[/Success Message/]
    SUCC --> SHOW[/Show Deposited & New Balance/]
    SHOW --> HIST[/addToHistory DEPOSIT/]
    HIST --> WAIT2[/Press ENTER/]
    WAIT2 --> RET_TRUE[/Return 1/]
    RET_TRUE --> END

    classDef startEnd fill:#e8f5e9,stroke:#2e7d32
    classDef process fill:#e3f2fd,stroke:#1565c0
    classDef decision fill:#fff3e0,stroke:#ef6c00
    classDef io fill:#fce4ec,stroke:#c2185b
    classDef error fill:#ffebee,stroke:#c62828

    class START,END startEnd
    class CLEAR,HEADER,FMT_AMT,FMT_BAL,SUCC,SHOW,HIST,UPDATE process
    class GET_AMT,WAIT,WAIT2 io
    class CHECK_OVER decision
    class ERR_OVER error
```

### 4. withdrawMoney() - Withdrawal Operation

```mermaid
flowchart TD
    START([START\nAccount*]) --> CLEAR[/Clear Screen/]
    CLEAR --> HEADER[/Print WITHDRAW MONEY Header/]
    HEADER --> SHOW_BAL[/Show Current Balance/]
    SHOW_BAL --> GET_AMT[/getValidAmount prompt/]
    GET_AMT --> CHECK_FUNDS{amount > balance?}
    CHECK_FUNDS -->|Yes| ERR_FUNDS[/Error: Insufficient Funds/]
    ERR_FUNDS --> SHOW_AVAIL[/Show Available Balance/]
    SHOW_AVAIL --> WAIT[/Press ENTER/]
    WAIT --> RET_FALSE[/Return 0/]
    RET_FALSE --> END([END])
    CHECK_FUNDS -->|No| UPDATE[balance -= amount]
    UPDATE --> FMT_AMT[/Format amount/]
    FMT_AMT --> FMT_BAL[/Format new balance/]
    FMT_BAL --> SUCC[/Success Message/]
    SUCC --> SHOW[/Show Withdrawn & Remaining/]
    SHOW --> HIST[/addToHistory WITHDRAW/]
    HIST --> WAIT2[/Press ENTER/]
    WAIT2 --> RET_TRUE[/Return 1/]
    RET_TRUE --> END

    classDef startEnd fill:#e8f5e9,stroke:#2e7d32
    classDef process fill:#e3f2fd,stroke:#1565c0
    classDef decision fill:#fff3e0,stroke:#ef6c00
    classDef io fill:#fce4ec,stroke:#c2185b
    classDef error fill:#ffebee,stroke:#c62828

    class START,END startEnd
    class CLEAR,HEADER,SHOW_BAL,FMT_AMT,FMT_BAL,SUCC,SHOW,HIST,UPDATE process
    class GET_AMT,WAIT,WAIT2,SHOW_AVAIL io
    class CHECK_FUNDS decision
    class ERR_FUNDS error
```

---

## Data Flow Diagram

```mermaid
flowchart LR
    subgraph INPUT[User Input]
        MENU[Menu Choice\n1-5]
        AMT[Amount String\n"1000.50"]
    end

    subgraph VALIDATION[Input Validation]
        VAL_MENU[getValidMenuChoice\nstrtol + range check]
        VAL_AMT[getValidAmount\nparseAmountToPaise]
        PARSE[parseAmountToPaise\nDecimal → Paise]
    end

    subgraph CORE[Core Logic]
        ACCOUNT[(Account Struct\nbalance_paise\ntransaction_count\nhistory[50][100]\nhistory_count)]
        SWITCH{switch choice}
        DEPOSIT[depositMoney\nbalance += amount]
        WITHDRAW[withdrawMoney\nbalance -= amount]
        BALANCE[displayBalance]
        MINI[showMiniStatement]
    end

    subgraph OUTPUT[Output]
        SCR[Screen Display\nFormatted Messages]
        HIST_OUT[Transaction History\nFormatted Table]
    end

    MENU --> VAL_MENU
    VAL_MENU --> SWITCH
    AMT --> VAL_AMT
    VAL_AMT --> PARSE
    PARSE --> DEPOSIT
    PARSE --> WITHDRAW
    SWITCH --> DEPOSIT
    SWITCH --> WITHDRAW
    SWITCH --> BALANCE
    SWITCH --> MINI
    DEPOSIT --> ACCOUNT
    WITHDRAW --> ACCOUNT
    BALANCE --> ACCOUNT
    MINI --> ACCOUNT
    ACCOUNT --> SCR
    ACCOUNT --> HIST_OUT

    classDef input fill:#e8f5e9,stroke:#2e7d32
    classDef valid fill:#fff3e0,stroke:#ef6c00
    classDef core fill:#e3f2fd,stroke:#1565c0
    classDef output fill:#fce4ec,stroke:#c2185b
    classDef data fill:#f3e5f5,stroke:#7b1fa2

    class MENU,AMT input
    class VAL_MENU,VAL_AMT,PARSE valid
    class SWITCH,DEPOSIT,WITHDRAW,BALANCE,MINI core
    class ACCOUNT data
    class SCR,HIST_OUT output
```

---

## State Transition Diagram

```mermaid
stateDiagram-v2
    [*] --> INITIALIZING
    INITIALIZING --> WELCOME : Account initialized
    WELCOME --> MENU : Press ENTER
    
    MENU --> CHECK_BALANCE : Choice 1
    MENU --> DEPOSIT : Choice 2
    MENU --> WITHDRAW : Choice 3
    MENU --> MINI_STMT : Choice 4
    MENU --> EXITING : Choice 5
    
    CHECK_BALANCE --> MENU : Press ENTER
    DEPOSIT --> MENU : Success or Error + ENTER
    WITHDRAW --> MENU : Success or Error + ENTER
    MINI_STMT --> MENU : Press ENTER
    EXITING --> [*] : Show summary
    
    state MENU {
        [*] --> DISPLAY_MENU
        DISPLAY_MENU --> GET_INPUT
        GET_INPUT --> VALIDATE
        VALIDATE --> DISPLAY_MENU : Invalid
        VALIDATE --> [*] : Valid (1-5)
    }
    
    state DEPOSIT {
        [*] --> PROMPT_AMOUNT
        PROMPT_AMOUNT --> VALIDATE_AMOUNT
        VALIDATE_AMOUNT --> PROMPT_AMOUNT : Invalid
        VALIDATE_AMOUNT --> CHECK_OVERFLOW : Valid
        CHECK_OVERFLOW --> SHOW_ERROR : Overflow
        CHECK_OVERFLOW --> UPDATE_BALANCE : OK
        UPDATE_BALANCE --> RECORD_HISTORY
        RECORD_HISTORY --> SHOW_SUCCESS
        SHOW_SUCCESS --> [*]
    }
    
    state WITHDRAW {
        [*] --> SHOW_BALANCE
        SHOW_BALANCE --> PROMPT_AMOUNT
        PROMPT_AMOUNT --> VALIDATE_AMOUNT
        VALIDATE_AMOUNT --> PROMPT_AMOUNT : Invalid
        VALIDATE_AMOUNT --> CHECK_FUNDS : Valid
        CHECK_FUNDS --> SHOW_ERROR : Insufficient
        CHECK_FUNDS --> UPDATE_BALANCE : OK
        UPDATE_BALANCE --> RECORD_HISTORY
        RECORD_HISTORY --> SHOW_SUCCESS
        SHOW_SUCCESS --> [*]
    }
```

---

## Rendering Instructions

### GitHub / GitLab / Bitbucket
The Mermaid diagrams above render automatically in Markdown files.

### VS Code
1. Install "Markdown Preview Mermaid Support" extension
2. Open `FLOWCHART.md` in preview mode (Ctrl+Shift+V)

### Notion / Obsidian / Typora
Paste the Mermaid code blocks directly - they render natively.

### Command Line (mmdc)
```bash
npm install -g @mermaid-js/mermaid-cli
mmdc -i FLOWCHART.md -o flowchart.png
```

### Online Editors
- [Mermaid Live Editor](https://mermaid.live/)
- [Mermaid Chart](https://www.mermaidchart.com/)

---

## ASCII Fallback (Terminal Friendly)

```
+------------------+     +------------------+
|      START       |---->|  INIT ACCOUNT    |
+------------------+     |  balance=1000000 |
                         +------------------+
                                  |
                                  v
                         +------------------+
                         |  WELCOME SCREEN  |
                         +------------------+
                                  |
                                  v
                         +------------------+
                    +--->|   MAIN MENU      |<---+
                    |    |  Show Balance    |    |
                    |    +------------------+    |
                    |             |              |
            Choice 1|             |Choice 2      |Choice 3
                    v             v              v
          +----------------+  +----------------+  +----------------+
          | CHECK BALANCE  |  | DEPOSIT MONEY  |  | WITHDRAW MONEY |
          | Format & Show  |  | Get Amount     |  | Show Balance   |
          | Press ENTER    |  | Validate       |  | Get Amount     |
          +----------------+  | Check Overflow |  | Validate       |
                    |         | Update Balance |  | Check Funds    |
                    |         | Record History |  | Update Balance |
                    |         | Press ENTER    |  | Record History |
                    |         +----------------+  | Press ENTER    |
                    |                               +----------------+
                    |                                        |
          Choice 4|                                        |Choice 5
                    v                                        v
          +----------------+                         +----------------+
          | MINI STATEMENT |                         |    EXIT        |
          | Show History   |                         | Session Summary|
          | Press ENTER    |                         | Goodbye Message|
          +----------------+                         +----------------+
                    |                                        |
                    +----------------------------------------+
                                 |
                                 v
                         +------------------+
                         |       END        |
                         +------------------+
```

---

**Document Version:** 1.0  
**Created:** December 2024  
**Tool:** Mermaid.js compatible
# Student Expense & Budget Tracker

A beginner-level C project made by three students.

## Team members and responsibilities
- Zainab: Monthly budget setup and adding/categorizing expenses (`zainab.c`)
- Inshara: Displaying expenses and spending calculations (`inshara.c`)
- Midhat: Budget alerts and saving/loading records (`midhat.c`)

## Shared project files
- `main.c`: Main menu; calls the functions written in the three student files.
- `tracker.h`: Shared Expense structure and function declarations.
- `budget_data.txt`: Data file created/updated when the program saves.
- `.gitignore`: Keeps compiled executable files out of GitHub.

## Libraries
- `stdio.h`
- `string.h`
- `math.h`

## Compile
Open the terminal in this folder and run:

```bash
gcc main.c zainab.c inshara.c midhat.c -o tracker.exe -lm
```

## Run (Windows PowerShell)

```powershell
.\tracker.exe
```

## GitHub team workflow
The repository owner (Zainab) creates the repository and adds the shared starter files (`main.c`, `tracker.h`, `README.md`, `.gitignore`, and an initial `budget_data.txt`) to `main`.

Each student then works on their own branch and commits their own module:
- `zainab-work` contains `zainab.c`
- `inshara-work` contains `inshara.c`
- `midhat-work` contains `midhat.c`

Each student should commit and push their own work using their own GitHub account. Zainab reviews and merges each pull request into `main`. Create each new branch from the latest `main` after the previous pull request is merged.

## Important
Do not upload a compiled `.exe` file. The teacher can compile the source files using the command above. The program writes saved expenses to `budget_data.txt` when the user selects Save and Exit. The file starts empty (`0.00 0`).

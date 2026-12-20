# Voting System (C++)

A console-based voting system written in C++ with user signup and login. Each registered user can vote for one candidate only, and results are saved in files so they are not lost when the program closes. This project was built as part of the Programming Fundamentals (PF) course.

## Features

- **User authentication**
  - Signup with email and password
  - Email format validation
  - Emails are not case-sensitive (`User@mail.com` and `user@mail.com` are the same account)
  - Duplicate email detection
  - Passwords are hashed before being saved (never stored as plain text)
  - Password rules: minimum 6 characters, no spaces
- **Voting**
  - Choose from 5 candidates
  - One vote per user (checked using the saved votes file)
  - Votes are saved to a file immediately
- **Results**
  - View live results at any time after logging in
  - Results are loaded from the file at startup, so they persist between runs
- **Input validation**
  - Invalid input (letters, extra characters like `3x`) is handled without crashing
  - Program exits cleanly if input is closed (Ctrl+D / Ctrl+Z)

## Concepts Used

- `struct` and arrays
- Functions and modular code
- Loops (`while`, `do-while`) and `switch` statements
- File handling (`ifstream`, `ofstream`)
- String handling and `stringstream`
- Input validation
- Basic password hashing

## Getting Started

### Requirements

- A C++ compiler such as `g++` (MinGW on Windows, GCC on Linux/macOS)

### Compile

```bash
g++ main.cpp -o voting
```

### Run

```bash
./voting        # Linux / macOS
voting.exe      # Windows
```

## How to Use

1. Choose **Signup** to create an account (first time only).
2. Choose **Login** with the same email and password.
3. In the voting menu, choose **Vote** and pick a candidate (1-5).
4. Choose **Show Results** to see the vote count of each candidate.
5. Choose **Exit** to close the program.

### Sample Run

```
--- User Authentication ---
1. Signup
2. Login
3. Exit
Choice: 2
Enter email: user@example.com
Enter password: ******
Login successful!

--- Voting Menu ---
1. Vote
2. Show Results
3. Exit
Choose: 1

--- Vote for a Candidate ---
1. Alice
2. Bob
3. Charlie
4. Diana
5. Eve
Enter your choice (1-5): 2
Your vote for Bob has been recorded!
```

## Project Structure

```
.
├── main.cpp      # Source code
├── users.txt     # Created automatically (emails + password hashes)
├── votes.txt     # Created automatically (who voted and for whom)
├── LICENSE
└── README.md
```

## Known Limitations

- The password hashing used here (FNV-based) is for **learning only**. Real applications should use a proper algorithm such as bcrypt or Argon2.
- Votes are **not anonymous**: `votes.txt` stores each voter's email next to their choice.
- Candidates are fixed in the source code.
- Data is stored in plain text files, so anyone with file access can edit them.

## Future Improvements

- Anonymous voting (store voters and votes in separate files)
- Admin panel to add or remove candidates
- Stronger password hashing
- Election start and end control

## Author

**Muhammad Umair Ahmad**, BSCS, University of Lahore. Programming Fundamentals Project.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
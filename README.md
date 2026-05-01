# pro-league
# 🏆 Egyptian Premier League Management System

A console-based football league management system built in **C++** as a university project at **Ain Shams University**. The system allows admins to manage a full football league season — from adding teams and players to generating match schedules, entering results, and displaying the live league table.

---

## 📋 Features

### 👤 Authentication System
- Admin login with hardcoded credentials
- User sign-up and login with role-based access
- User data persisted to `users.txt`

### 🛡️ Admin Panel
- Set the season start date
- Add up to **20 teams** (must be an even number)
- Add up to **34 players** per team (name, date of birth, nationality, position)
- Auto-generate a full round-robin match schedule
- Enter match results round by round
- View the live league standings table
- View teams and players
- Save all data to file on logout

### 👥 User Panel
- View the league standings table
- View all teams
- View players for a specific team
- View the full match schedule
- View match details and results by round

---

## 🛠️ Tech Stack

| Component | Technology |
|---|---|
| Language | C++ |
| IDE | Visual Studio |
| Data Storage | File I/O (`.txt` files) |
| Libraries | `<iostream>`, `<fstream>`, `<algorithm>`, `<iomanip>` |

---

## ⚙️ Core Concepts Used

- **Structs** — `user`, `player`, `team`, `match`, `league`, `result`, `TableRecord`
- **File I/O** — League data saved and loaded from `league_data.txt`; users saved to `users.txt`
- **Round-robin scheduling algorithm** — Auto-generates all matches for any even number of teams (2–20)
- **Sorting** — League table sorted by points → goal difference → goals scored using `std::sort` with a custom comparator
- **Date validation** — Includes leap year handling
- **Role-based access control** — Admin vs regular user menus

---

## 🚀 Getting Started

### Prerequisites
- Windows OS
- Visual Studio 2019 or later (or any C++ compiler)

### Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/your-username/epl-management-system.git
   ```

2. **Open the solution**
   - Open `epl.sln` in Visual Studio

3. **Build and Run**
   - Press `F5` or click **Start**
   - The program will create `league_data.txt` and `users.txt` automatically on first run

### Default Admin Credentials
```
Username: admin
Password: 1234
```

---

## 📁 Project Structure

```
epl/
├── Source.cpp          # Main source file — all logic and functions
├── Source1.cpp         # Additional source file
├── league_data.txt     # Auto-generated file storing all league data
├── users.txt           # Auto-generated file storing registered users
└── epl.sln             # Visual Studio solution file
```

---

## 📊 League Table

The standings table is sorted automatically by:
1. **Points** (Win = 3pts, Draw = 1pt, Loss = 0pts)
2. **Goal Difference**
3. **Goals Scored**

---

## 👨‍💻 Team

| Member | Contributions |
|---|---|
| Mohamed Tarek | Core logic, file save/load, user system |
| Mohanad | Schedule generation, date handling |
| Yassin | Add teams, add players |
| Hazem | Points calculation, goal difference |
| Faris | Match result entry |
| Mohy | View teams, view players, user menu |
| Ramy | Login system, sign up |

---

## 👨‍💻 Author

**Mohamed Tarek**  
Computer Science Student — AI Track, Ain Shams University  
📧 mo.tarek.167@gmail.com  
🔗 [LinkedIn](https://www.linkedin.com/in/mohamed-tarek-37517b298/)

---

## 📄 License

This project was developed for academic purposes at Ain Shams University.

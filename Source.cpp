#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>

using namespace std;
//tarek
struct user {
    int id;
    string username;
    string password;
    string role;
};

struct date {
    int day;
    int month;
    int year;
};

struct player {
    int playerid;
    string name;
    date DOB;
    string nationality;
    string position;
};

struct team {
    int teamid;
    string name;
    player players[34];
};

struct result {
    int resultid;
    int teamhgoals;
    int teamagoals;
};

struct match {
    int round;
    string home;
    string away;
    date startdate;
    string starttime;
    result res;
};

struct league {
    int leagueid;
    team teams[20];
    match matches[190];
    string table[20];
    int team_count;
};
struct TableRecord {
    int id;

    string name;
    int points = 0;
    int goals_team_scored;
    int goals_against;
    int goals_difference;
};

user users[100];
int user_count = 0;

//ramy
const string admin_username = "admin";
const string admin_password = "1234";

void admininitialization() {
    users[user_count].id = 0;
    users[user_count].username = admin_username;
    users[user_count].password = admin_password;
    users[user_count].role = "admin";
    user_count++;
}


bool logIn(string& role) {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    for (int i = 0; i < user_count; i++) {
        if (users[i].username == username && users[i].password == password) {
            role = users[i].role;
            system("cls");
            cout << "Login successful as " << role << endl;
            return true;
        }
    }
    cout << "Invalid username or password\n";
    return false;
}
//tarek
void loadUsers() {
    ifstream fin("users.txt");
    if (!fin) {
        cout << "No user file found. It will be created when a user signs up.\n";
        return;
    }

    while (fin >> users[user_count].id
        >> users[user_count].username
        >> users[user_count].password
        >> users[user_count].role) {
        user_count++;
    }

    fin.close();
}
//mohanad
string GetStartTimeForMatch(int matchInRound) {
    if (matchInRound < 3) return "4pm";
    else if (matchInRound < 6) return "6pm";
    else return "8pm";
}
//mohanad
date AddDays(int year, int month, int day, int addDays) {
    day += addDays;
    while (day > 30) {
        day -= 30;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
    return { day, month, year };
}
//mohanad
void SetStartDate(match schedule[], const date& startDate, int total_matches, int rounds, int matches_per_round) {
    date roundDate = startDate;
    for (int r = 1; r <= rounds; ++r) {
        for (int i = 0; i < total_matches; ++i) {
            if (schedule[i].round == r) {
                schedule[i].startdate = roundDate;
                schedule[i].starttime = GetStartTimeForMatch(i % matches_per_round);
            }
        }
        roundDate = AddDays(roundDate.year, roundDate.month, roundDate.day, 7);
    }
}
bool IsValidDate( date& Date) {
    if (Date.year < 1900 || Date.year > 2100) return false;
    if (Date.month < 1 || Date.month > 12) return false;

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Adjust for leap years
    if (Date.year % 400 == 0 || (Date.year % 4 == 0 && Date.year % 100 != 0)) {
        daysInMonth[2] = 29;
    }

    if (Date.day < 1 || Date.day > daysInMonth[Date.month]) return false;

    return true;
}

//mohanad
void GenerateSchedule(match schedule[], league& l, int& total_matches, int& rounds, int& matches_per_round) {
    int team_count = l.team_count;
    if (team_count < 2 || team_count > 20 || team_count % 2 != 0) {
        cout << "Number of teams must be an even number between 2 and 20.\n";
        total_matches = 0;
        return;
    }

    matches_per_round = team_count / 2;
    rounds = team_count - 1;
    total_matches = matches_per_round * rounds;

    int teams[20];
    for (int i = 0; i < team_count; ++i) {
        teams[i] = i;
    }

    int matchIndex = 0;
    for (int round = 0; round < rounds; ++round) {
        for (int i = 0; i < matches_per_round; ++i) {
            int home = teams[i];
            int away = teams[team_count - 1 - i];

            schedule[matchIndex++] = {
                round + 1,
                l.teams[home].name,
                l.teams[away].name,
                {0, 0, 0},
                "",
                {-1,-1}
            };
        }

        int last = teams[team_count - 1];
        for (int i = team_count - 1; i > 1; --i) {
            teams[i] = teams[i - 1];
        }
        teams[1] = last;
    }
}
//mohanad
void DisplaySchedule(match schedule[], int total_matches) {
    for (int i = 0; i < total_matches; ++i) {
        cout << "Round " << schedule[i].round << " - ";

        if (schedule[i].startdate.year != 0) {
            cout << schedule[i].startdate.day << "/"
                << schedule[i].startdate.month << "/"
                << schedule[i].startdate.year;
        }
        else {
            cout << "TBD";
        }

        cout << " at "
            << (schedule[i].startdate.year != 0 ? schedule[i].starttime : "TBD")
            << ": " << schedule[i].home << " vs " << schedule[i].away << endl;
    }
}
//tarek
void saveLeagueData(const league& l, match schedule[], int total_matches, TableRecord table[], date startDate) {
    // Open file in truncation mode (overwrite existing)
    ofstream fout("league_data.txt", ios::trunc);
    if (!fout.is_open()) {
        cerr << "Error: Could not open league_data.txt for writing.\n";
        return;
    }

    // Save basic league info

    fout << l.team_count << '\n';
    fout << total_matches << '\n';
    fout << startDate.day << ' ' << startDate.month << ' ' << startDate.year << '\n';

    // Save teams
    fout << "TEAMS_BEGIN\n";
    for (int i = 0; i < l.team_count; ++i) {
        fout << l.teams[i].teamid << '\n';
        fout << l.teams[i].name << '\n';

        // Save players for this team
        fout << "PLAYERS_BEGIN\n";
        for (int j = 0; j < 34; ++j) {
            if (!l.teams[i].players[j].name.empty()) {
                fout << l.teams[i].players[j].playerid << '\n';
                fout << l.teams[i].players[j].name << '\n';
                fout << l.teams[i].players[j].DOB.day << ' '
                    << l.teams[i].players[j].DOB.month << ' '
                    << l.teams[i].players[j].DOB.year << '\n';
                fout << l.teams[i].players[j].nationality << '\n';
                fout << l.teams[i].players[j].position << '\n';
            }
        }
        fout << "PLAYERS_END\n";
    }
    fout << "TEAMS_END\n";

    // Save matches
    fout << "MATCHES_BEGIN\n";
    for (int i = 0; i < total_matches; ++i) {
        fout << schedule[i].round << '\n';
        fout << schedule[i].home << '\n';
        fout << schedule[i].away << '\n';
        fout << schedule[i].startdate.day << ' '
            << schedule[i].startdate.month << ' '
            << schedule[i].startdate.year << '\n';
        fout << schedule[i].starttime << '\n';
        fout << schedule[i].res.teamhgoals << ' '
            << schedule[i].res.teamagoals << '\n';
    }
    fout << "MATCHES_END\n";

    // Save league table
    fout << "TABLE_BEGIN\n";
    for (int i = 0; i < l.team_count; ++i) {
        fout << table[i].id << '\n';
        fout << table[i].name << '\n';
        fout << table[i].points << ' '
            << table[i].goals_team_scored << ' '
            << table[i].goals_against << ' '
            << table[i].goals_difference << '\n';
    }
    fout << "TABLE_END\n";

    fout.close();
    cout << "League data saved successfully to league_data.txt\n";
}
//tarek
void loadLeagueData(league& l, match schedule[], int& total_matches, TableRecord table[], date& startDate) {
    ifstream fin("league_data.txt");
    if (!fin) {
        cout << "No existing league data found. Starting fresh.\n";
        l.team_count = 0;
        total_matches = 0;
        return;
    }
       
    string marker;
    // Check version


    // Load basic info
    fin >> l.team_count >> total_matches;
    fin >> startDate.day >> startDate.month >> startDate.year;
    fin.ignore();

    // Load teams and players
    getline(fin, marker); // TEAMS_START
    for (int i = 0; i < l.team_count; ++i) {
        fin >> l.teams[i].teamid;
        fin.ignore();
        getline(fin, l.teams[i].name);

        getline(fin, marker); // PLAYERS_START
        int playerCount = 0;
        while (true) {
            getline(fin, marker);
            if (marker == "PLAYERS_END") break;

            l.teams[i].players[playerCount].playerid = stoi(marker);
            getline(fin, l.teams[i].players[playerCount].name);
            fin >> l.teams[i].players[playerCount].DOB.day
                >> l.teams[i].players[playerCount].DOB.month
                >> l.teams[i].players[playerCount].DOB.year;
            fin.ignore();
            getline(fin, l.teams[i].players[playerCount].nationality);
            getline(fin, l.teams[i].players[playerCount].position);
            playerCount++;
        }
    }
    getline(fin, marker); // TEAMS_END

    // Load matches
    getline(fin, marker); // MATCHES_START
    for (int i = 0; i < total_matches; ++i) {
        fin >> schedule[i].round;
        fin.ignore();
        getline(fin, schedule[i].home);
        getline(fin, schedule[i].away);
        fin >> schedule[i].startdate.day
            >> schedule[i].startdate.month
            >> schedule[i].startdate.year;
        fin.ignore();
        getline(fin, schedule[i].starttime);
        fin >> schedule[i].res.teamhgoals
            >> schedule[i].res.teamagoals;
        fin.ignore();
    }
    getline(fin, marker); // MATCHES_END

    // Load league table
    getline(fin, marker); // TABLE_START
    for (int i = 0; i < l.team_count; ++i) {
        fin >> table[i].id;
        fin.ignore();
        getline(fin, table[i].name);
        fin >> table[i].points
            >> table[i].goals_team_scored
            >> table[i].goals_against
            >> table[i].goals_difference;
        fin.ignore();
    }
    getline(fin, marker); // TABLE_END

    fin.close();
}
//yassin
void addteams(league& l, TableRecord table[]) {
    if (l.team_count == 20) {
        cout << "Cannot add more than 20 teams.\n";
        return;
    }

    int num;
    cout << "Enter number of teams to add (even number, max 20): ";
    cin >> num;
    cin.ignore();

    if (num < 2 || num > 20 || num % 2 != 0) {
        cout << "Invalid team count.\n";
        return;
    }

    if (l.team_count + num > 20) {
        cout << "Adding these teams will exceed the limit of 20 teams.\n";
        return;
    }

    // name teams
    for (int i = 0; i < num; ++i) {
        cout << "Enter name for team " << (i + 1) << ": ";
        getline(cin, l.teams[l.team_count + i].name);

        table[l.team_count + i].id = l.team_count + i;
        table[l.team_count + i].name = l.teams[l.team_count + i].name;
        table[l.team_count + i].points = 0;
        table[l.team_count + i].goals_team_scored = 0;
        table[l.team_count + i].goals_against = 0;
        table[l.team_count + i].goals_difference = 0;
    }

    l.team_count += num;
}
//mohy
void viewteams(league& l) {
    if (l.team_count == 0) {
        cout << "no team has been aded yet \n";
    }
    else {
        cout << "list of teams \n";
        for (int i = 0; i < l.team_count; i++) {
            cout << i + 1 << ". " << l.teams[i].name << endl;
        }
    }
}
//hazem2
// function number :1
void calculateGoalDifference(TableRecord table[], league l) { /*dool el 2 struct bto3na WA 3MLT LOOP 3ALA shan y3ml el goal diffirence lel teams el mawgoda bs  */
    for (int i = 0; i < l.team_count; i++) {
        table[i].goals_difference = table[i].goals_team_scored - table[i].goals_against;
        // 3mlna el function deh 3shan el goal difference ykon 3ndna 3lshan el table yb2a mazboot wa ykon bel negative lw kan lazm  //
    }
}
// function number:2
void calculatePoints(TableRecord table[], league& l, match schedule[], int total_matches) {
    // deeh 3ala shan el gadwl ykon bad2 kolo 0 wa lesa hayb2 gded mn el awl ndeef //
    for (int i = 0; i < l.team_count; i++) { /*loop btsfr el mteams kolha hasb 3dd el teams bs */
        table[i].points = 0;
    }

    // skip l ay match matl3bsh  wa tzbt el gadwl wa btshoof kol match wahda wahda
    for (int i = 0; i < total_matches; ++i) { //hasbb 3dd el matches el mawgoda 3shan t3rf el index bta3 el match //
        if (schedule[i].res.teamhgoals == -1 || schedule[i].res.teamagoals == -1)
            continue; // lw el match matl3bsh y3ni el goals -1 y3ni el match matl3bsh wa msh haykml //
        // data kol match n3rf meen ksb aw t3adol lw hasl feeh el match //
        string home = schedule[i].home;
        string away = schedule[i].away;
        int hg = schedule[i].res.teamhgoals; //res deeh rsult el hattl3 feeh el gadwl hasb el match wa lw team home aw away
        int ag = schedule[i].res.teamagoals;
        // byhfz asamy el andya wa ttzbt el far2 been bykon home wa meen bykon away /
        //3ala shan el team laam yl3b el next round yhsb point el round el fatt yzbt el points bta3 el team  wayhsb point both rounds //
        int homeIdx = -1, awayIdx = -1;
        for (int j = 0; j < l.team_count; ++j) {
            if (table[j].name == home) homeIdx = j;
            if (table[j].name == away) awayIdx = j;
        } /*deeh btdwr 3la el team el home wa away 3shan t3rf el index bta3hom 3ala shan points t3mlha update  wa talam -1 yba el match lesa matl3bsh */

        if (homeIdx != -1 && awayIdx != -1) { //kda feeh match (etl3b msh -1)
            if (hg > ag) table[homeIdx].points += 3;
            else if (hg < ag) table[awayIdx].points += 3;
            else {
                table[homeIdx].points += 1;
                table[awayIdx].points += 1;
                /*deeh btkhly el team el ksb yakhod 3 point hasb meen ksb  wa lw et3adl yakhod 1 */
            }
        }
    }
}
bool compareTeams(const TableRecord& a, const TableRecord& b) { // deeh 3ala shan y3ml el far2 been el points wa meen ykon foo2 el tany feeh el gadwl 

    if (a.points > b.points)
        return true;
    if (a.points < b.points)
        return false;
    // deeh el awlwya leeh
    if (a.goals_difference > b.goals_difference)
        return true;
    if (a.goals_difference < b.goals_difference)
        return false;
    // deeh 3ala shan lw feeh t3adol feeh el points 
    if (a.goals_team_scored > b.goals_team_scored)
        return true;
    if (a.goals_team_scored < b.goals_team_scored)
        return false;
    // deeh 3ala shan lw feeh t3adol n3ml behom wa nfs el goal differnce 

    return a.id < b.id;
}
//function number :3
void ViewTable(TableRecord table[], league& l) { // el gadwl el byzhr feeh el akher 
    calculateGoalDifference(table, l);
    sort(table, table + l.team_count, compareTeams); //sort deeh tb3 el #include  algorithm el 3amla sort 3la el table 3shan y3ml el sort 3la el points wa goals wa goals scored 
    //wa table + l.team_count deeh 3la shan y3ml el sort 3la el table mn el awl l akher

    // function deeh heya shkl el gadwl feeh el akher haykon 3aml ezay
    int s = 120; // shkl el khtot ykon helw //
    int r = 6;
    int n = 30;
    int p = 8;
    int gd = 15;
    int gs = 7;
    //el variables deeh 3ala shan shkl el gadwl ykon mazboot //
    cout << "Final League Standings:\n";
    cout << string(s, '-') << "\n";
    cout << left << setw(r) << "Rank"
        << "          | " << setw(n) << "Team Name"
        << "          | " << setw(p) << "Points"
        << "          | " << setw(gd) << "Goal Differnce"
        << "          | " << setw(gs) << "Goals Scored" << "\n";
    cout << string(s, '-') << "\n";
    // dool shakl el upper table //
    for (int i = 0; i < l.team_count; i++) {

        cout << left << setw(r) << (i + 1)
            /*dool tb3 # include iomanip
               left and  setw dool el far2 been el amakn been kol string */

            << "          | " << setw(n) << table[i].name
            << "          | " << setw(p) << table[i].points
            << "          | " << setw(gd) << table[i].goals_difference
            << "          | " << setw(gs) << table[i].goals_team_scored
            << "\n";
    }
    // dh lel gadwl nafso bel natyg el hathsl  for variables el kant feeh el struct //
    cout << string(s, '-') << "\n";
    cout << "                                                  May the best team win!\n";
    // the gd and gs is to make the user experience better (aka bonus )
}
//faris
void enterMatchResults(match schedule[], int total_matches, TableRecord table[], league l) {
    int roundNum;
    cout << "Enter round number to input results for: ";
    cin >> roundNum;

    // Check if this round already has results
    bool alreadyEntered = true;
    bool roundExists = false;

    for (int i = 0; i < total_matches; ++i) {
        if (schedule[i].round == roundNum) {
            roundExists = true;
            if (schedule[i].res.teamhgoals == -1 || schedule[i].res.teamagoals == -1) {
                alreadyEntered = false;
                break;
            }
        }
    }

    if (!roundExists) {
        cout << "No matches found for round " << roundNum << ".\n";
        return;
    }

    if (alreadyEntered) {
        cout << "Results for round " << roundNum << " have already been entered.\n";
        return;
    }
    //the goales for each team
    for (int i = 0; i < total_matches; ++i) {
        if (schedule[i].round == roundNum) {
            cout << "\nMatch: " << schedule[i].home << " vs " << schedule[i].away << "\n";
            cout << "Enter goals scored by " << schedule[i].home << ": ";
            cin >> schedule[i].res.teamhgoals;
            cout << "Enter goals scored by " << schedule[i].away << ": ";
            cin >> schedule[i].res.teamagoals;

            for (int t = 0; t < l.team_count; ++t) {
                if (table[t].name == schedule[i].home) {
                    table[t].goals_team_scored += schedule[i].res.teamhgoals;
                    table[t].goals_against += schedule[i].res.teamagoals;
                }
                else if (table[t].name == schedule[i].away) {
                    table[t].goals_team_scored += schedule[i].res.teamagoals;
                    table[t].goals_against += schedule[i].res.teamhgoals;
                }
            }
        }
    }

    calculateGoalDifference(table, l);
    sort(table, table + l.team_count, compareTeams);
    cout << "Points updated and table sorted.\n";
    cout << "Results for round " << roundNum << " recorded.\n";
}
//mohy
void ViewMatchesByRound(match schedule[], int total_matches) {
    if (total_matches == 0) {
        cout << "No matches scheduled yet.\n";
        return;
    }

    int round_number;
    cout << "Enter the round number you want to view: ";
    cin >> round_number;

    bool found = false;
    for (int i = 0; i < total_matches; ++i) {
        if (schedule[i].round == round_number) {
            found = true;

            cout << "Match: " << schedule[i].home << " vs " << schedule[i].away << "\n";

            if (schedule[i].startdate.year != 0) {
                cout << "Date: " << schedule[i].startdate.day << "/"
                    << schedule[i].startdate.month << "/"
                    << schedule[i].startdate.year << "\n";
                cout << "Time: " << schedule[i].starttime << "\n";
            }
            else {
                cout << "Date and Time: TBD\n";
            }

            if (schedule[i].res.teamhgoals == -1 || schedule[i].res.teamagoals == -1) {
                cout << "Result: Not played yet\n";
            }
            else {
                cout << "Result: " << schedule[i].home << " " << schedule[i].res.teamhgoals
                    << " - " << schedule[i].res.teamagoals << " " << schedule[i].away << "\n";
            }

            cout << "----------------------------------------\n";
        }
    }

    if (!found) {
        cout << "No matches found for Round " << round_number << ".\n";
    }
}
//yassin
void addPlayersToTeam(league& l) {
    if (l.team_count == 0) {
        cout << "No teams have been added yet.\n";
        return;
    }

    // List teams
    cout << "Available teams:\n";
    for (int i = 0; i < l.team_count; ++i) {
        cout << i + 1 << ". " << l.teams[i].name << endl;
    }

    int teamIndex;
    cout << "Enter the number of the team to add players to: ";
    cin >> teamIndex;
    cin.ignore();

    if (teamIndex < 1 || teamIndex > l.team_count) {
        cout << "Invalid team number.\n";
        return;
    }

    teamIndex--; // to match array index
    team& selectedTeam = l.teams[teamIndex];

    // Count existing players
    int currentPlayerCount = 0;
    for (int i = 0; i < 34; ++i) {
        if (!selectedTeam.players[i].name.empty()) {
            currentPlayerCount++;
        }
    }
      
    int addCount;
    cout << "How many players do you want to add? ";
    cin >> addCount;
    cin.ignore();

    if (addCount <= 0 || currentPlayerCount + addCount > 34) {
        cout << "Cannot add " << addCount << " players. Max 34 players allowed per team.\n";
        return;
    }

    for (int i = 0; i < addCount; ++i) {
        player& p = selectedTeam.players[currentPlayerCount + i];
        p.playerid = i + 1;

        cout << "Enter name: ";
        getline(cin, p.name);

        cout << "Enter Date of Birth (day month year): ";
        cin >> p.DOB.day >> p.DOB.month >> p.DOB.year;
        if (!IsValidDate(p.DOB)) {
            cout << "Invalid Date" << endl;
            return;
        }
        cin.ignore();

        cout << "Enter nationality: ";
        getline(cin, p.nationality);

        cout << "Enter position: ";
        getline(cin, p.position);

        cout << "Player added successfully.\n";
    }
}
//mohy
void viewPlayersForTeam(league& l) {
    if (l.team_count == 0) {
        cout << "No teams have been added yet.\n";
        return;
    }

    // List teams
    cout << "Available teams:\n";
    for (int i = 0; i < l.team_count; ++i) {
        cout << i + 1 << ". " << l.teams[i].name << endl;
    }

    int teamIndex;
    cout << "Enter the number of the team to view players: ";
    cin >> teamIndex;
    cin.ignore();
    system("cls");
    if (teamIndex < 1 || teamIndex > l.team_count) {
        cout << "Invalid team number.\n";
        return;
    }

    teamIndex--; // Adjust for array index
    team& selectedTeam = l.teams[teamIndex];

    cout << "Players for team " << selectedTeam.name << ":\n";
    bool found = false;
    for (int i = 0; i < 34; ++i) {
        if (!selectedTeam.players[i].name.empty()) {
            found = true;
            cout << "Player ID: " << selectedTeam.players[i].playerid << "\n";
            cout << "Name: " << selectedTeam.players[i].name << "\n";
            cout << "Date of Birth: " << selectedTeam.players[i].DOB.day << "/"
                << selectedTeam.players[i].DOB.month << "/"
                << selectedTeam.players[i].DOB.year << "\n";
            cout << "Nationality: " << selectedTeam.players[i].nationality << "\n";
            cout << "Position: " << selectedTeam.players[i].position << "\n";
            cout << "------------------------------------------\n";
        }
    }

    if (!found) {
        cout << "No players found for this team.\n";
    }
}
//mohy
void usermenu(league& epl, TableRecord table[], match schedule[], int total_matches) {
    int choice;
    while (true) {
        cout << "Welcome, user\n";
        cout << "1. view league table\n";
        cout << "2. view teams \n";
        cout << "3. view player\n";
        cout << "4. view league schedule\n";
        cout << "5. view match details and result\n";
        cout << "6. log out\n";
        cin >> choice;
        system("cls");
        switch (choice) {
        case 1:
            ViewTable(table, epl);
            break;
        case 2:
            viewteams(epl);
            break;
        case 3:
            viewPlayersForTeam(epl);
            break;
        case 4:
            DisplaySchedule(schedule, total_matches);
            break;
        case 5:
            ViewMatchesByRound(schedule, total_matches);
            break;
        case 6:
            return;
        }
    }
}
//ramy
void signUp(league& epl, TableRecord table[], match schedule[], int total_matches) {
    ofstream fout("users.txt", ios::app); // Append mode
    if (!fout) {
        cerr << "Failed to open users.txt for writing.\n";
        return;
    }
    string username, password;

    cout << "Enter user ID: ";
    cin >> users[user_count].id;
    cout << "Enter username: ";
    cin >> username;
    for (int i = 0; i < user_count; i++) {
        if (users[i].username == username) {
            cout << "Username already exists. Try a different one.\n";
            return;
        }
    }
    cout << "Enter password: ";
    cin >> password;

    users[user_count].username = username;
    users[user_count].password = password;
    users[user_count].role = "user";

    // Save to file
    fout << users[user_count].id << ' '
        << users[user_count].username << ' '
        << users[user_count].password << ' '
        << users[user_count].role << '\n';

    fout.close();
    user_count++;
    system("cls");
    cout << "User registered successfully.\n";
    usermenu(epl, table, schedule, total_matches);
}


int main() {
    date startDate = { 0, 0, 0 };
    match schedule[190] = {};
    league epl = {};
    epl.team_count = 0;
    TableRecord table[20] = {};
    admininitialization();
    loadUsers();
    string role;
    int choice;

    static int total_matches = 0;
    static int rounds = 0;
    static int matches_per_round = 0;

    loadLeagueData(epl, schedule, total_matches, table, startDate);
    while (true) {
        cout << "Welcome to the Egyptian Premier League\n";
        cout << "1. Sign Up\n";
        cout << "2. Log In\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        system("cls");

        switch (choice) {
        case 1:
            signUp(epl, table, schedule, total_matches);
            break;
        case 2:
            if (logIn(role)) {
                if (role == "admin") {
                    while (true) {
                        cout << "Welcome, admin\n";
                        cout << "1. Enter season start date\n";
                        cout << "2. Generate schedule\n";
                        cout << "3. Add teams\n";
                        cout << "4. add players\n";
                        cout << "5. enter result\n";
                        cout << "6. show leage table\n";
                        cout << "7. view teams \n";
                        cout << "8. view players \n";
                        cout << "9. view match details and result\n";
                        cout << "10. Logout\n";
                        cin >> choice;
                        system("cls");


                        switch (choice) {
                        case 1:
                            cout << "Enter season start date (day month year): ";
                            cin >> startDate.day >> startDate.month >> startDate.year;
                            if (!IsValidDate(startDate)) {
                                cout << "invalid date" << endl;
                                break;
                            }
                            cout << "Start date recorded.\n";
                            break;
                        case 2:
                            GenerateSchedule(schedule, epl, total_matches, rounds, matches_per_round);
                            if (total_matches > 0) {
                                if (startDate.year != 0) {
                                    SetStartDate(schedule, startDate, total_matches, rounds, matches_per_round);
                                }
                                DisplaySchedule(schedule, total_matches);
                            }
                            else {
                                cout << "Please add teams and generate schedule first.\n";
                            }
                            break;
                        case 3:
                            addteams(epl, table);
                            break;
                        case 4:
                            addPlayersToTeam(epl);
                            break;
                        case 5:
                            enterMatchResults(schedule, total_matches, table, epl);
                            calculatePoints(table, epl, schedule, total_matches);
                            cout << "Points updated.\n";
                            break;
                        case 6:
                            ViewTable(table, epl);
                            break;
                        case 7:
                            viewteams(epl);
                            break;
                        case 8:
                            viewPlayersForTeam(epl);
                            break;
                        case 9:
                            ViewMatchesByRound(schedule, total_matches);
                            break;
                        case 10:
                            saveLeagueData(epl, schedule, total_matches, table, startDate);
                            goto  login_menu;
                        default:
                            cout << "Invalid choice.\n";
                        }
                    }
                }
                else {
                    usermenu(epl, table, schedule, total_matches);
                }
            }
            break;
        case 3:
            cout << "Exiting...\n";
            saveLeagueData(epl, schedule, total_matches, table, startDate);
            return 0;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    login_menu:
        continue;
    }

}
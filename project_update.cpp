#include<iostream>
#include<fstream>
#include<ctime>
using namespace std;

const int rows = 5;
const int cols = 5;
const int max_employee = 10;

struct Employee
{
    char username[50];  // employee username
    char password[50];  // employee password
    int id;             // employee ID number
};



char movieNames[5][100] = {   // 2D array holding up to 5 movie names as global
    "Batman Beyond the Batverse",
    "Ubaida: The Unsung Driver",
    "Conjuring The Last Rites",
    "Hunger Games",  
    "Uncharted"
};

int totalMovies = 5; 



int refreshHours = 24;  // For auto refresh feature in threater management system 
time_t lastResetTime;   // stores the exact time of the last seat reset    

//For reset seats to open
void resetAllSeats(char seats[5][3][rows][cols])
{
    for (int m = 0; m < 5; m++)           
        for (int s = 0; s < 3; s++)       
            for (int i = 0; i < rows; i++) 
                for (int j = 0; j < cols; j++) 
                    seats[m][s][i][j] = 'O';  

    lastResetTime = time(0);  // This was made to record the time last reset happened
    cout << "All seats have been reset." << endl;
}

void checkAutoReset(char seats[5][3][rows][cols])

{          //This is made to check that if enough time has passed so seats must be reset

    time_t now = time(0);  // used to get the time that is now
    double secondsPassed = difftime(now, lastResetTime);//Diff ftn to check if time has passed when output is zero
    double secondsNeeded = refreshHours * 3600.0; //Used to convert hours to seconds for check 

    if (secondsPassed >= secondsNeeded)  // if the enough time has passed needed to reset the seat record will reset
    {
        cout << endl;
        cout << "Auto reset" << refreshHours << " hours passed. Resetting all seats." << endl;
        resetAllSeats(seats);  // Auto reset ftn used to reset seats
    }
}

//Time interval change ftn for both employee and the owner

// Shows current refresh interval and lets user change it
void changeRefreshTime()
{
    cout << "\nCurrent auto-refresh interval: " << refreshHours << " hours" << endl;
    cout << "Enter new interval in hours (e.g. 1, 6, 12, 24): ";
    cin >> refreshHours;  // update global refresh interval
    cout << "Refresh interval updated to " << refreshHours << " hours." << endl;
}


// Saves all employees from array into the employee file
void saveEmployees(Employee employees[], int count)
{
    ofstream file("employees.txt");  // allows over write data
    for (int i = 0; i < count; i++)  // loop through each employee
    {
        file << employees[i].id << " "
            << employees[i].username << " "
            << employees[i].password << endl;  // write id username password on one line
    }
    file.close();  // always close after writing
}

// Loads employees from file into array, returns how many were loaded
int loadEmployees(Employee employees[])
{
    ifstream file("employees.txt");  // open file for reading
    int count = 0;

    // keep reading until file ends or array is full
    while (count < max_employee &&
        file >> employees[count].id
        >> employees[count].username
        >> employees[count].password)
    {
        count++;  // one more employee successfully loaded
    }

    file.close();
    return count;  // return total employees loaded
}



// Saves current movie list to file
void saveMovies()
{
    ofstream file("movies.txt");         // open fresh (overwrite)
    file << totalMovies << endl;         // first line is the count
    for (int i = 0; i < totalMovies; i++) // loop through each movie
        file << movieNames[i] << endl;   // write each movie name on its own line
    file.close();
}

// Loads movies from file into global array
void loadMovies()
{
    ifstream file("movies.txt");
    if (!file) return;  // if file does not exist, keep default movies

    file >> totalMovies;  // read the count from first line
    file.ignore();        // discard the leftover newline after the number

    for (int i = 0; i < totalMovies; i++)  // loop through each movie
        file.getline(movieNames[i], 100);  // read full name including spaces

    file.close();
}


// First menu shown — asks who the person is
void roleMenu(int& choice)
{
    cout << endl << "----------- UMA THEATRE -----------" << endl;
    cout << "1. Customer" << endl;
    cout << "2. Employee" << endl;
    cout << "3. Owner" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;  // store user's role choice
}

// Customer menu
void welcomeMenu(int& choice)
{
    cout << endl << "----------- CUSTOMER MENU -----------" << endl;
    cout << "1. View Movie List" << endl;
    cout << "2. Book Ticket" << endl;
    cout << "3. Cancel Booking" << endl;
    cout << "4. Show Remaining Seats" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;
}

// Employee menu
void employeeMenu(int& choice)
{
    cout << endl << "----------- EMPLOYEE MENU -----------" << endl;
    cout << "1. View Movie List" << endl;
    cout << "2. Book Ticket (50% discount)" << endl;
    cout << "3. Cancel Booking" << endl;
    cout << "4. Show Remaining Seats" << endl;
    cout << "5. Change Movies" << endl;
    cout << "6. Change Auto-Refresh Time" << endl;
    cout << "7. Logout" << endl;
    cout << "Enter choice: ";
    cin >> choice;
}

// Owner menu — full access
void ownerMenu(int& choice)
{
    cout << endl << "----------- OWNER MENU -----------" << endl;
    cout << "1. View Movie List" << endl;
    cout << "2. Book Ticket (FREE)" << endl;
    cout << "3. Cancel Booking" << endl;
    cout << "4. Show Remaining Seats" << endl;
    cout << "5. Change Movies" << endl;
    cout << "6. Change Auto-Refresh Time" << endl;
    cout << "7. Manual Seat Reset" << endl;
    cout << "8. View Revenue" << endl;
    cout << "9. View Employee List" << endl;
    cout << "10. Add Employee" << endl;
    cout << "11. Remove Employee" << endl;
    cout << "12. Logout" << endl;
    cout << "Enter choice: ";
    cin >> choice;
}

// Prints all currently airing movies and show times
void showMovies()
{
    cout << endl << "------ Movies ------" << endl;
    for (int i = 0; i < totalMovies; i++)  // loop through current movies
        cout << i << ". " << movieNames[i] << endl;  // print index and name

    cout << endl << "------ Show Time ------" << endl;
    cout << "0. Morning" << endl;
    cout << "1. Evening" << endl;
    cout << "2. Night" << endl;
}

// Displays seat grid for a specific movie and show
void showSeats(char seats[5][3][rows][cols], int movie, int show)
{
    cout << endl << "   0 1 2 3 4" << endl;  // column header
    cout << "  -----------" << endl;

    for (int i = 0; i < rows; i++)  // loop through rows
    {
        cout << i << " | ";  // print row number

        for (int j = 0; j < cols; j++)  // loop through columns
            cout << seats[movie][show][i][j] << " ";  // O = open, X = booked

        cout << endl;
    }
}



// Returns ticket price based on row
int seatPrice(int row)
{
    switch (row)
    {
    case 0: return 1200;  // front row, most expensive
    case 1: return 1000;
    case 2: return 900;
    case 3: return 700;
    case 4: return 500;   // back row, cheapest
    }
    return 0;
}

// Shows snack menu and returns cost of chosen snack
int snackMenu()
{
    int choice;
    int cost = 0;  // default cost zero

    cout << endl << "------ Snack Menu ------" << endl;
    cout << "1. Burger (500)" << endl;
    cout << "2. Chips (250)" << endl;
    cout << "3. Icecream (150)" << endl;
    cout << "4. Drink (90)" << endl;
    cout << "5. Icecream Shake (500)" << endl;
    cout << "6. No Snack" << endl;
    cout << "Select snack: ";
    cin >> choice;

    switch (choice)
    {
    case 1: cost = 500; break;
    case 2: cost = 250; break;
    case 3: cost = 150; break;
    case 4: cost = 90;  break;
    case 5: cost = 500; break;
    case 6: cost = 0;   break;  // no snack chosen
    default: cout << "Invalid choice" << endl;
    }

    return cost;  // return snack cost to caller
}

// Books tickets — mode 0 = normal, 1 = employee (50% off), 2 = owner (free)
void bookTicket(char seats[5][3][rows][cols], int& totalRevenue, int mode)
{
    int movie, show;    // which movie and show the user picks
    int tickets;        // how many tickets they want
    int totalBill = 0;  // running total for this session

    showMovies();  // display available movies

    cout << "Select Movie (0-" << totalMovies - 1 << "): ";
    cin >> movie;  // directly used as array index

    cout << "Select Show Time (0-2): ";
    cin >> show;   // directly used as array index

    cout << "Enter number of tickets: ";
    cin >> tickets;  // owner can enter any number, no limit

    for (int t = 0; t < tickets; t++)  // loop for each ticket
    {
        cout << endl << "Ticket " << t + 1 << endl;

        showSeats(seats, movie, show);  // show seat layout before each ticket

        int row, col;  // plain integers, directly used as indexes

        cout << "Enter Row (0-4): ";
        cin >> row;

        cout << "Enter Column (0-4): ";
        cin >> col;

        if (seats[movie][show][row][col] == 'X')  // seat already taken
        {
            cout << "Seat already booked! Try again." << endl;
            t--;      // don't count this failed attempt
            continue; // ask again for this ticket
        }

        seats[movie][show][row][col] = 'X';  // mark seat as booked

        int bill = 0;  // start bill at zero

        if (mode == 2)  // owner gets everything free
        {
            bill = 0;
            cout << "Owner booking — FREE." << endl;
        }
        else  // customer or employee
        {
            bill = seatPrice(row);  // base price from row number

            if (mode == 1)  // employee gets 50% discount
            {
                bill = bill / 2;  // divide by 2 = 50% off
                cout << "Employee discount applied — 50% off." << endl;
            }
            else  // customer — check member passcode
            {
                int passcode;
                cout << "Enter member passcode (0 if none): ";
                cin >> passcode;

                if (passcode == 3469)  // correct member passcode
                {
                    bill = bill * 0.8;  // 20% discount — keep 80% of price
                    cout << "20% member discount applied." << endl;
                }
            }

            int snackCost = snackMenu();  // ask for snack and get its cost
            bill = bill + snackCost;       // add snack to ticket price
        }

        cout << "Ticket Price = " << bill << " Rs" << endl;
        totalBill += bill;  // add to session total
    }

    cout << endl << "------ Receipt ------" << endl;
    cout << "Tickets Booked: " << tickets << endl;
    cout << "Total Bill: " << totalBill << " Rs" << endl;

    totalRevenue += totalBill;  // add to overall theatre revenue

    ofstream file("booking.txt", ios::app);  // append to booking file
    file << "Movie " << movie << " Show " << show
        << " Tickets " << tickets << " Bill " << totalBill << endl;
    file.close();  // close file after writing
}

// Cancels a specific seat
void cancelBooking(char seats[5][3][rows][cols])
{
    int movie, show, row, col;  // all plain integers, directly used as indexes

    cout << "Enter movie number (0-" << totalMovies - 1 << "): ";
    cin >> movie;

    cout << "Enter show time (0-2): ";
    cin >> show;

    cout << "Enter row (0-4): ";
    cin >> row;

    cout << "Enter column (0-4): ";
    cin >> col;

    if (seats[movie][show][row][col] == 'O')  // already empty
        cout << "Seat is already empty!" << endl;
    else
    {
        seats[movie][show][row][col] = 'O';  // set back to open
        cout << "Booking Cancelled." << endl;
    }
}

// ============================================================
// EMPLOYEE AND OWNER SHARED FUNCTIONS
// ============================================================

// Lets authorised user change what movies are airing (max 5)
void changeMovies()
{
    int newCount;
    cout << endl << "How many movies to air (1-5): ";
    cin >> newCount;

    if (newCount < 1 || newCount > 5)  // enforce the 1-5 limit
    {
        cout << "Invalid. Must be between 1 and 5." << endl;
        return;  // exit function early
    }

    cin.ignore();  // discard leftover newline before reading names

    for (int i = 0; i < newCount; i++)  // loop for each movie
    {
        cout << "Enter name for Movie " << i << ": ";
        cin.getline(movieNames[i], 100);  // read full name including spaces
    }

    totalMovies = newCount;  // update global movie count
    saveMovies();            // save updated list to file
    cout << "Movies updated successfully!" << endl;
}

// ============================================================
// OWNER ONLY FUNCTIONS
// ============================================================

// Shows all employees — owner only
void viewEmployees(Employee employees[], int count)
{
    if (count == 0)
    {
        cout << "No employees on record." << endl;
        return;
    }

    cout << endl << "------ Employee List ------" << endl;
    for (int i = 0; i < count; i++)  // loop through all employees
        cout << "ID: " << employees[i].id
        << " | Username: " << employees[i].username << endl;  // show id and username only
}

// Adds a new employee — owner only
void addEmployee(Employee employees[], int& count)
{
    if (count >= max_employee)  // check if array is full
    {
        cout << "Employee list is full!" << endl;
        return;
    }

    cout << "Enter new employee ID: ";
    cin >> employees[count].id;  // store ID in next available slot

    cout << "Enter username: ";
    cin >> employees[count].username;

    cout << "Enter password: ";
    cin >> employees[count].password;

    count++;  // one more employee now exists
    saveEmployees(employees, count);  // save to file immediately
    cout << "Employee added successfully!" << endl;
}

// Removes an employee by ID — owner only
void removeEmployee(Employee employees[], int& count)
{
    int targetID;
    cout << "Enter employee ID to remove: ";
    cin >> targetID;

    int foundAt = -1;  // -1 means not found yet

    for (int i = 0; i < count; i++)  // search through all employees
    {
        if (employees[i].id == targetID)
        {
            foundAt = i;  // remember the position
            break;        // stop searching once found
        }
    }

    if (foundAt == -1)
    {
        cout << "Employee not found!" << endl;
        return;
    }

    for (int i = foundAt; i < count - 1; i++)  // shift all employees after removed one left
        employees[i] = employees[i + 1];  // copy next slot into current slot

    count--;  // one less employee now
    saveEmployees(employees, count);  // save updated list to file
    cout << "Employee removed successfully!" << endl;
}

// Shows total revenue — owner only
void showRevenue(int totalRevenue)
{
    cout << "Total Revenue = " << totalRevenue << " Rs" << endl;

    ofstream file("revenue.txt", ios::app);  // append to revenue file
    file << "Revenue " << totalRevenue << endl;
    file.close();
}


// Checks employee login, returns true if successful
bool employeeLogin(Employee employees[], int count)
{
    char username[50];
    char password[50];
    int attempts = 0;  // count failed attempts

    while (attempts < 3)  // allow max 3 tries
    {
        cout << endl << "--- Employee Login ---" << endl;
        cout << "Username: ";
        cin >> username;

        cout << "Password: ";
        cin >> password;

        for (int i = 0; i < count; i++)  // check against all stored employees
        {
            if (strcmp(employees[i].username, username) == 0 &&  // username matches
                strcmp(employees[i].password, password) == 0)    // password matches
            {
                cout << "Login successful! Welcome, " << username << endl;
                return true;  // login worked
            }
        }

        attempts++;           // wrong details
        cout << "\a";         // beep for wrong password
        cout << "Wrong username or password. Attempts left: " << 3 - attempts << endl;
    }

    cout << "Too many failed attempts. Access denied." << endl;
    return false;  // login failed after 3 tries
}

// Checks owner login, returns true if successful
bool ownerLogin()
{
    char password[50];
    int attempts = 0;

    while (attempts < 3)  // allow max 3 tries
    {
        cout << endl << "--- Owner Login ---" << endl;
        cout << "Password: ";
        cin >> password;

        if (strcmp(password, "owner1234") == 0)  // hardcoded owner password
        {
            cout << "Owner access granted!" << endl;
            return true;
        }

        attempts++;
        cout << "\a";  // beep for wrong password
        cout << "Wrong password. Attempts left: " << 3 - attempts << endl;
    }

    cout << "Too many failed attempts. Access denied." << endl;
    return false;
}


// Runs the customer session
void runCustomer(char seats[5][3][rows][cols], int& totalRevenue)
{
    int choice;

    do
    {
        checkAutoReset(seats);  // check if auto-reset is due before each menu
        welcomeMenu(choice);

        switch (choice)
        {
        case 1: showMovies(); break;

        case 2:
            bookTicket(seats, totalRevenue, 0);  // mode 0 = customer (normal price)
            break;

        case 3: cancelBooking(seats); break;

        case 4:
        {
            int movie, show;
            cout << "Enter movie number (0-" << totalMovies - 1 << "): ";
            cin >> movie;
            cout << "Enter show time (0-2): ";
            cin >> show;
            showSeats(seats, movie, show);
            break;
        }

        case 5: cout << "Goodbye!" << endl; break;

        default: cout << "Invalid choice" << endl;
        }

    } while (choice != 5);
}

// Runs the employee session
void runEmployee(char seats[5][3][rows][cols], int& totalRevenue)
{
    int choice;

    do
    {
        checkAutoReset(seats);  // check auto-reset before each menu
        employeeMenu(choice);

        switch (choice)
        {
        case 1: showMovies(); break;

        case 2:
            bookTicket(seats, totalRevenue, 1);  // mode 1 = employee (50% discount)
            break;

        case 3: cancelBooking(seats); break;

        case 4:
        {
            int movie, show;
            cout << "Enter movie number (0-" << totalMovies - 1 << "): ";
            cin >> movie;
            cout << "Enter show time (0-2): ";
            cin >> show;
            showSeats(seats, movie, show);
            break;
        }

        case 5: changeMovies(); break;       // employee can change movies

        case 6: changeRefreshTime(); break;  // employee can change refresh interval

        case 7: cout << "Logged out." << endl; break;

        default: cout << "Invalid choice" << endl;
        }

    } while (choice != 7);
}

// Runs the owner session
void runOwner(char seats[5][3][rows][cols], int& totalRevenue, Employee employees[], int& empCount)
{
    int choice;

    do
    {
        checkAutoReset(seats);  // check auto-reset before each menu
        ownerMenu(choice);

        switch (choice)
        {
        case 1: showMovies(); break;

        case 2:
            bookTicket(seats, totalRevenue, 2);  // mode 2 = owner (completely free)
            break;

        case 3: cancelBooking(seats); break;

        case 4:
        {
            int movie, show;
            cout << "Enter movie number (0-" << totalMovies - 1 << "): ";
            cin >> movie;
            cout << "Enter show time (0-2): ";
            cin >> show;
            showSeats(seats, movie, show);
            break;
        }

        case 5: changeMovies(); break;              // change movie list

        case 6: changeRefreshTime(); break;         // change refresh interval

        case 7: resetAllSeats(seats); break;        // manual reset — owner only

        case 8: showRevenue(totalRevenue); break;   // revenue — owner only

        case 9: viewEmployees(employees, empCount); break;  // employee list — owner only

        case 10: addEmployee(employees, empCount); break;   // add employee — owner only

        case 11: removeEmployee(employees, empCount); break; // remove employee — owner only

        case 12: cout << "Logged out." << endl; break;

        default: cout << "Invalid choice" << endl;
        }

    } while (choice != 12);
}


int main()
{
    char seats[5][3][rows][cols];  // 4D array: [movie][show][row][col]
    int totalRevenue = 0;          // starts at 0, grows as tickets are sold
    int choice;

    Employee employees[max_employee];  // array to hold all employee records
    int empCount = 0;                   // how many employees currently exist

    empCount = loadEmployees(employees);  // load employees from file at startup
    loadMovies();                         // load current movies from file at startup
    lastResetTime = time(0);              // set last reset time to right now on startup

    // initialise every seat to open before anyone books
    for (int m = 0; m < 5; m++)
        for (int s = 0; s < 3; s++)
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    seats[m][s][i][j] = 'O';  // O = open

    do  // keep showing role menu until user exits
    {
        checkAutoReset(seats);  // check auto-reset at the top of every loop
        roleMenu(choice);

        switch (choice)
        {
        case 1:
            runCustomer(seats, totalRevenue);  // no login needed for customer
            break;

        case 2:
            if (employeeLogin(employees, empCount))  // must pass login first
                runEmployee(seats, totalRevenue);
            break;

        case 3:
            if (ownerLogin())  // must pass login first
                runOwner(seats, totalRevenue, employees, empCount);
            break;

        case 4:
            cout << "Goodbye!" << endl;  // exit the program
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 4);

    return 0;
}
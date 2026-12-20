
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const int MAX_COMPLAINTS = 100;
const int MAX_TEAMS = 10;


struct Complaint
{
    int id;
    char citizen[50];
    char location[50];
    char problem[50];

    int severity;
    int affected;
    int emergency;
    int priority;

    int status;
    int teamID;
};

struct Team
{
    int id;
    char name[50];
    char specialty[50];

    int available;
    int complaintID;
};

Complaint complaints[MAX_COMPLAINTS];
Team teams[MAX_TEAMS];

int complaintCount = 0;
int teamCount = 0;

// used binary Max Heap stores complaint indexes
int heap[MAX_COMPLAINTS];
int heapSize = 0;


// Calculate priority
int calculatePriority(int severity,
                      int affected,
                      int emergency)
{
    return (severity * 20)
           + (affected * 10)
           + (emergency * 30);
}


// Swap two heap elements
void swapHeap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}


// Check whether complaint has higher priority
bool higherPriority(int a, int b)
{
    if (complaints[a].priority >
        complaints[b].priority)
    {
        return true;
    }

    if (complaints[a].priority ==
        complaints[b].priority)
    {
        return complaints[a].id <
               complaints[b].id;
    }

    return false;
}


// Insert complaint into heap
void insertHeap(int complaintIndex)
{
    if (heapSize >= MAX_COMPLAINTS)
    {
        cout << "Heap is full!\n";
        return;
    }

    heap[heapSize] = complaintIndex;

    int child = heapSize;
    heapSize++;

    while (child > 0)
    {
        int parent = (child - 1) / 2;

        if (higherPriority(heap[child],
                           heap[parent]))
        {
            swapHeap(heap[child],
                     heap[parent]);

            child = parent;
        }
        else
        {
            break;
        }
    }
}


// Remove highest priority complaint
int extractMax()
{
    if (heapSize == 0)
    {
        return -1;
    }

    int highest = heap[0];

    heap[0] = heap[heapSize - 1];
    heapSize--;

    int parent = 0;

    while (true)
    {
        int left = 2 * parent + 1;
        int right = 2 * parent + 2;
        int largest = parent;

        if (left < heapSize &&
            higherPriority(heap[left],
                          heap[largest]))
        {
            largest = left;
        }

        if (right < heapSize &&
            higherPriority(heap[right],
                          heap[largest]))
        {
            largest = right;
        }

        if (largest != parent)
        {
            swapHeap(heap[parent],
                     heap[largest]);

            parent = largest;
        }
        else
        {
            break;
        }
    }

    return highest;
}


// Search complaint by ID
int searchComplaint(int id)
{
    for (int i = 0; i < complaintCount; i++)
    {
        if (complaints[i].id == id)
        {
            return i;
        }
    }

    return -1;
}


// Register new complaint
void registerComplaint()
{
    if (complaintCount >= MAX_COMPLAINTS)
    {
        cout << "Complaint storage is full!\n";
        return;
    }

    Complaint c;

    c.id = 1001 + complaintCount;

    cout << "\nCitizen Name: ";
    cin >> ws;
    cin.getline(c.citizen, 50);

    cout << "Location: ";
    cin.getline(c.location, 50);

    cout << "Problem Type: ";
    cin.getline(c.problem, 50);

    cout << "Severity (1-5): ";
    cin >> c.severity;

    cout << "Affected Population Level (1-5): ";
    cin >> c.affected;

    cout << "Emergency? (1=Yes, 0=No): ";
    cin >> c.emergency;

    if (c.severity < 1 || c.severity > 5 ||
        c.affected < 1 || c.affected > 5 ||
        (c.emergency != 0 && c.emergency != 1))
    {
        cout << "Invalid input!\n";
        return;
    }

    c.priority = calculatePriority(
        c.severity,
        c.affected,
        c.emergency
    );

    c.status = 0;
    c.teamID = -1;

    complaints[complaintCount] = c;

    insertHeap(complaintCount);

    complaintCount++;

    cout << "\nComplaint Registered Successfully!\n";
    cout << "Complaint ID: " << c.id << endl;
    cout << "Priority Score: " << c.priority << endl;
}


// Add repair team
void addTeam()
{
    if (teamCount >= MAX_TEAMS)
    {
        cout << "Team storage is full!\n";
        return;
    }

    Team t;

    t.id = 1 + teamCount;

    cout << "\nTeam Name: ";
    cin >> ws;
    cin.getline(t.name, 50);

    cout << "Team Specialty: ";
    cin.getline(t.specialty, 50);

    t.available = 1;
    t.complaintID = -1;

    teams[teamCount] = t;
    teamCount++;

    cout << "Repair Team Added Successfully!\n";
    cout << "Team ID: " << t.id << endl;
}


// Dispatch highest priority complaint
void dispatchComplaint()
{
    int availableTeam = -1;

    for (int i = 0; i < teamCount; i++)
    {
        if (teams[i].available == 1)
        {
            availableTeam = i;
            break;
        }
    }

    if (availableTeam == -1)
    {
        cout << "No repair team available!\n";
        return;
    }

    int index = extractMax();

    if (index == -1)
    {
        cout << "No pending complaints!\n";
        return;
    }

    complaints[index].status = 1;

    complaints[index].teamID =
        teams[availableTeam].id;

    teams[availableTeam].available = 0;

    teams[availableTeam].complaintID =
        complaints[index].id;

    cout << "\nComplaint Dispatched Successfully!\n";

    cout << "Complaint ID: "
         << complaints[index].id << endl;

    cout << "Problem: "
         << complaints[index].problem << endl;

    cout << "Priority: "
         << complaints[index].priority << endl;

    cout << "Assigned Team: "
         << teams[availableTeam].name << endl;
}


// Update complaint status
void updateStatus()
{
    int id;

    cout << "\nEnter Complaint ID: ";
    cin >> id;

    int index = searchComplaint(id);

    if (index == -1)
    {
        cout << "Complaint Not Found!\n";
        return;
    }

    if (complaints[index].status == 0 ||
        complaints[index].status == 3)
    {
        cout << "Complaint must be assigned first!\n";
        return;
    }

    cout << "\n1. In Progress\n";
    cout << "2. Completed\n";

    int choice;
    cout << "Choose Status: ";
    cin >> choice;

    if (choice == 1)
    {
        complaints[index].status = 2;
        cout << "Status Updated: In Progress\n";
    }
    else if (choice == 2)
    {
        complaints[index].status = 3;

        // Release assigned team
        for (int i = 0; i < teamCount; i++)
        {
            if (teams[i].complaintID == id)
            {
                teams[i].available = 1;
                teams[i].complaintID = -1;
            }
        }

        cout << "Repair Completed Successfully!\n";
        cout << "Repair Team is now Available.\n";
    }
    else
    {
        cout << "Invalid Choice!\n";
    }
}


// Display one complaint
void displayComplaint(Complaint c)
{
    cout << "\n----------------------------\n";

    cout << "ID: " << c.id << endl;
    cout << "Citizen: " << c.citizen << endl;
    cout << "Location: " << c.location << endl;
    cout << "Problem: " << c.problem << endl;
    cout << "Severity: " << c.severity << endl;
    cout << "Affected Level: " << c.affected << endl;
    cout << "Emergency: " << c.emergency << endl;
    cout << "Priority: " << c.priority << endl;
    cout << "Team ID: " << c.teamID << endl;

    if (c.status == 0)
        cout << "Status: Pending\n";

    else if (c.status == 1)
        cout << "Status: Assigned\n";

    else if (c.status == 2)
        cout << "Status: In Progress\n";

    else
        cout << "Status: Completed\n";
}


// Search and display
void searchByID()
{
    int id;

    cout << "\nEnter Complaint ID: ";
    cin >> id;

    int index = searchComplaint(id);

    if (index == -1)
    {
        cout << "Complaint Not Found!\n";
    }
    else
    {
        displayComplaint(complaints[index]);
    }
}


// Display all complaints
void displayAll()
{
    if (complaintCount == 0)
    {
        cout << "No complaints registered!\n";
        return;
    }

    for (int i = 0; i < complaintCount; i++)
    {
        displayComplaint(complaints[i]);
    }
}


// Display pending requests in priority order
void displayPriorityQueue()
{
    cout << "\nPending Complaints:\n";

    if (heapSize == 0)
    {
        cout << "No pending complaints!\n";
        return;
    }

    // Copy heap so display doesn't destroy original
    int tempHeap[MAX_COMPLAINTS];
    int tempSize = heapSize;

    for (int i = 0; i < heapSize; i++)
    {
        tempHeap[i] = heap[i];
    }

    // Temporarily use copied heap
    int originalSize = heapSize;

    for (int i = 0; i < tempSize; i++)
    {
        int index = extractMax();

        cout << "ID: " << complaints[index].id
             << " | Problem: " << complaints[index].problem
             << " | Priority: " << complaints[index].priority
             << endl;
    }

    // Restore original heap
    heapSize = originalSize;

    for (int i = 0; i < originalSize; i++)
    {
        heap[i] = tempHeap[i];
    }
}


// Team report
void displayTeams()
{
    if (teamCount == 0)
    {
        cout << "No repair teams registered!\n";
        return;
    }

    for (int i = 0; i < teamCount; i++)
    {
        cout << "\nTeam ID: " << teams[i].id;
        cout << "\nName: " << teams[i].name;
        cout << "\nSpecialty: " << teams[i].specialty;

        if (teams[i].available == 1)
            cout << "\nStatus: Available\n";
        else
            cout << "\nStatus: Busy\n";
    }
}


// Generate report file
void generateReport()
{
    ofstream file("civicflow_report.txt");

    if (!file)
    {
        cout << "Unable to create report file!\n";
        return;
    }

    file << "CIVICFLOW COMMUNITY REPAIR REPORT\n";
    file << "================================\n";

    for (int i = 0; i < complaintCount; i++)
    {
        file << "\nComplaint ID: "
             << complaints[i].id;

        file << "\nCitizen: "
             << complaints[i].citizen;

        file << "\nLocation: "
             << complaints[i].location;

        file << "\nProblem: "
             << complaints[i].problem;

        file << "\nPriority: "
             << complaints[i].priority;

        file << "\nTeam ID: "
             << complaints[i].teamID;

        file << "\nStatus: "
             << complaints[i].status;

        file << "\n----------------------------\n";
    }

    file.close();

    cout << "Report Generated Successfully!\n";
    cout << "File: civicflow_report.txt\n";
}


// Main menu
int main()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       CIVICFLOW SYSTEM\n";
        cout << " COMMUNITY REPAIR & RESOURCE ENGINE\n";
        cout << "====================================\n";

        cout << "1. Register Complaint\n";
        cout << "2. Add Repair Team\n";
        cout << "3. Dispatch Highest Priority Complaint\n";
        cout << "4. Update Complaint Status\n";
        cout << "5. Search Complaint by ID\n";
        cout << "6. Display All Complaints\n";
        cout << "7. Display Pending Priority Queue\n";
        cout << "8. Display Repair Teams\n";
        cout << "9. Generate Report\n";
        cout << "0. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registerComplaint();
                break;

            case 2:
                addTeam();
                break;

            case 3:
                dispatchComplaint();
                break;

            case 4:
                updateStatus();
                break;

            case 5:
                searchByID();
                break;

            case 6:
                displayAll();
                break;

            case 7:
                displayPriorityQueue();
                break;

            case 8:
                displayTeams();
                break;

            case 9:
                generateReport();
                break;

            case 0:
                cout << "Exiting CivicFlow...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}

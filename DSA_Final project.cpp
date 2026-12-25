#include <iostream>
#include <string>
using namespace std;
const int SIZE = 4;
const int CAPACITY = 3;
const int STACK_SIZE = 10;
const int LOCATIONS = 4;
struct Equipment
{
    int id;
    string name;
    string location;
    string borrower;
};
struct WaitQueue
{
    string arr[CAPACITY];
    int front;
    int rear;
    int count;
    WaitQueue()
    {
        front = 0;
        rear = -1;
        count = 0;
    }
};
struct HistoryNode
{
    int eventID;
    string event;
    int itemID;
    string student;
    HistoryNode* next;
};
struct UndoRecord
{
    int eventID;
    int itemIndex;
    string student;
};
struct UndoStack
{
    UndoRecord arr[STACK_SIZE];
    int top;
    UndoStack()
    {
        top = -1;
    }
};
string locationNames[LOCATIONS] = {
    "Gate", "Help Desk", "Lab", "Library"
};
int campusMap[LOCATIONS][LOCATIONS] = {
    {0, 0, 4, 2},
    {0, 0, 2, 3},
    {4, 2, 0, 0},
    {2, 3, 0, 0}
};
int nextEventID = 1;
// Catalog
void display(Equipment items[])
{
    cout << "\nID\tName\t\tLocation\tBorrower\n";
    for (int i = 0; i < SIZE; i++)
    {
        cout << items[i].id << "\t"
            << items[i].name << "\t\t"
            << items[i].location << "\t\t";
        if (items[i].borrower == "")
            cout << "Available";
        else
            cout << items[i].borrower;
        cout << endl;
    }
}
int search(Equipment items[], int id)
{
    for (int i = 0; i < SIZE; i++)
    {
        if (items[i].id == id)
            return i;
    }
    return -1;
}
void showItem(Equipment items[], int index)
{
    cout << "Name: " << items[index].name << endl;
    cout << "Location: " << items[index].location << endl;
    if (items[index].borrower == "")
        cout << "Status: Available\n";
    else
        cout << "Borrowed by: " << items[index].borrower << endl;
}
// History linked list
void addHistory(HistoryNode*& head, string event, int itemID,
    string student, int& savedEventID)
{
    HistoryNode* newNode = new HistoryNode;
    newNode->eventID = nextEventID++;
    newNode->event = event;
    newNode->itemID = itemID;
    newNode->student = student;
    newNode->next = NULL;
    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        HistoryNode* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    savedEventID = newNode->eventID;
}
void displayHistory(HistoryNode* head)
{
    if (head == NULL)
    {
        cout << "No history available.\n";
        return;
    }
    cout << "\nEvent ID\tEvent\t\tItem ID\tStudent\n";
    HistoryNode* temp = head;
    while (temp != NULL)
    {
        cout << temp->eventID << "\t\t"
            << temp->event << "\t\t"
            << temp->itemID << "\t"
            << temp->student << endl;
        temp = temp->next;
    }
}
int countHistory(HistoryNode* head)
{
    if (head == NULL)
        return 0;
    return 1 + countHistory(head->next);
}
void deleteHistory(HistoryNode*& head, int eventID)
{
    if (head == NULL)
        return;
    if (head->eventID == eventID)
    {
        HistoryNode* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    HistoryNode* current = head;
    while (current->next != NULL)
    {
        if (current->next->eventID == eventID)
        {
            HistoryNode* temp = current->next;
            current->next = temp->next;
            delete temp;
            return;
        }
        current = current->next;
    }
}
void freeHistory(HistoryNode*& head)
{
    while (head != NULL)
    {
        HistoryNode* temp = head;
        head = head->next;
        delete temp;
    }
}
// Undo stack
void clearUndo(UndoStack& undo)
{
    undo.top = -1;
}
bool isUndoEmpty(UndoStack& undo)
{
    return undo.top == -1;
}
bool isUndoFull(UndoStack& undo)
{
    return undo.top == STACK_SIZE - 1;
}
void pushUndo(UndoStack& undo, int eventID, int itemIndex, string student)
{
    if (isUndoFull(undo))
    {
        cout << "Undo stack is full. This checkout cannot be undone.\n";
        return;
    }
    undo.top++;
    undo.arr[undo.top].eventID = eventID;
    undo.arr[undo.top].itemIndex = itemIndex;
    undo.arr[undo.top].student = student;
}
bool popUndo(UndoStack& undo, UndoRecord& record)
{
    if (isUndoEmpty(undo))
        return false;
    record = undo.arr[undo.top];
    undo.top--;
    return true;
}
// Waiting queue
bool isQueueEmpty(WaitQueue& q)
{
    return q.count == 0;
}
bool isQueueFull(WaitQueue& q)
{
    return q.count == CAPACITY;
}
bool isInQueue(WaitQueue& q, string student)
{
    for (int i = 0; i < q.count; i++)
    {
        int pos = (q.front + i) % CAPACITY;
        if (q.arr[pos] == student)
            return true;
    }
    return false;
}
bool enqueue(WaitQueue& q, string student)
{
    if (isQueueFull(q))
    {
        cout << "Waiting queue is full.\n";
        return false;
    }
    q.rear = (q.rear + 1) % CAPACITY;
    q.arr[q.rear] = student;
    q.count++;
    cout << "Added to waiting queue.\n";
    return true;
}
string dequeue(WaitQueue& q)
{
    if (isQueueEmpty(q))
        return "";
    string student = q.arr[q.front];
    q.front = (q.front + 1) % CAPACITY;
    q.count--;
    if (q.count == 0)
    {
        q.front = 0;
        q.rear = -1;
    }
    return student;
}
void displayQueue(WaitQueue& q)
{
    if (isQueueEmpty(q))
    {
        cout << "Waiting queue is empty.\n";
        return;
    }
    cout << "Waiting students: ";
    for (int i = 0; i < q.count; i++)
    {
        int pos = (q.front + i) % CAPACITY;
        cout << q.arr[pos] << " ";
    }
    cout << endl;
}
// Checkout and return
void checkout(Equipment items[], int index,
    UndoStack& undo, HistoryNode*& history)
{
    if (items[index].borrower != "")
    {
        cout << "Already borrowed. Join the waiting queue instead.\n";
        return;
    }
    string student;
    cout << "Enter student ID: ";
    cin >> student;
    items[index].borrower = student;
    int eventID = 0;
    addHistory(history, "Checkout", items[index].id, student, eventID);
    pushUndo(undo, eventID, index, student);
    cout << "Item borrowed successfully.\n";
}
void returnItem(Equipment items[], int index, WaitQueue queues[],
    UndoStack& undo, HistoryNode*& history)
{
    if (items[index].borrower == "")
    {
        cout << "Item is already available.\n";
        return;
    }
    string student;
    cout << "Enter student ID: ";
    cin >> student;
    if (student != items[index].borrower)
    {
        cout << "Wrong student ID.\n";
        return;
    }
    string oldBorrower = items[index].borrower;
    int eventID = 0;
    addHistory(history, "Return", items[index].id, oldBorrower, eventID);
    clearUndo(undo);
    if (!isQueueEmpty(queues[index]))
    {
        string nextStudent = dequeue(queues[index]);
        items[index].borrower = nextStudent;
        addHistory(history, "Handoff", items[index].id, nextStudent, eventID);
        cout << "Item returned by " << oldBorrower << ".\n";
        cout << "Item handed to next student: " << nextStudent << endl;
    }
    else
    {
        items[index].borrower = "";
        cout << "Item returned successfully. It is now available.\n";
    }
}
void joinQueue(Equipment items[], int index, WaitQueue queues[],
    UndoStack& undo)
{
    if (items[index].borrower == "")
    {
        cout << "Item is available. You can check it out.\n";
        return;
    }
    string student;
    cout << "Enter student ID: ";
    cin >> student;
    if (student == items[index].borrower)
    {
        cout << "You already have this item.\n";
        return;
    }
    if (isInQueue(queues[index], student))
    {
        cout << "This student is already in the waiting queue.\n";
        return;
    }
    if (enqueue(queues[index], student))
        clearUndo(undo);
}
void undoCheckout(Equipment items[], UndoStack& undo,
    HistoryNode*& history)
{
    UndoRecord record;
    if (!popUndo(undo, record))
    {
        cout << "Undo stack is empty.\n";
        return;
    }
    if (items[record.itemIndex].borrower != record.student)
    {
        cout << "This checkout can no longer be undone.\n";
        return;
    }
    items[record.itemIndex].borrower = "";
    deleteHistory(history, record.eventID);
    cout << "Checkout undone successfully.\n";
}
// Sorting and searching
void insertionSort(Equipment copy[])
{
    for (int i = 1; i < SIZE; i++)
    {
        Equipment key = copy[i];
        int j = i - 1;
        while (j >= 0 && copy[j].id > key.id)
        {
            copy[j + 1] = copy[j];
            j--;
        }
        copy[j + 1] = key;
    }
}
void showSortedCopy(Equipment items[])
{
    Equipment copy[SIZE];
    for (int i = 0; i < SIZE; i++)
        copy[i] = items[i];
    insertionSort(copy);
    cout << "\nCatalog sorted by ID (original order is unchanged):\n";
    display(copy);
}
void linearSearch(Equipment items[])
{
    int id;
    cout << "Enter equipment ID: ";
    cin >> id;
    int index = search(items, id);
    if (index == -1)
        cout << "Item not found.\n";
    else
        showItem(items, index);
}
// Campus map and BFS
int getLocationIndex(string location)
{
    for (int i = 0; i < LOCATIONS; i++)
    {
        if (locationNames[i] == location)
            return i;
    }
    return -1;
}
void showMap()
{
    cout << "\nCampus map links:\n";
    cout << "Gate - Library: 2 minutes\n";
    cout << "Gate - Lab: 4 minutes\n";
    cout << "Library - Help Desk: 3 minutes\n";
    cout << "Lab - Help Desk: 2 minutes\n";
}
void toggleHelpDeskLinks()
{
    int help = getLocationIndex("Help Desk");
    int lab = getLocationIndex("Lab");
    int library = getLocationIndex("Library");
    if (campusMap[help][lab] != 0 || campusMap[help][library] != 0)
    {
        campusMap[help][lab] = 0;
        campusMap[lab][help] = 0;
        campusMap[help][library] = 0;
        campusMap[library][help] = 0;
        cout << "Help Desk is now isolated.\n";
    }
    else
    {
        campusMap[help][lab] = 2;
        campusMap[lab][help] = 2;
        campusMap[help][library] = 3;
        campusMap[library][help] = 3;
        cout << "Help Desk links have been restored.\n";
    }
}
void findRoute(int start, int destination)
{
    if (start < 0 || destination < 0)
    {
        cout << "Invalid location.\n";
        return;
    }
    if (start == destination)
    {
        cout << "You are already at " << locationNames[start] << ".\n";
        return;
    }
    bool visited[LOCATIONS] = { false };
    int parent[LOCATIONS];
    for (int i = 0; i < LOCATIONS; i++)
        parent[i] = -1;
    int queue[LOCATIONS];
    int front = 0;
    int rear = 0;
    queue[rear++] = start;
    visited[start] = true;
    int order[LOCATIONS] = { 1, 2, 3, 0 };
    while (front < rear)
    {
        int current = queue[front++];
        for (int i = 0; i < LOCATIONS; i++)
        {
            int next = order[i];
            if (campusMap[current][next] != 0 && !visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                queue[rear++] = next;
            }
        }
    }
    if (!visited[destination])
    {
        cout << "No route is available to "
            << locationNames[destination] << ".\n";
        return;
    }
    int path[LOCATIONS];
    int count = 0;
    int current = destination;
    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }
    cout << "Fewest-link route: ";
    for (int i = count - 1; i >= 0; i--)
    {
        cout << locationNames[path[i]];
        if (i > 0)
            cout << " -> ";
    }
    cout << endl;
}
// Main
int main()
{
    Equipment items[SIZE] = {
        {105, "Projector", "Lab", ""},
        {101, "Calculator", "Library", ""},
        {108, "Charger", "Help Desk", ""},
        {103, "Adapter", "Lab", ""}
    };
    WaitQueue queues[SIZE];
    UndoStack undo;
    HistoryNode* history = NULL;
    int choice, id, index;
    do
    {
        cout << "\n========== CAMPUS EQUIPMENT DESK ==========\n";
        cout << "1. Display Equipment\n";
        cout << "2. Search Equipment\n";
        cout << "3. Checkout Equipment\n";
        cout << "4. Return Equipment\n";
        cout << "5. Join Waiting Queue\n";
        cout << "6. View Waiting Queue\n";
        cout << "7. Undo Last Direct Checkout\n";
        cout << "8. Display Activity History\n";
        cout << "9. Count History Records\n";
        cout << "10. Linear Search by ID\n";
        cout << "11. Display Sorted Catalog Copy\n";
        cout << "12. Find Route to an Item\n";
        cout << "13. Show Campus Map\n";
        cout << "14. Isolate / Restore Help Desk\n";
        cout << "15. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            display(items);
            break;
        case 2:
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
                showItem(items, index);
            else
                cout << "Item not found.\n";
            break;
        case 3:
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
                checkout(items, index, undo, history);
            else
                cout << "Item not found.\n";
            break;
        case 4:
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
                returnItem(items, index, queues, undo, history);
            else
                cout << "Item not found.\n";
            break;
        case 5:
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
                joinQueue(items, index, queues, undo);
            else
                cout << "Item not found.\n";
            break;
        case 6:
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
                displayQueue(queues[index]);
            else
                cout << "Item not found.\n";
            break;
        case 7:
            undoCheckout(items, undo, history);
            break;
        case 8:
            displayHistory(history);
            break;
        case 9:
            cout << "Total history records: "
                << countHistory(history) << endl;
            break;
        case 10:
            linearSearch(items);
            break;
        case 11:
            showSortedCopy(items);
            break;
        case 12:
        {
            cout << "Enter equipment ID: ";
            cin >> id;
            index = search(items, id);
            if (index != -1)
            {
                int start = getLocationIndex("Gate");
                int destination = getLocationIndex(items[index].location);
                findRoute(start, destination);
            }
            else
                cout << "Item not found.\n";
            break;
        }
        case 13:
            showMap();
            break;
        case 14:
            toggleHelpDeskLinks();
            break;
        case 15:
            cout << "Program ended.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 15);
    freeHistory(history);
    return 0;
}

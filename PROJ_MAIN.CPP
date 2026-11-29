// CS212 Project 45: IT Help Desk
#include <iostream>
#include <string>
using namespace std;

// ===== Shared types and function declarations =====

struct Ticket { int ticketID; std::string userName, description, category, status; int technicianID; };
struct Technician { int technicianID; std::string name, specialization; bool isAvailable; };
struct UpdateRecord { int ticketID; std::string action; };
struct StackNode { UpdateRecord data; StackNode* next; };
struct HistoryStack { StackNode* top; int count; };
struct QueueNode { int ticketID; QueueNode* next; };
struct TicketQueue { QueueNode* front; QueueNode* rear; int count; };
struct TechnicianNode { Technician data; TechnicianNode* next; };
struct TechnicianList { TechnicianNode* head; int count; };
struct BSTNode { Ticket data; BSTNode* left; BSTNode* right; };
struct TicketTree { BSTNode* root; int count; };
void pushHistory(HistoryStack&, const UpdateRecord&); // Adam
bool popHistory(HistoryStack&, UpdateRecord&); bool peekHistory(const HistoryStack&, UpdateRecord&);
bool isHistoryEmpty(const HistoryStack&); int historySize(const HistoryStack&);
void displayHistory(const HistoryStack&); void clearHistory(HistoryStack&);
void enqueueTicket(TicketQueue&, int); bool dequeueTicket(TicketQueue&, int&); // Mohannad
bool frontTicket(const TicketQueue&, int&); bool isQueueEmpty(const TicketQueue&);
int queueSize(const TicketQueue&); void displayQueue(const TicketQueue&); void clearQueue(TicketQueue&);
bool assignNextTicket(TicketQueue&, TicketTree&, TechnicianList&, HistoryStack&, int technicianID);
bool addTechnician(TechnicianList&, const Technician&); bool deleteTechnician(TechnicianList&, int); // Malak
Technician* searchTechnician(TechnicianList&, int); bool setTechnicianAvailability(TechnicianList&, int, bool);
int technicianCount(const TechnicianList&); void displayTechnicians(const TechnicianList&);
void clearTechnicians(TechnicianList&);
bool insertTicket(TicketTree&, const Ticket&); bool deleteTicket(TicketTree&, int); // Mariam
Ticket* searchTicket(TicketTree&, int); int ticketCount(const TicketTree&);
void displayTicket(const Ticket&); void displayTicketsInorder(const TicketTree&);
void displayTicketsPreorder(const TicketTree&); int copyTickets(const TicketTree&, Ticket[], int capacity);
void clearTickets(TicketTree&);
void bubbleSortTickets(Ticket[], int); void displayTicketsSortedByUser(const TicketTree&); // Yehia
bool createTicket(TicketTree&, TicketQueue&, HistoryStack&, const Ticket&); // Ali
bool editOpenTicket(TicketTree&, HistoryStack&, int, const std::string& userName,
                    const std::string& description, const std::string& category);
bool resolveTicket(TicketTree&, TechnicianList&, HistoryStack&, int);
bool deleteResolvedTicket(TicketTree&, HistoryStack&, int);

// ===== Ali: Main Menu & System Integration =====

static bool readNumber(const char* prompt, int low, int high, int& number);
static bool readText(const char* prompt, string& text);
static bool readTicketFields(Ticket& ticket);

static void showMenu() {
    cout << "\nIT Help Desk\n"
         << " 1. Create ticket\n 2. Search ticket\n 3. Edit open ticket\n"
         << " 4. Assign next ticket\n 5. Resolve ticket\n 6. Delete resolved ticket\n"
         << " 7. Display tickets in order\n 8. Display tickets in preorder\n"
         << " 9. Display waiting queue\n10. Add technician\n11. Search technician\n"
         << "12. Delete technician\n13. Display technicians\n14. Display history\n"
         << "15. Peek at latest history record\n16. Pop latest history record\n"
         << "17. Display tickets sorted by user\n18. Show counts\n 0. Exit\n";
}

int main() {
    TicketTree tickets = {};
    TicketQueue queue = {};
    TechnicianList technicians = {};
    HistoryStack history = {};
    const int maxID = 2147483647; // Largest int in Visual Studio.
    int nextTicketID = 1001;
    int nextTechnicianID = 1;

    while (cin) {
        showMenu();
        int choice;
        if (!readNumber("Choice: ", 0, 18, choice) || choice == 0)
            break;

        int id = 0;
        bool needsTicketID = choice == 2 || choice == 3 || choice == 5 || choice == 6;
        bool needsTechnicianID = choice == 4 || choice == 11 || choice == 12;
        if (needsTicketID && !readNumber("Ticket ID: ", 1, maxID, id))
            break;
        if (needsTechnicianID && !readNumber("Technician ID: ", 1, maxID, id))
            break;

        if (choice == 1) {
            Ticket ticket = {nextTicketID, "", "", "", "Open", -1};
            if (nextTicketID == 0)
                cout << "No ticket IDs are left.\n";
            else if (!readTicketFields(ticket))
                break;
            else if (createTicket(tickets, queue, history, ticket)) {
                cout << "Created ticket " << ticket.ticketID << ".\n";
                nextTicketID = nextTicketID == maxID ? 0 : nextTicketID + 1;
            } else
                cout << "Could not create ticket.\n";
        } else if (choice == 2) {
            const Ticket* ticket = searchTicket(tickets, id);
            if (ticket)
                displayTicket(*ticket);
            else
                cout << "Ticket not found.\n";
        } else if (choice == 3) {
            Ticket fields = {};
            if (!readTicketFields(fields))
                break;
            cout << (editOpenTicket(tickets, history, id, fields.userName, fields.description,
                                    fields.category)
                ? "Ticket edited.\n" : "Edit requires an existing open ticket.\n");
        } else if (choice == 4) {
            cout << (assignNextTicket(queue, tickets, technicians, history, id)
                ? "Next ticket assigned.\n"
                : "Assignment requires a waiting ticket and an available technician.\n");
        } else if (choice == 5) {
            cout << (resolveTicket(tickets, technicians, history, id)
                ? "Ticket resolved.\n"
                : "Resolution requires an in-progress ticket with a busy technician.\n");
        } else if (choice == 6) {
            cout << (deleteResolvedTicket(tickets, history, id)
                ? "Ticket deleted.\n" : "Deletion requires a resolved ticket.\n");
        } else if (choice == 7) {
            displayTicketsInorder(tickets);
        } else if (choice == 8) {
            displayTicketsPreorder(tickets);
        } else if (choice == 9) {
            displayQueue(queue);
        } else if (choice == 10) {
            Technician technician = {nextTechnicianID, "", "", true};
            if (nextTechnicianID == 0)
                cout << "No technician IDs are left.\n";
            else if (!readText("Technician name: ", technician.name)
                || !readText("Specialization: ", technician.specialization))
                break;
            else if (addTechnician(technicians, technician)) {
                cout << "Added technician " << technician.technicianID << ".\n";
                nextTechnicianID = nextTechnicianID == maxID ? 0 : nextTechnicianID + 1;
            } else
                cout << "Could not add technician.\n";
        } else if (choice == 11) {
            const Technician* technician = searchTechnician(technicians, id);
            if (technician)
                cout << "Technician ID: " << technician->technicianID << '\n'
                     << "Name: " << technician->name << '\n'
                     << "Specialization: " << technician->specialization << '\n'
                     << "Availability: " << (technician->isAvailable ? "Available" : "Busy") << '\n';
            else
                cout << "Technician not found.\n";
        } else if (choice == 12) {
            cout << (deleteTechnician(technicians, id)
                ? "Technician deleted.\n" : "Deletion requires an available technician.\n");
        } else if (choice == 13) {
            displayTechnicians(technicians);
        } else if (choice == 14) {
            displayHistory(history);
        } else if (choice == 15 || choice == 16) {
            UpdateRecord record = {};
            bool found = choice == 15 ? peekHistory(history, record) : popHistory(history, record);
            if (found)
                cout << (choice == 15 ? "Latest record: " : "Removed record: ")
                     << "Ticket " << record.ticketID << " - " << record.action << '\n';
            else
                cout << "History is empty.\n";
        } else if (choice == 17) {
            displayTicketsSortedByUser(tickets);
        } else if (choice == 18) {
            cout << "Tickets: " << ticketCount(tickets) << '\n'
                 << "Waiting tickets: " << queueSize(queue) << '\n'
                 << "Technicians: " << technicianCount(technicians) << '\n'
                 << "History records: " << historySize(history) << '\n';
        }
    }

    clearHistory(history);
    clearQueue(queue);
    clearTechnicians(technicians);
    clearTickets(tickets);
    cout << "Goodbye.\n";
    return 0;
}

// Ali's input helpers and ticket operations.

static bool hasText(const string& text) {
    for (size_t i = 0; i < text.length(); i++) {
        char ch = text[i];
        if (ch != ' ' && ch != '\t' && ch != '\n'
            && ch != '\r' && ch != '\f' && ch != '\v')
            return true;
    }
    return false;
}

static Ticket* findTicketWithStatus(TicketTree& tree, int id, const char* status) {
    if (id <= 0)
        return nullptr;
    Ticket* ticket = searchTicket(tree, id);
    if (ticket && ticket->status == status)
        return ticket;
    return nullptr;
}

bool createTicket(TicketTree& tree, TicketQueue& queue, HistoryStack& history,
                  const Ticket& ticket) {
    if (ticket.ticketID <= 0 || ticket.status != "Open" || ticket.technicianID != -1
        || !hasText(ticket.userName) || !hasText(ticket.description) || !hasText(ticket.category))
        return false;
    if (!insertTicket(tree, ticket))
        return false;
    enqueueTicket(queue, ticket.ticketID);
    pushHistory(history, {ticket.ticketID, "Created"});
    return true;
}

bool editOpenTicket(TicketTree& tree, HistoryStack& history, int ticketID,
                    const string& userName, const string& description, const string& category) {
    if (!hasText(userName) || !hasText(description) || !hasText(category))
        return false;
    Ticket* ticket = findTicketWithStatus(tree, ticketID, "Open");
    if (!ticket)
        return false;
    // Save the inputs before changing any field.
    string newName = userName;
    string newDescription = description;
    string newCategory = category;
    ticket->userName = newName;
    ticket->description = newDescription;
    ticket->category = newCategory;
    pushHistory(history, {ticketID, "Edited"});
    return true;
}

bool resolveTicket(TicketTree& tree, TechnicianList& technicians, HistoryStack& history,
                   int ticketID) {
    Ticket* ticket = findTicketWithStatus(tree, ticketID, "In Progress");
    if (!ticket || ticket->technicianID <= 0)
        return false;
    int technicianID = ticket->technicianID;
    const Technician* technician = searchTechnician(technicians, technicianID);
    if (!technician || technician->isAvailable)
        return false;
    if (!setTechnicianAvailability(technicians, technicianID, true))
        return false;
    ticket->status = "Resolved";
    pushHistory(history, {ticketID, "Resolved"});
    return true;
}

bool deleteResolvedTicket(TicketTree& tree, HistoryStack& history, int ticketID) {
    if (!findTicketWithStatus(tree, ticketID, "Resolved"))
        return false;
    if (!deleteTicket(tree, ticketID))
        return false;
    pushHistory(history, {ticketID, "Deleted"});
    return true;
}

static bool readNumber(const char* prompt, int low, int high, int& number) {
    while (cin) {
        cout << prompt;
        cin >> number;
        bool valid = !cin.fail();
        if (!valid) {
            if (cin.eof() || cin.bad())
                return false;
            cin.clear();
        }
        string rest;
        getline(cin, rest);
        if (valid && number >= low && number <= high && !hasText(rest))
            return true;
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
    return false;
}

static bool readText(const char* prompt, string& text) {
    while (cin) {
        cout << prompt;
        if (!getline(cin, text))
            return false;
        if (hasText(text))
            return true;
        cout << "Enter a non-blank value.\n";
    }
    return false;
}

static bool readTicketFields(Ticket& ticket) {
    return readText("User name: ", ticket.userName)
        && readText("Description: ", ticket.description)
        && readText("Category: ", ticket.category);
}

// ===== Mariam: BST & Ticket Records =====

// ===== START: Mariam - TicketBST =====.

static BSTNode* createBSTNode(const Ticket& ticket) {
    BSTNode* newNode = new BSTNode;
    newNode->data = ticket;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

static BSTNode* insertRec(BSTNode* node, const Ticket& ticket, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return createBSTNode(ticket);
    }
    if (ticket.ticketID < node->data.ticketID) {
        node->left = insertRec(node->left, ticket, inserted);
    } else if (ticket.ticketID > node->data.ticketID) {
        node->right = insertRec(node->right, ticket, inserted);
    }
    return node;
}

static BSTNode* searchRec(BSTNode* node, int ticketID) {
    if (node == nullptr) {
        return nullptr;
    }
    if (ticketID == node->data.ticketID) {
        return node;
    }
    if (ticketID < node->data.ticketID) {
        return searchRec(node->left, ticketID);
    }
    return searchRec(node->right, ticketID);
}

static BSTNode* findMinRec(BSTNode* node) {
    if (node->left == nullptr) {
        return node;
    }
    return findMinRec(node->left);
}

static BSTNode* deleteRec(BSTNode* node, int ticketID, bool& deleted) {
    if (node == nullptr) {
        return nullptr;
    }

    if (ticketID < node->data.ticketID) {
        node->left = deleteRec(node->left, ticketID, deleted);
        return node;
    }
    if (ticketID > node->data.ticketID) {
        node->right = deleteRec(node->right, ticketID, deleted);
        return node;
    }

    deleted = true;

    if (node->left == nullptr) {
        BSTNode* rightChild = node->right;
        delete node;
        return rightChild;
    }
    if (node->right == nullptr) {
        BSTNode* leftChild = node->left;
        delete node;
        return leftChild;
    }

    BSTNode* successor = findMinRec(node->right);
    int successorID = successor->data.ticketID;

    node->data = successor->data;

    bool ignored = false;
    node->right = deleteRec(node->right, successorID, ignored);
    return node;
}

static void inorderRec(const BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    inorderRec(node->left);
    displayTicket(node->data);
    inorderRec(node->right);
}

static void preorderRec(const BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    displayTicket(node->data);
    preorderRec(node->left);
    preorderRec(node->right);
}

static void copyRec(const BSTNode* node, Ticket arr[], int capacity, int& index) {
    if (node == nullptr || index >= capacity) {
        return;
    }
    copyRec(node->left, arr, capacity, index);
    if (index < capacity) {
        arr[index] = node->data;
        index++;
    }
    copyRec(node->right, arr, capacity, index);
}

static void clearRec(BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

bool insertTicket(TicketTree& tree, const Ticket& ticket) {
    if (ticket.ticketID <= 0) {
        return false;
    }
    if (searchRec(tree.root, ticket.ticketID) != nullptr) {
        return false;
    }

    bool inserted = false;
    tree.root = insertRec(tree.root, ticket, inserted);
    if (inserted) {
        tree.count++;
    }
    return inserted;
}

bool deleteTicket(TicketTree& tree, int ticketID) {
    if (ticketID <= 0) {
        return false;
    }

    bool deleted = false;
    tree.root = deleteRec(tree.root, ticketID, deleted);
    if (deleted) {
        tree.count--;
    }
    return deleted;
}

Ticket* searchTicket(TicketTree& tree, int ticketID) {
    BSTNode* node = searchRec(tree.root, ticketID);
    if (node == nullptr) {
        return nullptr;
    }
    return &node->data;
}

int ticketCount(const TicketTree& tree) {
    return tree.count;
}

void displayTicket(const Ticket& ticket) {
    std::cout << "Ticket ID   : " << ticket.ticketID << "\n"
              << "User Name   : " << ticket.userName << "\n"
              << "Description : " << ticket.description << "\n"
              << "Category    : " << ticket.category << "\n"
              << "Status      : " << ticket.status << "\n"
              << "Technician  : " << ticket.technicianID << "\n"
              << "----------------------------------------\n";
}

void displayTicketsInorder(const TicketTree& tree) {
    if (tree.root == nullptr) {
        std::cout << "No tickets to display.\n";
        return;
    }
    inorderRec(tree.root);
}

void displayTicketsPreorder(const TicketTree& tree) {
    if (tree.root == nullptr) {
        std::cout << "No tickets to display.\n";
        return;
    }
    preorderRec(tree.root);
}

int copyTickets(const TicketTree& tree, Ticket arr[], int capacity) {
    if (arr == nullptr || capacity <= 0) {
        return 0;
    }
    int index = 0;
    copyRec(tree.root, arr, capacity, index);
    return index;
}

void clearTickets(TicketTree& tree) {
    clearRec(tree.root);
    tree.root = nullptr;
    tree.count = 0;
}

// ===== END: Mariam - TicketBST =====

// ===== Mohannad: Queue & Ticket Assignment =====

//  Member 2 (Mohannad)

// ===================== Part 1: TicketQueue =====================

// Add a waiting ticket ID at the rear. Invalid or duplicate IDs are ignored.
void enqueueTicket(TicketQueue& queue, int ticketID) {
    if (ticketID <= 0) {
        return;
    }
    for (const QueueNode* cur = queue.front; cur != nullptr; cur = cur->next) {
        if (cur->ticketID == ticketID) {
            return;
        }
    }
    QueueNode* node = new QueueNode;
    node->ticketID = ticketID;
    node->next = nullptr;
    if (queue.rear == nullptr) {
        queue.front = node;
    } else {
        queue.rear->next = node;
    }
    queue.rear = node;
    queue.count++;
}

// Remove the front ID and return it through outID. Returns false if the queue is empty.
bool dequeueTicket(TicketQueue& queue, int& outID) {
    if (queue.front == nullptr) {
        return false;
    }
    QueueNode* temp = queue.front;
    outID = temp->ticketID;
    queue.front = temp->next;
    delete temp;
    queue.count--;
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }
    return true;
}

// Peek at the front ID without removing it.
bool frontTicket(const TicketQueue& queue, int& outID) {
    if (queue.front == nullptr) {
        return false;
    }
    outID = queue.front->ticketID;
    return true;
}

bool isQueueEmpty(const TicketQueue& queue) {
    return queue.front == nullptr;
}

int queueSize(const TicketQueue& queue) {
    return queue.count;
}

// Read-only display of the waiting IDs from front to rear.
void displayQueue(const TicketQueue& queue) {
    if (queue.front == nullptr) {
        std::cout << "Waiting queue is empty.\n";
        return;
    }
    std::cout << "Waiting queue (" << queue.count << "): ";
    for (const QueueNode* cur = queue.front; cur != nullptr; cur = cur->next) {
        std::cout << cur->ticketID;
        if (cur->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
}

// Release every node and reset the queue to its empty state.
void clearQueue(TicketQueue& queue) {
    while (queue.front != nullptr) {
        QueueNode* temp = queue.front;
        queue.front = temp->next;
        delete temp;
    }
    queue.rear = nullptr;
    queue.count = 0;
}

// ===================== Part 2: Assignment =====================

// Validates everything first, then mutates. On any failure nothing is changed.
bool assignNextTicket(TicketQueue& queue, TicketTree& tree, TechnicianList& technicians,
                      HistoryStack& history, int technicianID) {
    int ticketID = 0;
    if (!frontTicket(queue, ticketID)) {
        return false;
    }

    Ticket* ticket = searchTicket(tree, ticketID);
    if (ticket == nullptr || ticket->status != "Open") {
        return false;
    }

    Technician* tech = searchTechnician(technicians, technicianID);
    if (tech == nullptr || !tech->isAvailable) {
        return false;
    }

    // All checks passed: start mutating.
    if (!setTechnicianAvailability(technicians, technicianID, false)) {
        return false;
    }
    int removedID = 0;
    if (!dequeueTicket(queue, removedID)) {
        setTechnicianAvailability(technicians, technicianID, true); // rollback
        return false;
    }
    ticket->status = "In Progress";
    ticket->technicianID = technicianID;

    UpdateRecord record;
    record.ticketID = ticketID;
    record.action = "Assigned to technician " + std::to_string(technicianID);
    pushHistory(history, record);
    return true;
}

// ===== Adam: Stack & Ticket History =====

// Push a new update into the Stack "ADAM".
void pushHistory(HistoryStack& history, const UpdateRecord& record)
{
    StackNode* newNode = new StackNode;

    newNode->data = record;
    newNode->next = history.top;

    history.top = newNode;
    history.count++;
}

// Remove and return the top update
bool popHistory(HistoryStack& history, UpdateRecord& record)
{
    if (history.top == nullptr)
    {
        return false;
    }

    StackNode* temp = history.top;

    record = temp->data;
    history.top = history.top->next;

    delete temp;
    history.count--;

    return true;
}

// Read the top update without removing it
bool peekHistory(const HistoryStack& history, UpdateRecord& record)
{
    if (history.top == nullptr)
    {
        return false;
    }

    record = history.top->data;

    return true;
}

// Check if the Stack is empty
bool isHistoryEmpty(const HistoryStack& history)
{
    return history.top == nullptr;
}

// Return the number of updates
int historySize(const HistoryStack& history)
{
    return history.count;
}

// Display all updates from newest to oldest
void displayHistory(const HistoryStack& history)
{
    if (history.top == nullptr)
    {
        cout << "History is empty." << endl;
        return;
    }

    StackNode* current = history.top;

    cout << "\n===== Ticket History =====\n";

    while (current != nullptr)
    {
        cout << "Ticket ID: " << current->data.ticketID << endl;
        cout << "Action: " << current->data.action << endl;
        cout << "--------------------------\n";

        current = current->next;
    }
}

// Delete all Stack nodes and release memory
void clearHistory(HistoryStack& history)
{
    StackNode* current = history.top;

    while (current != nullptr)
    {
        StackNode* temp = current;
        current = current->next;

        delete temp;
    }

    history.top = nullptr;
    history.count = 0;
}

// ===== Malak: Linked List & Technician Management =====

// "Linkedlist" MALAK
static bool containsNonWhitespace(const string& text) {
    for (string::size_type index = 0; index < text.size(); ++index) {
        if (text[index] != ' ' && text[index] != '\t' && text[index] != '\n' &&
            text[index] != '\r' && text[index] != '\f' && text[index] != '\v') {
            return true;
        }
    }
    return false;
}

bool addTechnician(TechnicianList& list, const Technician& technician) {
    if (technician.technicianID <= 0 ||
        !containsNonWhitespace(technician.name) ||
        !containsNonWhitespace(technician.specialization) ||
        !technician.isAvailable) {
        return false;
    }

    if (searchTechnician(list, technician.technicianID) != nullptr) {
        return false;
    }

    TechnicianNode* newNode = new TechnicianNode{ technician, nullptr };

    if (list.head == nullptr) {
        list.head = newNode;
    }
    else {
        TechnicianNode* current = list.head;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newNode;
    }

    ++list.count;
    return true;
}

Technician* searchTechnician(TechnicianList& list, int technicianID) {
    TechnicianNode* current = list.head;

    while (current != nullptr) {
        if (current->data.technicianID == technicianID) {
            return &current->data;
        }

        current = current->next;
    }

    return nullptr;
}

bool deleteTechnician(TechnicianList& list, int technicianID) {
    if (technicianID <= 0) {
        return false;
    }

    TechnicianNode* current = list.head;
    TechnicianNode* previous = nullptr;

    while (current != nullptr && current->data.technicianID != technicianID) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr || !current->data.isAvailable) {
        return false;
    }

    if (previous == nullptr) {
        list.head = current->next;
    }
    else {
        previous->next = current->next;
    }

    delete current;
    --list.count;
    return true;
}

bool setTechnicianAvailability(TechnicianList& list, int technicianID, bool available) {
    Technician* technician = searchTechnician(list, technicianID);

    if (technician == nullptr) {
        return false;
    }

    technician->isAvailable = available;
    return true;
}

int technicianCount(const TechnicianList& list) {
    return list.count;
}

void displayTechnicians(const TechnicianList& list) {
    if (list.head == nullptr) {
        cout << "No technicians found.\n";
        return;
    }

    cout << "Technicians:\n";

    const TechnicianNode* current = list.head;

    while (current != nullptr) {
        cout << "ID: " << current->data.technicianID << '\n';
        cout << "Name: " << current->data.name << '\n';
        cout << "Specialization: " << current->data.specialization << '\n';
        cout << "Status: "
            << (current->data.isAvailable ? "Available" : "Busy") << '\n';
        cout << "--------------------\n";

        current = current->next;
    }
}

void clearTechnicians(TechnicianList& list) {
    TechnicianNode* current = list.head;

    while (current != nullptr) {
        TechnicianNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    list.head = nullptr;
    list.count = 0;
}

// ===== Yehia: Bubble Sort, Testing & Documentation =====

// Sort tickets by user name, then by ticket ID when names match YAHIA 

void bubbleSortTickets(Ticket tickets[], int count)
{
    if (tickets == nullptr || count < 2)
    {
        return;
    }

    for (int end = count - 1; end > 0; --end)
    {
        bool swapped = false;

        for (int index = 0; index < end; ++index)
        {
            bool namesOutOfOrder =
                tickets[index].userName > tickets[index + 1].userName;
            bool sameNameWrongID =
                tickets[index].userName == tickets[index + 1].userName &&
                tickets[index].ticketID > tickets[index + 1].ticketID;

            if (namesOutOfOrder || sameNameWrongID)
            {
                Ticket temporary = tickets[index];
                tickets[index] = tickets[index + 1];
                tickets[index + 1] = temporary;
                swapped = true;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

// Copy the tree's tickets, sort the copy, display it, and release the array.
void displayTicketsSortedByUser(const TicketTree& tree)
{
    int capacity = ticketCount(tree);

    if (capacity <= 0)
    {
        return;
    }

    Ticket* sortedTickets = new Ticket[capacity];
    int copiedCount = copyTickets(tree, sortedTickets, capacity);

    if (copiedCount < 0)
    {
        copiedCount = 0;
    }
    else if (copiedCount > capacity)
    {
        copiedCount = capacity;
    }

    bubbleSortTickets(sortedTickets, copiedCount);

    for (int index = 0; index < copiedCount; ++index)
    {
        displayTicket(sortedTickets[index]);
    }

    delete[] sortedTickets;
}

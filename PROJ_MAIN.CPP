#include "HelpDesk.h"
#include <iostream>
using namespace std;

//add your name here after adding your code: Ali ,
//
//

static bool hasText(const string& text) {
    for (size_t i = 0; i < text.length(); i++) {
        char ch = text[i];
        if (ch != ' ' && ch != '\t' && ch != '\n'
            && ch != '\r' && ch != '\f' && ch != '\v') {
            return true;
        }
    }
    return false;
}

bool createTicket(TicketTree& tree, TicketQueue& queue, HistoryStack& history,
                  const Ticket& ticket) {
    if (ticket.ticketID <= 0 || ticket.status != "Open" || ticket.technicianID != -1)
        return false;
    if (!hasText(ticket.userName) || !hasText(ticket.description) || !hasText(ticket.category))
        return false;
    if (!insertTicket(tree, ticket))
        return false;

    enqueueTicket(queue, ticket.ticketID);
    pushHistory(history, {ticket.ticketID, "Created"});
    return true;
}

bool editOpenTicket(TicketTree& tree, HistoryStack& history, int ticketID,
                    const string& userName, const string& description, const string& category) {
    if (ticketID <= 0 || !hasText(userName) || !hasText(description) || !hasText(category))
        return false;

    Ticket* ticket = searchTicket(tree, ticketID);
    if (ticket == nullptr || ticket->status != "Open")
        return false;

    // Copy the inputs first in case they refer to this ticket's fields.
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
    if (ticketID <= 0)
        return false;
    Ticket* ticket = searchTicket(tree, ticketID);
    if (ticket == nullptr || ticket->status != "In Progress" || ticket->technicianID <= 0)
        return false;

    int technicianID = ticket->technicianID;
    const Technician* technician = searchTechnician(technicians, technicianID);
    if (technician == nullptr || technician->isAvailable)
        return false;
    if (!setTechnicianAvailability(technicians, technicianID, true))
        return false;

    ticket->status = "Resolved";
    pushHistory(history, {ticketID, "Resolved"});
    return true;
}

bool deleteResolvedTicket(TicketTree& tree, HistoryStack& history, int ticketID) {
    if (ticketID <= 0)
        return false;
    {
        const Ticket* ticket = searchTicket(tree, ticketID);
        if (ticket == nullptr || ticket->status != "Resolved")
            return false;
    }
    if (!deleteTicket(tree, ticketID))
        return false;

    pushHistory(history, {ticketID, "Deleted"});
    return true;
}

static bool readNumber(const char* prompt, int low, int high, int& number) {
    while (cin) {
        cout << prompt;
        int value;
        string rest;
        if (cin >> value) {
            // Check the rest of the line for input like 2.5 or 3abc.
            getline(cin, rest);
            if (value >= low && value <= high && !hasText(rest)) {
                number = value;
                return true;
            }
        } else {
            if (cin.eof() || cin.bad())
                return false;
            cin.clear();
            getline(cin, rest);
        }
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
    // A zero counter means that all positive IDs are used up.
    int nextTicketID = 1001;
    int nextTechnicianID = 1;
    int choice = 0;

    do {
        showMenu();
        if (!readNumber("Choice: ", 0, 18, choice))
            break;

        int id;
        switch (choice) {
        case 1: {
            if (nextTicketID == 0) {
                cout << "No ticket IDs are left.\n";
                break;
            }
            Ticket ticket = {};
            if (!readTicketFields(ticket))
                break;
            ticket.ticketID = nextTicketID;
            ticket.status = "Open";
            ticket.technicianID = -1;
            if (createTicket(tickets, queue, history, ticket)) {
                cout << "Created ticket " << ticket.ticketID << ".\n";
                nextTicketID = nextTicketID == maxID ? 0 : nextTicketID + 1;
            } else {
                cout << "Could not create ticket.\n";
            }
            break;
        }
        case 2: {
            if (!readNumber("Ticket ID: ", 1, maxID, id))
                break;
            const Ticket* ticket = searchTicket(tickets, id);
            if (ticket)
                displayTicket(*ticket);
            else
                cout << "Ticket not found.\n";
            break;
        }
        case 3: {
            Ticket fields = {};
            if (!readNumber("Ticket ID: ", 1, maxID, id) || !readTicketFields(fields))
                break;
            bool edited = editOpenTicket(tickets, history, id, fields.userName,
                                         fields.description, fields.category);
            cout << (edited ? "Ticket edited.\n" : "Edit requires an existing open ticket.\n");
            break;
        }
        case 4: {
            if (!readNumber("Technician ID: ", 1, maxID, id))
                break;
            bool assigned = assignNextTicket(queue, tickets, technicians, history, id);
            cout << (assigned ? "Next ticket assigned.\n"
                              : "Assignment requires a waiting ticket and an available technician.\n");
            break;
        }
        case 5: {
            if (!readNumber("Ticket ID: ", 1, maxID, id))
                break;
            bool resolved = resolveTicket(tickets, technicians, history, id);
            cout << (resolved ? "Ticket resolved.\n"
                              : "Resolution requires an in-progress ticket with a busy technician.\n");
            break;
        }
        case 6: {
            if (!readNumber("Ticket ID: ", 1, maxID, id))
                break;
            bool deleted = deleteResolvedTicket(tickets, history, id);
            cout << (deleted ? "Ticket deleted.\n" : "Deletion requires a resolved ticket.\n");
            break;
        }
        case 7:
            displayTicketsInorder(tickets);
            break;
        case 8:
            displayTicketsPreorder(tickets);
            break;
        case 9:
            displayQueue(queue);
            break;
        case 10: {
            if (nextTechnicianID == 0) {
                cout << "No technician IDs are left.\n";
                break;
            }
            Technician technician = {};
            if (!readText("Technician name: ", technician.name)
                || !readText("Specialization: ", technician.specialization))
                break;
            technician.technicianID = nextTechnicianID;
            technician.isAvailable = true;
            if (addTechnician(technicians, technician)) {
                cout << "Added technician " << technician.technicianID << ".\n";
                nextTechnicianID = nextTechnicianID == maxID ? 0 : nextTechnicianID + 1;
            } else {
                cout << "Could not add technician.\n";
            }
            break;
        }
        case 11: {
            if (!readNumber("Technician ID: ", 1, maxID, id))
                break;
            const Technician* technician = searchTechnician(technicians, id);
            if (technician) {
                cout << "Technician ID: " << technician->technicianID << '\n'
                     << "Name: " << technician->name << '\n'
                     << "Specialization: " << technician->specialization << '\n'
                     << "Availability: " << (technician->isAvailable ? "Available" : "Busy") << '\n';
            } else {
                cout << "Technician not found.\n";
            }
            break;
        }
        case 12: {
            if (!readNumber("Technician ID: ", 1, maxID, id))
                break;
            bool deleted = deleteTechnician(technicians, id);
            cout << (deleted ? "Technician deleted.\n" : "Deletion requires an available technician.\n");
            break;
        }
        case 13:
            displayTechnicians(technicians);
            break;
        case 14:
            displayHistory(history);
            break;
        case 15:
        case 16: {
            UpdateRecord record = {};
            bool found = choice == 15 ? peekHistory(history, record) : popHistory(history, record);
            if (found) {
                cout << (choice == 15 ? "Latest record: " : "Removed record: ")
                     << "Ticket " << record.ticketID << " - " << record.action << '\n';
            } else {
                cout << "History is empty.\n";
            }
            break;
        }
        case 17:
            displayTicketsSortedByUser(tickets);
            break;
        case 18:
            cout << "Tickets: " << ticketCount(tickets) << '\n'
                 << "Waiting tickets: " << queueSize(queue) << '\n'
                 << "Technicians: " << technicianCount(technicians) << '\n'
                 << "History records: " << historySize(history) << '\n';
            break;
        }
    } while (choice != 0 && cin);

    clearHistory(history);
    clearQueue(queue);
    clearTechnicians(technicians);
    clearTickets(tickets);
    cout << "Goodbye.\n";
    return 0;
}
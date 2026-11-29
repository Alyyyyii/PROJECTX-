#include "HelpDesk.h"
#include <iostream>
using namespace std;
//ALI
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

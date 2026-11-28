//  Member 2 (Mohannad)
#include "HelpDesk.h"
#include <iostream>
#include <string>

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


#include "HelpDesk.h"
#include <iostream>

using namespace std;

// Push a new update into the Stack "MALAK"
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

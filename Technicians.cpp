#include "HelpDesk.h"
#include <iostream>
#include <string>
using namespace std;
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

#include "HelpDesk.h"
#include <iostream>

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
#ifndef HELPDESK_H
#define HELPDESK_H
#include <string>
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
#endif

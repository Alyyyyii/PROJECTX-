#include "HelpDesk.h"

// Sort tickets by user name, then by ticket ID when names match YAHIA 
.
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

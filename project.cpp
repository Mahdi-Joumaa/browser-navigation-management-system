#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
#include <ctime>

using namespace std;

// structs
struct related_Pages
{
    int R_ID;
    string URL;
    string title;
    related_Pages *next;
};

struct Page
{
    int P_ID;
    string URL;
    string title;
    time_t visitedAt;
    Page *prev, *next;
    related_Pages *rP_head;
};

struct pages_History
{
    Page *head, *tail;
};

struct bookMarkNode
{
    Page *page;
    bool favorite;
    int visitCount;
    time_t lastVisited;
    bookMarkNode *prev, *next;
};

struct bookMarkList
{
    bookMarkNode *head, *tail;
};

// conversions
time_t stringToTime(const string &dateStr)
{

    tm t = {};

    sscanf(dateStr.c_str(), "%d/%d/%d %d:%d",
           &t.tm_mday, &t.tm_mon, &t.tm_year, &t.tm_hour, &t.tm_min);

    t.tm_mon -= 1;

    t.tm_year -= 1900;

    t.tm_sec = 0;

    return mktime(&t);
}

string timeToString(time_t timeValue)
{
    tm *t = localtime(&timeValue);

    char buffer[20];

    sprintf(buffer, "%02d/%02d/%04d %02d:%02d",

            t->tm_mday,

            t->tm_mon + 1,

            t->tm_year + 1900,

            t->tm_hour,

            t->tm_min);

    return string(buffer);
}

bool stringtobool(string fav)
{
    return fav == "yes";
}

// user input
string inputDateTime()
{
    string date;
    int day, month, year;
    bool leap = false;
    int hours, mins;
    do
    {
        cout << "Enter the year (minimum 1971, maximum 9999): ";
        cin >> year;
    } while (year < 1971 || year > 9999);
    leap = (year % 4 == 0);

    do
    {
        cout << "Enter the month: ";
        cin >> month;
    } while (month < 1 || month > 12);

    do
    {
        cout << "Enter the day: ";
        cin >> day;
    } while (day < 1 || (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) && day > 31 || (month == 4 || month == 6 || month == 9 || month == 11) && day > 30 || (month == 2 && ((leap && day > 29) || (!leap && day > 28))));

    date = (day < 10 ? "0" : "") + to_string(day) + '/';
    date += (month < 10 ? "0" : "") + to_string(month) + '/';
    date += (year < 10 ? "000" : year < 100 ? "00"
                             : year < 1000  ? "0"
                                            : "") +
            to_string(year);

    do
    {
        cout << "Enter the hour: ";
        cin >> hours;
    } while (hours < 0 || hours > 23);

    do
    {
        cout << "Enter the minutes: ";
        cin >> mins;
    } while (mins < 0 || mins > 59);

    return date + " " + (hours < 10 ? "0" + to_string(hours) : to_string(hours)) + ":" + (mins < 10 ? "0" + to_string(mins) : to_string(mins));
}

// user output

void displayP(Page *P)
{
    cout << P->P_ID << " " << P->title << " " << P->URL << " " << timeToString(P->visitedAt) << " " << endl;
    related_Pages *curr = P->rP_head;
    while (curr != NULL)
    {
        cout << "\t" << curr->R_ID << " " << curr->title << " " << curr->URL << " " << endl;
        curr = curr->next;
    }
    cout << endl;
}

void displayPL(pages_History *PL)
{

    Page *test = PL->head;

    while (test != NULL)
    {
        displayP(test);
        test = test->next;
    }
}

void displayBML(bookMarkList *BML)
{
    bookMarkNode *test1 = BML->head;
    while (test1 != NULL)
    {
        cout << test1->favorite << " " << test1->visitCount << " " << timeToString(test1->lastVisited) << " " << test1->page->P_ID << endl;
        test1 = test1->next;
    }
}

// page list
bool isEmptyP(pages_History *PL)
{
    return PL->head == NULL && PL->tail == NULL;
}

Page *pageExists(pages_History *PL, string id)
{
    Page *curr = PL->head;

    while (curr != NULL)
    {
        if (curr->P_ID == stoi(id))
            return curr;
        curr = curr->next;
    }
    return NULL;
}

void insertAtTailPage(pages_History *PL, Page *P)
{
    if (isEmptyP(PL))
    {
        PL->head = P;
        PL->tail = P;
        P->next = NULL;
        P->prev = NULL;
    }
    else
    {
        PL->tail->next = P;
        P->prev = PL->tail;
        PL->tail = P;
        P->next = NULL;
    }
}

// pages
Page *createPage(string id, string url, string title, string date)
{
    Page *newP = new Page;

    newP->P_ID = stoi(id);
    newP->URL = url;
    newP->title = title;
    newP->visitedAt = stringToTime(date);
    newP->rP_head = NULL;

    return newP;
}

void parsePage(pages_History *PL, string line)
{
    string id;
    int posid = line.find(',');
    id = line.substr(1, posid - 1);

    string url;
    int posurl = line.find(',', posid + 2);
    url = line.substr(posid + 2, posurl - posid - 2);

    string title;
    int postitle = line.find(',', posurl + 2);
    title = line.substr(posurl + 2, postitle - posurl - 2);

    string date;
    date = line.substr(postitle + 2);

    insertAtTailPage(PL, createPage(id, url, title, date));
}

void deletePage(pages_History *PL, Page *curr)
{
    if (curr->prev != NULL)
        curr->prev->next = curr->next;
    else
        PL->head = curr->next;
    if (curr->next != NULL)
        curr->next->prev = curr->prev;
    else
        PL->tail = curr->prev;
    delete curr;
}

// related page

related_Pages *rpExists(pages_History *PL, string id)
{
    Page *current = PL->head;
    while (current != NULL)
    {
        related_Pages *rp = current->rP_head;
        while (rp != NULL)
        {
            if (rp->R_ID == stoi(id))
            {
                return rp;
            }
            rp = rp->next;
        }
        current = current->next;
    }
    return NULL;
}
related_Pages *createRPage(string id, string url, string title)
{
    related_Pages *newRP = new related_Pages;

    newRP->R_ID = stoi(id);
    newRP->URL = url;
    newRP->title = title;
    newRP->next = NULL;
    return newRP;
}

void parseRPage(pages_History *PL, string line)
{
    string id;
    int posid = line.find(',');
    id = line.substr(1, posid - 1);

    string url;
    int posurl = line.find(',', posid + 2);
    url = line.substr(posid + 2, posurl - posid - 2);

    string title;
    title = line.substr(posurl + 2);

    if (PL->tail->rP_head == NULL)
    {
        PL->tail->rP_head = createRPage(id, url, title);
    }

    else
    {
        related_Pages *curr = PL->tail->rP_head;
        while (curr->next != NULL)
        {
            curr = curr->next;
        }
        curr->next = createRPage(id, url, title);
    }
}

// bookmarks
bool isEmptyB(bookMarkList *BML)
{
    return BML->head == NULL && BML->tail == NULL;
}

bookMarkNode *createBMN(string fav, string num, string date)
{

    bookMarkNode *newBMN = new bookMarkNode;

    newBMN->next = NULL;
    newBMN->prev = NULL;

    newBMN->favorite = stringtobool(fav);
    newBMN->lastVisited = stringToTime(date);
    newBMN->visitCount = stoi(num);
    newBMN->page = NULL;

    return newBMN;
}

void insertAtTailBookmark(bookMarkList *BML, bookMarkNode *BMN)
{
    if (isEmptyB(BML))
    {
        BML->head = BMN;
        BML->tail = BMN;
        BMN->next = NULL;
        BMN->prev = NULL;
    }
    else
    {
        BML->tail->next = BMN;
        BMN->prev = BML->tail;
        BML->tail = BMN;
    }
}

void parseBookmark(bookMarkList *BML, pages_History *PL, string line)
{
    string fav;
    int posfav = line.find(',');
    fav = line.substr(1, posfav - 1);

    string nb;
    int posnb = line.find(',', posfav + 2);
    nb = line.substr(posfav + 2, posnb - posfav - 2);

    string date;
    date = line.substr(posnb + 2);

    insertAtTailBookmark(BML, createBMN(fav, nb, date));
    BML->tail->page = PL->tail;
}

void deleteBMN(bookMarkList *BML, bookMarkNode *curr)
{
    if (curr->prev != NULL)
        curr->prev->next = curr->next;
    else
        BML->head = curr->next;
    if (curr->next != NULL)
        curr->next->prev = curr->prev;
    else
        BML->tail = curr->prev;
    delete curr;
}

bookMarkNode *mergeTwoSortedBML(bookMarkList *BML1, bookMarkList *BML2)
{
    bookMarkNode *h = NULL;
    bookMarkNode *h1 = BML1->head;
    bookMarkNode *h2 = BML2->head;

    if (h1->lastVisited < h2->lastVisited)
    {
        h = h1;
        h1 = h1->next;
    }
    else
    {
        h = h2;
        h2 = h2->next;
    }
    h->prev = NULL;
    bookMarkNode *temp = h;
    while (h1 != NULL && h2 != NULL)
    {
        if (h1->lastVisited < h2->lastVisited)
        {
            temp->next = h1;
            h1->prev = temp;
            temp = h1;
            h1 = h1->next;
        }
        else
        {
            temp->next = h2;
            h2->prev = temp;
            temp = h2;
            h2 = h2->next;
        }
    }
    if (h1 != NULL)
    {
        temp->next = h1;
        h1->prev = temp;
    }
    if (h2 != NULL)
    {
        temp->next = h2;
        h2->prev = temp;
    }

    return h;
}

bookMarkNode *splitBML(bookMarkNode *head)
{

    bookMarkNode *slow = head;
    bookMarkNode *fast = head;

    // when fast gets to the end slow would be in the middle
    while (fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Split the list into two halves
    bookMarkNode *right = slow->next;
    slow->next = NULL;
    if (right != NULL)
        right->prev = NULL;

    return right; // This is the head of the second half
}

void mergeSort(bookMarkList *BML)
{
    if (BML->head == NULL || BML->head->next == NULL)
        return;

    bookMarkNode *rightHead = splitBML(BML->head);
    bookMarkNode *leftHead = BML->head;

    bookMarkList *leftList = new bookMarkList;
    bookMarkList *rightList = new bookMarkList;

    leftList->head = leftHead;
    leftList->tail = NULL;

    rightList->head = rightHead;
    rightList->tail = NULL;

    mergeSort(leftList);
    mergeSort(rightList);

    BML->head = mergeTwoSortedBML(leftList, rightList);

    // Fix tail
    bookMarkNode *temp = BML->head;
    while (temp->next != NULL)
        temp = temp->next;

    BML->tail = temp;
}

// general
void deletePageHBML(pages_History *PL, bookMarkList *BML, Page *P)
{
    Page *current = PL->head;
    bookMarkNode *currentbook = BML->head;

    while (currentbook != NULL)
    {
        if (currentbook->page == P)
        {
            deleteBMN(BML, currentbook);
        }
        currentbook = currentbook->next;
    }
    deletePage(PL, P);
}

bool isValidURL(string url)
{
    if ((url.rfind("http://", 0) == 0 || url.rfind("https://", 0) == 0) == false)
    {
        return false;
    }

    string noProtocol = (url.rfind("https://", 0) == 0)
                            ? url.substr(8)
                            : url.substr(7);

    if (noProtocol.empty())
        return false;

    if (noProtocol.find('.') == string::npos)
        return false;

    if (noProtocol[0] == '.')
        return false;

    if (noProtocol.back() == '.')
        return false;

    if (url.find(' ') != string::npos)
        return false;

    return true;
}

// function number 1
void readFromFile(pages_History *PL, bookMarkList *BML, string filename = ("text.txt"))
{
    string line;
    fstream text(filename);
    while (getline(text, line))
    {
        if (line[0] == '-')
        {
            parsePage(PL, line);
        }
        if (line[0] == '*')
        {
            parseRPage(PL, line);
        }
        if (line[0] == '#')
        {
            parseBookmark(BML, PL, line);
        }
    }
    text.close();
}

// function number 2 in stack section down

// function number 3 in main

// function number 4 in main

// function number 5
void removePagesDate(pages_History *PL, string date, bookMarkList *BML)
{
    Page *curr = PL->head;
    while (curr != NULL)
    {
        Page *tmpnext = curr->next;
        if (difftime(curr->visitedAt, stringToTime(date)) < 0)
        {
            deletePageHBML(PL, BML, curr);
        }
        curr = tmpnext;
    }
}

// function number 6
pages_History *mostrelated(pages_History *PL)
{
    Page *current = PL->head;
    int max = 0;
    while (current != NULL)
    {
        int count = 0;
        related_Pages *currelated = current->rP_head;
        while (currelated != NULL)
        {
            count++;
            currelated = currelated->next;
        }
        if (count > max)
        {
            max = count;
        }
        current = current->next;
    }
    pages_History *maxlist = new pages_History;
    maxlist->head = NULL;
    maxlist->tail = NULL;
    current = PL->head;
    while (current != NULL)
    {
        int count = 0;
        related_Pages *currelated = current->rP_head;
        while (currelated != NULL)
        {
            count++;
            currelated = currelated->next;
        }
        if (count == max)
        {
            Page *copy = new Page;
            copy->P_ID = current->P_ID;
            copy->URL = current->URL;
            copy->title = current->title;
            copy->visitedAt = current->visitedAt;
            copy->next = NULL;
            copy->prev = NULL;
            copy->rP_head = current->rP_head;
            insertAtTailPage(maxlist, copy);
        }
        current = current->next;
    }
    return maxlist;
}

// function number 7
void deletePageUser(pages_History *PL, bookMarkList *BML, Page *P)
{
    bookMarkNode *currentbook = BML->head;
    while (currentbook != NULL)
    {
        bookMarkNode *nextBook = currentbook->next;

        if (currentbook->page != NULL && currentbook->page->P_ID == P->P_ID)
        {
            deleteBMN(BML, currentbook);
        }

        currentbook = nextBook;
    }

    deletePage(PL, P);
}

// function number 8
bookMarkList *mostRecentVisitBML(bookMarkList *BML, int number)
{
    bookMarkList *mostV = new bookMarkList;
    mostV->head = NULL;
    mostV->tail = NULL;

    if (number <= 0)
        return mostV;

    bookMarkNode *curr = BML->tail;
    for (int i = 0; i < number && curr != NULL; i++)
    {
        bookMarkNode *temp = new bookMarkNode;
        temp->page = curr->page;
        temp->favorite = curr->favorite;
        temp->visitCount = curr->visitCount;
        temp->lastVisited = curr->lastVisited;
        temp->prev = NULL;
        temp->next = NULL;

        insertAtTailBookmark(mostV, temp);
        curr = curr->prev;
    }

    return mostV;
}

// function number 9
pages_History *searchurl(pages_History *PL, string sub)
{
    Page *current = PL->head;

    pages_History *sameurl = new pages_History;
    sameurl->head = NULL;
    sameurl->tail = NULL;

    while (current != NULL)
    {
        if (current->URL.find(sub) != string::npos)
        {
            Page *temp = new Page;
            temp->P_ID = current->P_ID;
            temp->URL = current->URL;
            temp->title = current->title;
            temp->visitedAt = current->visitedAt;
            temp->rP_head = current->rP_head;
            temp->next = temp->prev = NULL;

            insertAtTailPage(sameurl, temp);
        }
        current = current->next;
    }
    return sameurl;
}

// function number 10
void removeleastbookmark(bookMarkList *BML)
{
    bookMarkNode *current = BML->head;
    bookMarkNode *leastvisited = BML->head;
    while (current != NULL)
    {
        if (current->visitCount < leastvisited->visitCount)
        {
            leastvisited = current;
        }
        current = current->next;
    }
    deleteBMN(BML, leastvisited);
}

// function number 11

void writeToFile(pages_History *PL, bookMarkList *BML, string filename = ("text.txt"))
{
    // OPEN FILE IN TRUNCATE MODE (clears file)
    fstream text(filename, ios::out | ios::trunc);

    if (!text)
    {
        cout << "Error opening file.\n";
        return;
    }

    Page *currP = PL->head;

    while (currP != NULL)
    {
        text << "-" << currP->P_ID << ", "
             << currP->URL << ", "
             << currP->title << ", "
             << timeToString(currP->visitedAt) << endl;

        related_Pages *rp = currP->rP_head;
        while (rp != NULL)
        {
            text << "*" << rp->R_ID << ", "
                 << rp->URL << ", "
                 << rp->title << endl;

            rp = rp->next;
        }

        bookMarkNode *bm = BML->head;
        while (bm != NULL)
        {
            if (bm->page == currP)
            {
                text << "#" << (bm->favorite ? "yes" : "no") << ", "
                     << bm->visitCount << ", "
                     << timeToString(bm->lastVisited) << endl;
            }

            bm = bm->next;
        }

        currP = currP->next;
    }

    text.close();
}

// stack

// structs for stack

struct StackNode
{
    Page *data;
    StackNode *next;
};

struct Stack
{
    StackNode *top;
};

void initStack(Stack *S)
{
    S->top = NULL;
}

void push(Stack *S, Page *P)
{
    StackNode *node = new StackNode;
    node->data = P;
    node->next = S->top;
    S->top = node;
}

Page *pop(Stack *S)
{
    if (S->top == NULL)
        return NULL;

    StackNode *temp = S->top;
    S->top = S->top->next;

    Page *value = temp->data;
    delete temp;

    return value;
}

bool isEmpty(Stack *S)
{
    return S->top == NULL;
}

void clearStack(Stack *S)
{
    while (!isEmpty(S))
        pop(S);
}

pages_History copyingList(pages_History *tempL, pages_History *PL)
{
    Page *curr = PL->head;
    while (curr != NULL)
    {
        Page *temp = new Page;
        temp->P_ID = curr->P_ID;
        temp->rP_head = curr->rP_head;
        temp->title = curr->title;
        temp->URL = curr->URL;
        temp->visitedAt = curr->visitedAt;
        insertAtTailPage(tempL, temp);
        curr = curr->next;
    }
}

// merge sort the copied linked list

Page *split(Page *head)
{
    Page *slow = head;
    Page *fast = head->next;

    while (fast && fast->next)
    {
        fast = fast->next->next;
        slow = slow->next;
    }

    Page *second = slow->next;
    slow->next = NULL;
    if (second)
        second->prev = NULL;

    return second;
}

Page *mergeLists(Page *first, Page *second)
{
    if (first == NULL)
        return second;
    if (second == NULL)
        return first;

    if (first->visitedAt <= second->visitedAt)
    {
        first->next = mergeLists(first->next, second);
        if (first->next)
            first->next->prev = first;
        first->prev = NULL;
        return first;
    }
    else
    {
        second->next = mergeLists(first, second->next);
        if (second->next)
            second->next->prev = second;
        second->prev = NULL;
        return second;
    }
}

Page *mergeSort(Page *head)
{
    if (head == NULL || head->next == NULL)
        return head;

    Page *second = split(head);

    head = mergeSort(head);
    second = mergeSort(second);

    return mergeLists(head, second);
}

void sortPagesByVisitedAt(pages_History *tempL)
{
    if (tempL->head == NULL || tempL->head->next == NULL)
        return;

    tempL->head = mergeSort(tempL->head);

    // Fix tail pointer
    Page *temp = tempL->head;
    tempL->tail = NULL;

    while (temp)
    {
        if (temp->next == NULL)
            tempL->tail = temp;
        temp = temp->next;
    }
}

// add the sorted list into the backward stack

void addSortedToBack(pages_History *tempL, Stack *backstack)
{
    Page *curr = tempL->head;
    while (curr != NULL)
    {
        push(backstack, curr);
        curr = curr->next;
    }
}

int main()
{
    // welcoming a user
    cout << "*****************************************" << endl
         << "WELCOME TO MAHDI AND LEA'S WEB BROWSING !" << endl
         << "*****************************************" << endl;

    // set time environment
    setenv("TZ", "UTC0", 1); // disables DST completely
    tzset();

    // initialize
    pages_History *PL = new pages_History;
    PL->head = NULL;
    PL->tail = NULL;

    bookMarkList *BML = new bookMarkList;
    BML->head = NULL;
    BML->tail = NULL;

    // populate data
    readFromFile(PL, BML, "text.txt");

    // ask the user what to do
    do
    {
        cout << "Choose your operation: " << endl;
        cout << "1. Display all data (pages history and bookmark list)" << endl
             << "2. Navigate your pages history " << endl
             << "3. Create a new page" << endl
             << "4. Add a bookmark" << endl
             << "5. Insert a date to delete the pages older than it" << endl
             << "6. Display the most related pages" << endl
             << "7. Delete a page by inserting its ID" << endl
             << "8. Display the number of the most recently visited bookmarks" << endl
             << "9. Display the pages that contains a string in the URLs" << endl
             << "10. Delete the least visited bookmark" << endl
             << "11. Save the changes to the file" << endl;

        int choice;
        do
        {
            cout << "Enter the corresponding number: ";
            cin >> choice;
        } while (choice < 1 || choice > 11);

        // initialize user page properties
        string id, url, title, date;

        // initalize user page
        Page *found;
        string delDate;
        string userID;
        string substring;

        // initialize user related page properties
        related_Pages *found2;
        string rid, rtitile, rurl;
        int size;

        // initailize bookmark
        bookMarkList *newBML;
        int BMnumber;

        // intialize add bml
        string bid;
        string bdate;
        string favorite;
        string nb;
        bookMarkNode *found3;
        Page *pagetobookmark;

        // initialize other
        pages_History *maxPages = NULL;

        // initialize navigation (stacks)
        Stack *backStack = new Stack;
        Stack *forwardStack = new Stack;

        initStack(backStack);
        initStack(forwardStack);

        char navOp;

        // creating a new linked list

        pages_History *tempL = new pages_History;
        tempL->head = NULL;
        tempL->tail = NULL;

        // perform chosen operation
        switch (choice)
        {
        case 1:
            displayPL(PL);
            displayBML(BML);
            break;

        case 2:
            cout << "You are currently navigating your history." << endl;
            // sort the temporary list to add into the backward stack
            copyingList(tempL, PL);
            sortPagesByVisitedAt(tempL);
            addSortedToBack(tempL, backStack);
            if (isEmpty(backStack) && isEmpty(forwardStack))
            {
                cout << "No history found." << endl;
                break;
            }

            do
            {
                do
                {
                    cout << "Enter (o) to open the current page, (<) to go back, (>) to go forward, (e) to exit: " << endl;
                    cin >> navOp;
                } while (navOp != 'o' && navOp != '<' && navOp != '>' && navOp != 'e');
                if (navOp == 'o')
                {
                    if (isEmpty(backStack))
                    {
                        cout << "No history." << endl;
                        continue;
                    }
                    displayP(backStack->top->data);
                }
                else if (navOp == 'e')
                    break;
                else if (navOp == '<')
                {
                    Page *temp = pop(backStack);
                    if (temp == NULL)
                    {
                        cout << "No history." << endl;
                        continue;
                    }
                    push(forwardStack, temp);
                }
                else if (navOp == '>')
                {
                    Page *temp = pop(forwardStack);
                    if (temp == NULL)
                    {
                        cout << "No history." << endl;
                        continue;
                    }
                    push(backStack, temp);
                }

            } while (true);
            break;

        case 3:
            cout << "Input ID: ";
            cin >> id;
            found = pageExists(PL, id);

            if (found != NULL)
            {
                cout << "Page with id " << id << " already exists" << endl;
                displayP(found);
            }
            else
            {
                cin.ignore();

                do
                {
                    cout << "Input URL: ";
                    getline(cin, url);
                } while (!isValidURL(url));

                cout << "Input title: ";
                getline(cin, title);

                cout << "Input date: " << endl;
                date = inputDateTime();

                found = createPage(id, url, title, date);
                insertAtTailPage(PL, found);

                cout << "Enter the number of related pages you want to create: ";
                cin >> size;

                for (int i = 0; i < size; i++)
                {
                    do
                    {
                        cout << "Input ID for related page: ";
                        cin >> rid;
                        found2 = rpExists(PL, rid);
                        if (found2 != NULL)
                            cout << "Related page with id " << rid << " already exists." << endl;
                    } while (found2 != NULL);

                    cin.ignore();

                    cout << "Input title for the related page: ";
                    getline(cin, rtitile);

                    do
                    {
                        cout << "Input URL for the related page: ";
                        getline(cin, rurl);
                    } while (!isValidURL(rurl));

                    if (PL->tail->rP_head == NULL)
                    {
                        PL->tail->rP_head = createRPage(rid, rurl, rtitile);
                    }
                    else
                    {
                        related_Pages *curr = PL->tail->rP_head;
                        while (curr->next != NULL)
                            curr = curr->next;
                        curr->next = createRPage(rid, rurl, rtitile);
                    }
                }

                cout << "Page added successfully!!" << endl;
            }
            break;

        case 4:
            cout << "Enter the ID of the page you want to add a bookmark to: ";
            cin >> bid;
            pagetobookmark = pageExists(PL, bid);
            if (pagetobookmark == NULL)
            {
                cout << "Page with ID " << bid << " does not exist!" << endl;
                break;
            }
            do
            {
                cout << "Choose if its your favorite (yes or no): ";
                cin >> favorite;
            } while (favorite != "yes" && favorite != "no");
            cout << "Enter the date and time: " << endl;
            bdate = inputDateTime();
            cout << "Enter the number of times visited: ";
            cin >> nb;
            found3 = createBMN(favorite, nb, bdate);
            found3->page = pagetobookmark;
            insertAtTailBookmark(BML, found3);
            cout << "BookMark Added Sucessfully!!" << endl;
            break;

        case 5:
            cout << "Enter the corresponding date: " << endl;
            delDate = inputDateTime();
            removePagesDate(PL, delDate, BML);
            cout << "Page(s) deleted succesfully!!" << endl;
            break;

        case 6:
            maxPages = mostrelated(PL);
            displayPL(maxPages);
            break;

        case 7:
            cout << "Enter the ID of the page you want to delete: ";
            cin >> userID;
            if (!pageExists(PL, userID))
                cout << "The ID you entered isn't found" << endl;
            else
            {
                deletePageUser(PL, BML, pageExists(PL, userID));
                cout << "Page with ID " << userID << " is deleted successfully!" << endl;
            }
            break;

        case 8:
            cout << "Enter the number of bookmarks you want to return: ";
            cin >> BMnumber;
            mergeSort(BML);
            newBML = mostRecentVisitBML(BML, BMnumber);
            displayBML(newBML);
            break;

        case 9:
            cout << "Enter the substring to search for in the URLs: ";
            cin.ignore();
            getline(cin, substring);
            displayPL(searchurl(PL, substring));
            break;

        case 10:
            if (BML->head == NULL)
            {
                cout << "No bookmarks found." << endl;
                break;
            }
            removeleastbookmark(BML);
            cout << "Least visited bookmark deleted." << endl;
            break;

        case 11:
            cout << "Saving to file...\n";
            writeToFile(PL, BML, "text.txt");
            cout << "Saved to file!\n";
            break;

        default:
            break;
        }

        int again;
        do
        {
            cout << "Do you want to choose again? (enter 1 for yes and 0 for no) ";
            cin >> again;
        } while (again != 0 && again != 1);
        if (again == 0)
            break;
    } while (true);

    // Save to file
    cout << "Saving to file...\n";
    writeToFile(PL, BML, "text.txt");
    cout << "Saved to file!\n";

    // free memory
    cout << "Freeing unreleased memory..." << endl;

    // Free memory for pages and related pages
    Page *currPage = PL->head;
    while (currPage != NULL)
    {
        Page *nextPage = currPage->next;

        // Free related pages
        related_Pages *currRP = currPage->rP_head;
        while (currRP != NULL)
        {
            related_Pages *nextRP = currRP->next;
            delete currRP;
            currRP = nextRP;
        }
        delete currPage;

        currPage = nextPage;
    }
    delete PL;

    // Free memory for bookmarks
    bookMarkNode *currBM = BML->head;
    while (currBM != NULL)
    {
        bookMarkNode *nextBM = currBM->next;
        delete currBM;
        currBM = nextBM;
    }
    delete BML;

    cout << "Freed unreleased memory!" << endl;

    return 0;
}

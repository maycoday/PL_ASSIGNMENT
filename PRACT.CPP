// program1_rotations.cpp
// Simple student-style array rotation (left & right)
#include <iostream>
#include <vector>
using namespace std;

void leftRotate(vector<int>& a, int k) {
    int n = a.size();
    k %= n;
    vector<int> tmp(n);
    for (int i = 0; i < n; ++i)
        tmp[i] = a[(i + k) % n];
    a = tmp;
}

void rightRotate(vector<int>& a, int k) {
    int n = a.size();
    k %= n;
    leftRotate(a, n - k); // right rotate by k == left rotate by n-k
}

int main() {
    vector<int> arr = {1,2,3,4,5,6};
    int k = 2;
    cout << "Original: ";
    for (int x: arr) cout << x << " ";
    cout << "\n";

    leftRotate(arr, k);
    cout << "After left rotate by " << k << ": ";
    for (int x: arr) cout << x << " ";
    cout << "\n";

    rightRotate(arr, k);
    cout << "After right rotate by " << k << " (restored): ";
    for (int x: arr) cout << x << " ";
    cout << "\n";
    return 0;
}


///////

// program2_matrix_ops.cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    // example matrices: A (2x3) and B (2x3) for addition; For mult use B2 (3x2)
    vector<vector<int>> A = {{1,2,3},{4,5,6}};
    vector<vector<int>> B = {{7,8,9},{10,11,12}};

    int r = A.size(), c = A[0].size();

    // Addition (valid only if sizes equal)
    vector<vector<int>> add(r, vector<int>(c,0));
    for (int i=0;i<r;i++)
        for (int j=0;j<c;j++)
            add[i][j] = A[i][j] + B[i][j];

    cout << "Addition result:\n";
    for (auto &row: add) {
        for (int v: row) cout << v << " ";
        cout << "\n";
    }

    // Multiplication example: A (2x3) * C (3x2)
    vector<vector<int>> C = {{1,2},{3,4},{5,6}}; // 3x2
    int p = C[0].size(); // result will be r x p
    vector<vector<int>> mul(r, vector<int>(p,0));
    for (int i=0;i<r;i++)
        for (int j=0;j<p;j++)
            for (int k=0;k<(int)C.size();k++)
                mul[i][j] += A[i][k] * C[k][j];

    cout << "\nMultiplication result (A * C):\n";
    for (auto &row: mul) {
        for (int v: row) cout << v << " ";
        cout << "\n";
    }
    return 0;
}






///////////

// program3_poly_add.cpp
#include <iostream>
using namespace std;

// Node for polynomial term: coeff * x^pow
struct Node {
    int coeff;
    int pow;
    Node* next;
    Node(int c, int p): coeff(c), pow(p), next(NULL) {}
};

// helper to append at end (student-style)
void append(Node*& head, int coeff, int pow) {
    Node* nn = new Node(coeff, pow);
    if (!head) { head = nn; return; }
    Node* t = head;
    while (t->next) t = t->next;
    t->next = nn;
}

// print polynomial
void printPoly(Node* head) {
    while (head) {
        cout << head->coeff << "x^" << head->pow;
        if (head->next) cout << " + ";
        head = head->next;
    }
    cout << "\n";
}

// add two poly lists (assume sorted by decreasing power)
Node* addPoly(Node* p1, Node* p2) {
    Node* res = NULL;
    while (p1 && p2) {
        if (p1->pow > p2->pow) {
            append(res, p1->coeff, p1->pow);
            p1 = p1->next;
        } else if (p1->pow < p2->pow) {
            append(res, p2->coeff, p2->pow);
            p2 = p2->next;
        } else { // equal powers
            append(res, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next; p2 = p2->next;
        }
    }
    while (p1) { append(res, p1->coeff, p1->pow); p1 = p1->next; }
    while (p2) { append(res, p2->coeff, p2->pow); p2 = p2->next; }
    return res;
}

int main() {
    // poly1: 5x^3 + 4x^2 + 2x^0
    Node* p1 = NULL;
    append(p1, 5, 3); append(p1, 4, 2); append(p1, 2, 0);

    // poly2: 3x^3 + 1x^1 + 6x^0
    Node* p2 = NULL;
    append(p2, 3, 3); append(p2, 1, 1); append(p2, 6, 0);

    cout << "P1: "; printPoly(p1);
    cout << "P2: "; printPoly(p2);

    Node* sum = addPoly(p1, p2);
    cout << "Sum: "; printPoly(sum);
    return 0;
}


//////////
// program4_doubly_merge_sort.cpp
#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int d): data(d), prev(NULL), next(NULL) {}
};

void append(DNode*& head, int val) {
    DNode* n = new DNode(val);
    if (!head) { head = n; return; }
    DNode* t = head;
    while (t->next) t = t->next;
    t->next = n; n->prev = t;
}

void printList(DNode* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << "\n";
}

// merge list B into A at alternate positions (consume B)
void mergeAlternate(DNode*& A, DNode*& B) {
    DNode *p = A, *q = B;
    while (p && q) {
        DNode* qnext = q->next;
        DNode* pnext = p->next;

        // insert q after p
        p->next = q;
        q->prev = p;
        q->next = pnext;
        if (pnext) pnext->prev = q;

        // advance
        p = pnext;
        q = qnext;
    }
    // if q remains and A ended, append remaining q nodes at end of A
    if (!A) A = B;
    B = NULL; // consumed
}

// simple bubble sort on doubly linked list (student-style)
void sortDList(DNode* head) {
    if (!head) return;
    bool swapped = true;
    while (swapped) {
        swapped = false;
        DNode* t = head;
        while (t->next) {
            if (t->data > t->next->data) {
                int tmp = t->data; t->data = t->next->data; t->next->data = tmp;
                swapped = true;
            }
            t = t->next;
        }
    }
}

int main() {
    DNode* A = NULL;
    DNode* B = NULL;
    // list A
    append(A, 1); append(A, 3); append(A, 5); append(A, 7);
    // list B
    append(B, 2); append(B, 4); append(B, 6);

    cout << "A before: "; printList(A);
    cout << "B before: "; printList(B);

    mergeAlternate(A, B);

    cout << "After merging B into A at alternate positions:\n";
    cout << "A merged: "; printList(A);

    sortDList(A);
    cout << "Sorted merged list: "; printList(A);

    return 0;
}



//////////

// program5_railway_circular.cpp
#include <iostream>
using namespace std;

struct Seat {
    int seatNo;
    string name;
    bool booked;
    Seat* next;
    Seat(int n): seatNo(n), name(""), booked(false), next(NULL) {}
};

class Reservation {
    Seat* head;
    int total;
public:
    Reservation(int n): head(NULL), total(n) {
        // create circular linked list of seats 1..n
        Seat* prev = NULL;
        for (int i=1;i<=n;i++) {
            Seat* s = new Seat(i);
            if (!head) head = s;
            else prev->next = s;
            prev = s;
        }
        prev->next = head; // circular
    }

    bool bookSeat(int seatNo, const string& passenger) {
        Seat* t = head;
        for (int i=0;i<total;i++) {
            if (t->seatNo == seatNo) {
                if (t->booked) return false;
                t->booked = true; t->name = passenger; return true;
            }
            t = t->next;
        }
        return false;
    }

    bool cancelSeat(int seatNo) {
        Seat* t = head;
        for (int i=0;i<total;i++) {
            if (t->seatNo == seatNo) {
                if (!t->booked) return false;
                t->booked = false; t->name = ""; return true;
            }
            t = t->next;
        }
        return false;
    }

    void display() {
        cout << "SeatNo\tStatus\tPassenger\n";
        Seat* t = head;
        for (int i=0;i<total;i++) {
            cout << t->seatNo << "\t" << (t->booked ? "Booked" : "Free");
            if (t->booked) cout << "\t" << t->name;
            cout << "\n";
            t = t->next;
        }
    }
};

int main() {
    Reservation r(5); // 5 seats sample
    r.bookSeat(1, "Alice");
    r.bookSeat(3, "Bob");
    cout << "Current reservation list:\n";
    r.display();

    cout << "\nCancelling seat 3\n";
    r.cancelSeat(3);
    r.display();
    return 0;
}





// program6_8queens_stack.cpp
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

// we'll store positions as (row, col). We'll place one queen per row.
struct Pos { int r,c; };
bool safe(const vector<Pos>& placed, int r, int c) {
    for (auto &p: placed) {
        if (p.c == c) return false;
        if (abs(p.r - r) == abs(p.c - c)) return false;
    }
    return true;
}

int main() {
    const int N = 8;
    stack<Pos> st;
    vector<Pos> placed;
    int row = 0;
    int col = 0;

    // We'll do iterative backtracking: try columns in each row, push placed,
    // if fail, pop and try next column.
    vector<int> nextCol(N, 0); // next column to try for each row

    while (row >= 0 && row < N) {
        bool placedThisRow = false;
        for (int c = nextCol[row]; c < N; ++c) {
            if (safe(placed, row, c)) {
                st.push({row, c});
                placed.push_back({row, c});
                nextCol[row] = c + 1; // next time try next column
                row++;
                if (row < N) nextCol[row] = 0;
                placedThisRow = true;
                break;
            }
        }
        if (!placedThisRow) {
            // no position in this row; backtrack
            nextCol[row] = 0;
            row--;
            if (row >= 0) {
                // pop last placed
                st.pop();
                placed.pop_back();
            }
        }
    }

    if ((int)placed.size() == N) {
        cout << "One solution (row, col):\n";
        for (auto &p: placed) cout << "(" << p.r << "," << p.c << ") ";
        cout << "\n";
        // print board
        vector<string> board(N, string(N,'.'));
        for (auto &p: placed) board[p.r][p.c] = 'Q';
        cout << "Board:\n";
        for (auto &s: board) cout << s << "\n";
    } else {
        cout << "No solution found (shouldn't happen)\n";
    }
    return 0;
}



///////////
// program7_hanoi.cpp
#include <iostream>
using namespace std;

void hanoi(int n, char src, char aux, char dst) {
    if (n == 0) return;
    hanoi(n-1, src, dst, aux);
    cout << "Move disk " << n << " from " << src << " to " << dst << "\n";
    hanoi(n-1, aux, src, dst);
}

int main() {
    int n = 3; // example
    cout << "Tower of Hanoi moves for " << n << " disks:\n";
    hanoi(n, 'A', 'B', 'C');
    return 0;
}


////////////
// program8_priority_queue.cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Patient {
    string name;
    int priority; // smaller number => higher priority, or vice-versa; choose smaller => higher
    Patient(string n="", int p=0): name(n), priority(p) {}
};

// Simple priority queue implemented with vector (student-style)
class AppointmentPQ {
    vector<Patient> arr;
public:
    void insert(const Patient& p) {
        arr.push_back(p);
    }
    // extract highest priority (smallest priority number)
    Patient extractMin() {
        if (arr.empty()) return Patient("", -1);
        int idx = 0;
        for (int i=1;i<(int)arr.size();i++)
            if (arr[i].priority < arr[idx].priority) idx = i;
        Patient res = arr[idx];
        arr.erase(arr.begin() + idx);
        return res;
    }
    bool empty() const { return arr.empty(); }
    void display() {
        cout << "Appointments (unsorted view):\n";
        for (auto &p: arr) cout << p.name << " (prio=" << p.priority << ")\n";
    }
};

int main() {
    AppointmentPQ pq;
    pq.insert(Patient("Alice", 3));
    pq.insert(Patient("Bob", 1));
    pq.insert(Patient("Charlie", 2));

    cout << "Before extracting:\n";
    pq.display();

    cout << "\nServing patients in priority order:\n";
    while (!pq.empty()) {
        Patient p = pq.extractMin();
        cout << "Serving " << p.name << " with priority " << p.priority << "\n";
    }
    return 0;
}


/////////

// program9_scheduling.cpp
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int pid;
    int at; // arrival time
    int bt; // burst time
    Process(int p=0,int a=0,int b=0): pid(p), at(a), bt(b) {}
};

// FCFS: simple queue
void FCFS(vector<Process> procs) {
    sort(procs.begin(), procs.end(), [](const Process&a,const Process&b){return a.at<b.at;});
    int time = 0;
    cout << "FCFS schedule order:\n";
    for (auto &p: procs) {
        if (time < p.at) time = p.at;
        cout << "P" << p.pid << " (start " << time << ", burst " << p.bt << ")\n";
        time += p.bt;
    }
}

// SJF non-preemptive: pick smallest burst among arrived
void SJF(vector<Process> procs) {
    sort(procs.begin(), procs.end(), [](const Process&a,const Process&b){return a.at<b.at;});
    vector<bool> done(procs.size(), false);
    int doneCnt = 0;
    int time = 0;
    cout << "SJF (non-preemptive) schedule order:\n";
    while (doneCnt < (int)procs.size()) {
        int idx = -1;
        int minBT = 1e9;
        for (int i=0;i<(int)procs.size();i++) {
            if (!done[i] && procs[i].at <= time) {
                if (procs[i].bt < minBT) {
                    minBT = procs[i].bt; idx = i;
                }
            }
        }
        if (idx == -1) { // no arrived process
            time++; continue;
        }
        cout << "P" << procs[idx].pid << " (start " << time << ", burst " << procs[idx].bt << ")\n";
        time += procs[idx].bt;
        done[idx] = true; doneCnt++;
    }
}

int main() {
    vector<Process> p = { {1,0,5}, {2,2,3}, {3,4,1}, {4,6,2} };
    FCFS(p);
    cout << "\n";
    SJF(p);
    return 0;
}



////////////

// program10_palindrome_deque.cpp
#include <iostream>
#include <deque>
#include <cctype>
using namespace std;

bool isPalindrome(const string& s) {
    deque<char> dq;
    for (char ch: s) {
        if (isalnum((unsigned char)ch))
            dq.push_back(tolower((unsigned char)ch));
    }
    while (dq.size() > 1) {
        if (dq.front() != dq.back()) return false;
        dq.pop_front(); dq.pop_back();
    }
    return true;
}

int main() {
    string s1 = "A man, a plan, a canal, Panama";
    cout << "\"" << s1 << "\" is ";
    cout << (isPalindrome(s1) ? "a palindrome\n" : "not a palindrome\n");
    return 0;
}

///////////
// program11_phonebook_sentinel.cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct FriendEntry {
    string name;
    string mobile;
};

bool cmpByName(const FriendEntry& a, const FriendEntry& b) {
    return a.name < b.name;
}

// Sentinel linear search on sorted vector by name (student-style)
// returns index if found, else -1
int sentinelSearch(const vector<FriendEntry>& phone, const string& key) {
    int n = phone.size();
    if (n == 0) return -1;
    // copy last element as sentinel (we'll simulate sentinel by temporary vector)
    vector<FriendEntry> tmp = phone;
    tmp.push_back({key, ""});
    int i = 0;
    while (tmp[i].name != key) i++;
    if (i < n) return i; // found in real array
    return -1; // sentinel only
}

int main() {
    vector<FriendEntry> phone = { {"Alice","9991110001"}, {"Bob","9991110002"} };
    sort(phone.begin(), phone.end(), cmpByName);

    string searchName = "Charlie";
    int idx = sentinelSearch(phone, searchName);
    if (idx != -1) {
        cout << searchName << " found: " << phone[idx].mobile << "\n";
    } else {
        cout << searchName << " not found. Inserting.\n";
        phone.push_back({searchName,"9991110003"});
        sort(phone.begin(), phone.end(), cmpByName);
    }

    cout << "Phonebook:\n";
    for (auto &e: phone) cout << e.name << " : " << e.mobile << "\n";
    return 0;
}

/////////
// program12_merge_sort_float.cpp
#include <iostream>
#include <vector>
using namespace std;

void mergeVec(vector<double>& a, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<double> L(n1), R(n2);
    for (int i=0;i<n1;i++) L[i] = a[l+i];
    for (int j=0;j<n2;j++) R[j] = a[m+1+j];
    int i=0,j=0,k=l;
    while (i<n1 && j<n2) {
        if (L[i] <= R[j]) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i<n1) a[k++] = L[i++];
    while (j<n2) a[k++] = R[j++];
}

void mergeSort(vector<double>& a, int l, int r) {
    if (l < r) {
        int m = l + (r-l)/2;
        mergeSort(a,l,m);
        mergeSort(a,m+1,r);
        mergeVec(a,l,m,r);
    }
}

int main() {
    vector<double> arr = {56.5, 33.2, 78.1, 12.4, 56.0};
    cout << "Before sorting:\n";
    for (double v: arr) cout << v << " ";
    cout << "\n";
    mergeSort(arr, 0, (int)arr.size()-1);
    cout << "After merge sort ascending:\n";
    for (double v: arr) cout << v << " ";
    cout << "\n";
    return 0;
}

///////////////

// program13_hash_chaining_overs.cpp
#include <iostream>
#include <vector>
#include <list>
using namespace std;

int main() {
    int overs = 12;
    vector<int> data = {10,5,4,14,15,20,1,11,6,16,36,28};
    vector<list<int>> table(overs); // chaining with lists

    auto hashfn = [&](int key) { return key % overs; };

    // insert using separate chaining (replacement not needed for chaining; we append)
    for (int key: data) {
        int idx = hashfn(key);
        table[idx].push_back(key);
    }

    // display
    cout << "Hash Table (size " << overs << "):\n";
    for (int i=0;i<overs;i++) {
        cout << i << " -> ";
        for (int v: table[i]) cout << v << " -> ";
        cout << "NULL\n";
    }
    return 0;
}

////////
// program14_medical_hash.cpp
#include <iostream>
#include <vector>
#include <list>
using namespace std;

int main() {
    int tableSize = 9;
    vector<int> items = {101, 23, 34, 45, 56, 67, 78}; // sample product keys (you can change)
    vector<list<int>> table(tableSize);

    auto h = [&](int key){ return key % tableSize; };

    // insert items into hash table
    for (int k: items) {
        int idx = h(k);
        table[idx].push_back(k);
    }

    cout << "Medical shop hash table (key % 9):\n";
    for (int i=0;i<tableSize;i++) {
        cout << i << " -> ";
        for (int x: table[i]) cout << x << " -> ";
        cout << "NULL\n";
    }

    // simple search demo
    int keyToFind = 34;
    int idx = h(keyToFind);
    bool found = false;
    for (int x: table[idx]) if (x == keyToFind) found = true;
    cout << "\nSearch for " << keyToFind << ": " << (found ? "Found" : "Not Found") << "\n";
    return 0;
}

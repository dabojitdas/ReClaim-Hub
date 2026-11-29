#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

const int NC = 6, NZ = 9; // 6 categories, 9 zones
const int MAXAPP = 3;     // applicants allowed per matched item
const int NEED = 3;       // name + color (mandatory) + at least 1 of brand/marks

// ---------- small input helpers ----------
int readInt()
{
    int x;
    while (!(cin >> x))
    {
        if (cin.eof())
        {
            cout << "\nInput ended. Goodbye!\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
    }
    return x;
}

string ask(string text)
{ // reads a whole line (spaces allowed)
    string s;
    cout << text;
    getline(cin >> ws, s);
    while (!s.empty() && isspace((unsigned char)s.back()))
        s.pop_back();
    return s;
}

string lower(string s)
{ // so "Black" and "black" are the same
    for (char &c : s)
        c = tolower((unsigned char)c);
    return s;
}

int choose(string title, string list[], int n, string hints[] = NULL)
{ // pick an option by number (optional hints for categories)
    cout << "\n"
         << title << ":\n";
    for (int i = 0; i < n; i++)
    {
        cout << "  " << i << " => " << list[i];
        if (hints != NULL)
            cout << " (e.g., " << hints[i] << ")";
        cout << "\n";
    }
    cout << "Select number: ";
    int x = readInt();
    while (x < 0 || x >= n)
    {
        cout << "Invalid, try again: ";
        x = readInt();
    }
    return x;
}

// 1. ARRAY
string categories[NC] = {"Electronics", "Accessories", "Books", "Clothes", "Academic", "Others"};
string catExamples[NC] = {
    "Phone, Watch, Calculator",
    "Wallet, Keys, Sunglasses",
    "Physics, Chemistry, Math",
    "Jacket, Hoodie, Cap",
    "ID Card, Notebook, Lab Coat",
    "Water Bottle, Umbrella, Bag"};

string zones[NZ] = {
    "Building 1",
    "Building 2",
    "Building 3",
    "Building 4",
    "Building 5",
    "Library (B3, 3rd Floor)",
    "Reading Room (B3, 4th Floor)",
    "Canteen (B3, 10th Floor)",
    "Admission Office (B1, Ground Floor)"};

int zoneLost[NZ] = {0}; // lost reports per zone (for the hotspot)

// 5. GRAPH: adjacency matrix (1 = zones are directly connected)
// B1-B2-B3 sequential; B4 & B5 separate;
// Library(3F), Reading Room(4F), Canteen(10F) in B3; Admission Office(GF) in B1
int graph[NZ][NZ] = {
    // B1 B2 B3 B4 B5 Lib RR Can Adm
    {0, 1, 0, 0, 0, 0, 0, 0, 1}, // 0: Building 1       -> B2, Admission Office
    {1, 0, 1, 0, 0, 0, 0, 0, 0}, // 1: Building 2       -> B1, B3
    {0, 1, 0, 0, 0, 1, 1, 1, 0}, // 2: Building 3       -> B2, Library, Reading Room, Canteen
    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 3: Building 4       -> Separate
    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 4: Building 5       -> Separate
    {0, 0, 1, 0, 0, 0, 1, 0, 0}, // 5: Library (B3 3F)  -> B3, Reading Room
    {0, 0, 1, 0, 0, 1, 0, 1, 0}, // 6: Reading Rm (4F)  -> B3, Library, Canteen
    {0, 0, 1, 0, 0, 0, 1, 0, 0}, // 7: Canteen (B3 10F) -> B3, Reading Room
    {1, 0, 0, 0, 0, 0, 0, 0, 0}  // 8: Admission (B1)   -> B1
};

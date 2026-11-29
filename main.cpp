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
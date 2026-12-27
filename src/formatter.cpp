#include "formatter.hpp"

#include <iostream>

using namespace std;

// Print a horizontal border using the calculated column widths.
void printBorder(const std::vector<size_t> &widths)
{
    cout << "+";
    for (size_t w : widths)
    {
        cout << string(w + 2, '-') << '+';
    }
    cout << '\n';
}

// Print each cell with padding to keep the table columns aligned.
void printRow(const vector<string> &cells, const vector<size_t> &widths)
{
    cout << '|';
    for (size_t i = 0; i < cells.size(); i++)
    {
        cout << ' ' << cells[i]
             << string(widths[i] - cells[i].size(), ' ')
             << " |";
    }
    cout << '\n';
}
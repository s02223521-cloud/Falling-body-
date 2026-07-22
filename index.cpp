#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

const double G = 9.8; // m/s^2

// Time to fall a distance y (meters), starting from rest: t = sqrt(2y/g)
double fallTime(double y) {
    return sqrt(2.0 * y / G);
}

double readPositiveDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val > 0) {
            return val;
        }
        cout << "  Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showComparison() {
    double t100 = fallTime(100.0);
    double t200 = fallTime(200.0);

    cout << fixed << setprecision(4);
    cout << "\nTime to fall 100 m: " << t100 << " s\n";
    cout << "Time to fall 200 m: " << t200 << " s\n";
    cout << "Twice the 100 m time would be: " << 2 * t100 << " s\n\n";

    cout << "Why is the 200 m time less than twice the 100 m time?\n"
         << "Because t = sqrt(2y/g), t is proportional to sqrt(y), not y.\n"
         << "Doubling the distance only multiplies the time by sqrt(2) ~ 1.414,\n"
         << "not by 2. So falling twice as far only takes ~41% longer, not twice as long.\n";
}

void showTable() {
    double yMax = readPositiveDouble("Max height for table (m): ");
    double step = readPositiveDouble("Step size (m): ");

    cout << fixed << setprecision(4);
    cout << "\ny (m)\tt (s)\n";
    cout << "-----------------\n";
    for (double y = 0; y <= yMax + 1e-9; y += step) {
        cout << setw(5) << y << "\t" << fallTime(y) << "\n";
    }
}

void computeCustom() {
    double y = readPositiveDouble("Enter height to fall (m): ");
    double t = fallTime(y);
    cout << fixed << setprecision(4);
    cout << "Time to fall " << y << " m: " << t << " s\n";
}

int main() {
    cout << "=== Falling Body Calculator ===\n";
    cout << "Model: t = sqrt(2y/g), g = " << G << " m/s^2 (free fall from rest, no air resistance)\n";

    while (true) {
        cout << "\nWhat would you like to do?\n"
             << "  1) Compare fall times for 100 m and 200 m (with explanation)\n"
             << "  2) Compute fall time for a custom height\n"
             << "  3) Print a y-vs-t table (for graphing)\n"
             << "  4) Quit\n"
             << "Choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number (1-4).\n";
            continue;
        }

        switch (choice) {
            case 1: showComparison(); break;
            case 2: computeCustom(); break;
            case 3: showTable(); break;
            case 4:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Please choose 1, 2, 3, or 4.\n";
        }
    }
}

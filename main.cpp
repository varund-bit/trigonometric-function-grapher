#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

// Function prototypes for the trigonometric functions and factorial
double sin(double);
double cos(double);
double tan(double);
double sec(double);
double csc(double);
double cot(double);
long double factorial(int);

// Constant values used for calculations
const double pi = 3.141592653589793;
const double zeroThreshold = 0.0001;

int main()
{
    // Ask the user which trigonometric graph they want to display
    string choice;
    cout << "Choose a graph to plot (sin, cos, tan, sec, csc, cot): ";
    cin >> choice;

    // Convert the user's input to lowercase
    for (char &ch : choice)
    {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }

    // Check if the user entered a valid trigonometric function
    if (choice != "sin" && choice != "cos" && choice != "tan" &&
        choice != "sec" && choice != "csc" && choice != "cot")
    {
        cout << "Invalid choice. Enter sin, cos, tan, sec, csc, or cot.\n";
        return 1;
    }

    // Auto-scale Y range so sin/cos fill the height nicely while tan/sec/csc/cot show curves
    const double yMax = (choice == "sin" || choice == "cos") ? 1.0 : 4.0;
    const int halfRows = 10;              // 10 rows above y=0, 10 rows below y=0 (21 total)
    const int totalRows = halfRows * 2 + 1;
    const int stepDeg = 5;                // 5 degrees per column
    const int numCols = 360 / stepDeg + 1; // 73 columns (0° to 360°)

    // Initialize 2D character grid
    vector<string> grid(totalRows, string(numCols, ' '));

    // Draw X-axis (y = 0) and Y-axis (x = 0°)
    for (int c = 0; c < numCols; c++)
    {
        grid[halfRows][c] = '-';
    }
    for (int r = 0; r < totalRows; r++)
    {
        grid[r][0] = '|';
    }
    grid[halfRows][0] = '+'; // origin (0, 0)

    // Compute and plot points across X = 0 to 360 degrees
    for (int c = 0; c < numCols; c++)
    {
        // Calculate the degree value for the current column
        double deg = c * stepDeg;
        bool undefined = false;
        double yVal = 0.0;

        // Calculate the Y value using the selected trigonometric function
        if (choice == "sin")
        {
            yVal = sin(deg);
        }
        else if (choice == "cos")
        {
            yVal = cos(deg);
        }
        else if (choice == "tan")
        {
            if (cos(deg) == 0.0) undefined = true;
            else yVal = tan(deg);
        }
        else if (choice == "sec")
        {
            if (cos(deg) == 0.0) undefined = true;
            else yVal = sec(deg);
        }
        else if (choice == "csc")
        {
            if (sin(deg) == 0.0) undefined = true;
            else yVal = csc(deg);
        }
        else if (choice == "cot")
        {
            if (tan(deg) == 0.0) undefined = true;
            else yVal = cot(deg);
        }

        // Check whether the function is undefined at the current degree
        if (undefined)
        {
            // Mark vertical asymptote lightly with ':'
            for (int r = 0; r < totalRows; r++)
            {
                if (grid[r][c] == ' ') grid[r][c] = ':';
            }
        }
        // Only plot points that are within the selected Y-axis range
        else if (yVal >= -yMax && yVal <= yMax)
        {
            // Map +yMax -> row 0 (top), 0 -> halfRows (middle), -yMax -> totalRows - 1 (bottom)
            int row = halfRows - static_cast<int>(round((yVal / yMax) * halfRows));
            row = max(0, min(totalRows - 1, row));
            grid[row][c] = '*';
        }
    }

    // Print the 2D X-Y graph
    cout << "\nY-axis: " << choice << "(x)   |   X-axis: 0 to 360 deg (5 deg/col)\n\n";
    cout << fixed << setprecision(1);

    // Display each row of the graph along with the Y-axis labels
    for (int r = 0; r < totalRows; r++)
    {
        // Calculate the Y-axis value for the current row
        double yLabel = yMax * (halfRows - r) / halfRows;
        if (r == 0 || r == halfRows || r == totalRows - 1)
        {
            cout << setw(5) << yLabel << " ";
        }
        else
        {
            cout << "      ";
        }
        cout << grid[r] << '\n';
    }

    // X-axis degree labels underneath
    cout << "      0"
         << string(18 - 1, ' ') << "90"
         << string(18 - 2, ' ') << "180"
         << string(18 - 3, ' ') << "270"
         << string(18 - 3, ' ') << "360 (deg)\n";

    return 0;
}

// Calculates sine using the Taylor series expansion
double sin(double x)
{
    // Convert the angle to a value between 0 and 360 degrees
    x = fmod(x, 360.0);
    if (x < 0) x += 360.0;

    // Convert degrees to radians
    x = (x * pi) / 180.0;
    double answer = 0.0;

    // Calculate sine using 10 terms of the Taylor series
    for (int i = 0; i < 10; i++)
    {
        answer += (pow(-1, i)) / (factorial((2 * i) + 1)) * (pow(x, (2 * i) + 1));
    }

    // Return zero for values that are extremely close to zero
    if (abs(answer) < zeroThreshold)
        return 0.0;
    else
        return answer;
}

// Calculates cosine using the Taylor series expansion
double cos(double x)
{
    // Convert the angle to a value between 0 and 360 degrees
    x = fmod(x, 360.0);
    if (x < 0) x += 360.0;

    // Convert degrees to radians
    x = (x * pi) / 180.0;
    double answer = 0.0;

    // Calculate cosine using 10 terms of the Taylor series
    for (int i = 0; i < 10; i++)
    {
        answer += (pow(-1, i)) / (factorial((2 * i))) * (pow(x, (2 * i)));
    }

    // Return zero for values that are extremely close to zero
    if (abs(answer) < zeroThreshold)
        return 0.0;
    else
        return answer;
}

// Calculates tangent by dividing sine by cosine
double tan(double x)
{
    if (cos(x) == 0.0) 
        return 0.0;
    return sin(x) / cos(x);
}

// Calculates secant by taking the reciprocal of cosine
double sec(double x)
{
    if (cos(x) == 0.0) 
        return 0.0;
    return 1.0 / cos(x);
}

// Calculates cosecant by taking the reciprocal of sine
double csc(double x)
{
    if (sin(x) == 0.0) 
        return 0.0;
    return 1.0 / sin(x);
}

// Calculates cotangent by taking the reciprocal of tangent
double cot(double x)
{
    if (tan(x) == 0.0) 
        return 0.0;
    return 1.0 / tan(x);
}

// Calculates the factorial of a given integer
long double factorial(int x)
{
    // The factorial of zero is one
    if (x == 0) return 1;

    // Create a vector to store the numbers used in the factorial calculation
    vector<int> nums;
    long double ans = x;

    // Add numbers from x down to 1 into the vector
    for (int i = 0; i < x; i++)
    {
        nums.push_back(x - i);
    }

    // Multiply all stored numbers to calculate the factorial
    for (int i = 1; i < nums.size(); i++)
    {
        ans *= nums.at(i);
    }

    return ans;
}
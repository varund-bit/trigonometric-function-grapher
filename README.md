# trigonometric-function-grapher
Overview

This project is a C++ program that calculates and plots six different trigonometric functions directly in the terminal. The program allows users to choose between sine, cosine, tangent, secant, cosecant, and cotangent.

The program calculates trigonometric values using Taylor series expansions and displays the resulting functions on a two-dimensional character-based graph.

Features

Supports six trigonometric functions:

Sine (sin)

Cosine (cos)

Tangent (tan)

Secant (sec)

Cosecant (csc)

Cotangent (cot)

Uses Taylor series expansions to calculate sine and cosine.

Calculates tangent, secant, cosecant, and cotangent using sine and cosine.

Uses factorial calculations to evaluate Taylor series terms.

Displays graphs from 0 to 360 degrees.

Automatically adjusts the Y-axis range depending on the selected function.

Identifies undefined values and marks vertical asymptotes.

Displays coordinate axes and degree labels directly in the terminal.

Technologies Used

C++

Standard Template Library (STL)

Vectors

Mathematical functions

Taylor series expansions

How It Works

The program first asks the user to select a trigonometric function. After validating the input, it calculates the function's values at five-degree intervals between 0 and 360 degrees.

Sine and cosine are calculated using Taylor series expansions. The other four functions are calculated using the following relationships:

Tangent: sin(x) / cos(x)

Secant: 1 / cos(x)

Cosecant: 1 / sin(x)

Cotangent: 1 / tan(x)

The calculated values are then mapped onto a two-dimensional character grid. Asterisks (*) represent plotted points, while the graph also includes X and Y axes and labels.

Undefined values are handled separately to identify locations where the functions cannot be calculated.

How to Run

Requirements

A C++ compiler (such as GCC or Clang)

A terminal or command-line environment

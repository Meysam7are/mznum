# MZNum - High-Precision Numerical Library

MZNum is a C++20 library providing high-precision numerical types and operations for scientific computing, mathematical modeling, and applications requiring more precision than standard floating-point types can offer.

## Overview

The primary feature of MZNum is the `qdbl_t` (quad-double) type, which represents a number as an unevaluated sum of four IEEE double-precision values. This provides approximately 62 decimal digits of precision, compared to the 15-17 digits available in standard double-precision.

This implementation is based on the original work by Bailey, Hida, Li, and Thompson on quad-double arithmetic.

## Features

- **Quad-Double Precision**: Approximately 62 decimal digits of precision
- **Comprehensive Operations**: Full set of arithmetic, comparison, and mathematical operations
- **IEEE-754 Compliance**: Proper handling of special values like NaN and infinity
- **SIMD Acceleration**: Optional SIMD (SSE2) support for performance-critical operations
- **C++20 Compatibility**: Designed to leverage modern C++ features
- **Operator Overloading**: Natural syntax for mathematical operations
- **Threshold Comparisons**: Approximate equality comparisons with controllable thresholds

## Components

The library consists of several key files:

- `qdbl_t.h/cpp`: Core quad-double number type implementation
- `qdbl_arithmetic_operators.h`: Arithmetic operations (+, -, *, /, pow, sqrt, etc.)
- `qdbl_comparison_operators.h`: Comparison operations (==, !=, <, >, etc.)
- `qdbl_ieee_functions.h`: IEEE floating-point functions and utilities

## Usage Examples

### Basic Arithmetic
```
#include "mznum/qdbl_t.h"

// Create quad-double values 
qdbl_t a = 1.0;
qdbl_t b = 3.0;
qdbl_t c = 7.0;

// Perform high-precision calculations 
qdbl_t result = (a / b) + (b / c);

// Output result 
std::cout << "Result: " << result << std::endl;
```

### Computing Pi with High Precision
```
#include "mznum/qdbl_t.h" 
#include <iostream>
qdbl_t compute_pi(int terms) 
{

    qdbl_t pi = 0.0; 
    qdbl_t term = 1.0; 
    int sign = 1;
    for (int k = 0; k < terms; k++) {
        pi += sign * (term / (2*k + 1));
        sign = -sign;
    }
    return pi * 4;
}

int main() { 
    qdbl_t pi = compute_pi(1000); 
    stdcout << "Pi ≈ " << pi << stdendl; 
    return 0; 
}
```
## Installation

MZNum is a header-based library with some implementation files. To use it in your project:

1. Clone the repository
2. Add the parent directory to your include path
3. Include the required headers in your source files

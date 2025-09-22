#pragma once
#include <cmath>
#include "qdbl_t.h"

#ifdef QDBL_HEADER_FILE

/**
 * @file qdbl_arithmetic_operators.h
 * @brief Arithmetic operators and mathematical functions for quad-double precision type.
 *
 * This file provides operator overloads and mathematical functions for the quad-double
 * precision floating point type, including basic arithmetic, rounding, and special
 * functions like sqrt and pow.
 */

 //-----------------------------------------------------------------------------
 // Type-checking functions
 //-----------------------------------------------------------------------------

 /**
  * @brief Checks if a quad-double value is NaN.
  *
  * @param a Quad-double value to check.
  * @return true if the value is NaN, false otherwise.
  */
inline bool isnan(qdbl_t const& a) noexcept {
    return a.isnan();
}

/**
 * @brief Checks if a quad-double value is finite.
 *
 * @param a Quad-double value to check.
 * @return true if the value is finite, false otherwise.
 */
inline bool isfinite(qdbl_t const& a) noexcept {
    return a.isfinite();
}

/**
 * @brief Checks if a quad-double value is infinite.
 *
 * @param a Quad-double value to check.
 * @return true if the value is infinite, false otherwise.
 */
inline bool isinf(qdbl_t const& a) noexcept {
    return a.isinf();
}

//-----------------------------------------------------------------------------
// Binary arithmetic operators for quad-double types
//-----------------------------------------------------------------------------

/**
 * @brief Addition operator for two quad-doubles.
 *
 * Adds two quad-double values with full precision.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return Sum as a new quad-double.
 */
inline qdbl_t operator + (qdbl_t const& a, qdbl_t const& b) noexcept {
    return qdbl_t::add(a, b);
}

/**
 * @brief Subtraction operator for two quad-doubles.
 *
 * Subtracts a quad-double from another with full precision.
 * Implemented using addition and negation for code reuse.
 *
 * @param a First quad-double operand (minuend).
 * @param b Second quad-double operand (subtrahend).
 * @return Difference as a new quad-double.
 */
inline qdbl_t operator - (qdbl_t const& a, qdbl_t const& b) noexcept {
    return a + (-b);
}

/**
 * @brief Multiplication operator for two quad-doubles.
 *
 * Multiplies two quad-double values with full precision.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return Product as a new quad-double.
 */
inline qdbl_t operator * (qdbl_t const& a, qdbl_t const& b) noexcept {
    return qdbl_t::prod(a, b);
}

/**
 * @brief Division operator for two quad-doubles.
 *
 * Divides one quad-double by another with full precision.
 *
 * @param a Numerator (quad-double).
 * @param b Denominator (quad-double).
 * @return Quotient as a new quad-double.
 */
inline qdbl_t operator / (qdbl_t const& a, qdbl_t const& b) noexcept {
    return qdbl_t::divide(a, b);
}

//-----------------------------------------------------------------------------
// Binary arithmetic operators with quad-double and standard arithmetic
//-----------------------------------------------------------------------------

/**
 * @brief Addition operator for quad-double and standard arithmetic type.
 *
 * Adds a standard arithmetic value to a quad-double with full precision.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return Sum as a new quad-double.
 */
inline qdbl_t operator + (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    return qdbl_t::add(a, double(b));
}

/**
 * @brief Multiplication operator for quad-double and standard arithmetic type.
 *
 * Multiplies a quad-double by a standard arithmetic value with full precision.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return Product as a new quad-double.
 */
inline qdbl_t operator * (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    return qdbl_t::prod(a, double(b));
}

/**
 * @brief Division operator for quad-double and standard arithmetic type.
 *
 * Divides a quad-double by a standard arithmetic value with full precision.
 *
 * @param a Numerator (quad-double).
 * @param b Denominator (standard arithmetic).
 * @return Quotient as a new quad-double.
 */
inline qdbl_t operator / (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    return qdbl_t::divide(a, double(b));
}

/**
 * @brief Subtraction operator for quad-double and standard arithmetic type.
 *
 * Subtracts a standard arithmetic value from a quad-double.
 * Implemented using addition and negation for code reuse.
 *
 * @param a Quad-double operand (minuend).
 * @param b Standard arithmetic operand (subtrahend).
 * @return Difference as a new quad-double.
 */
inline qdbl_t operator - (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    return a + (-double(b));
}

/**
 * @brief Addition operator for standard arithmetic type and quad-double.
 *
 * Adds a quad-double to a standard arithmetic value with full precision.
 * Delegates to the reverse operation for simplicity.
 *
 * @param a Standard arithmetic operand.
 * @param b Quad-double operand.
 * @return Sum as a new quad-double.
 */
inline qdbl_t operator + (mz::StdArithmetic auto a, qdbl_t const& b) {
    return b + a;
}

/**
 * @brief Subtraction operator for standard arithmetic type and quad-double.
 *
 * Subtracts a quad-double from a standard arithmetic value.
 *
 * @param a Standard arithmetic operand (minuend).
 * @param b Quad-double operand (subtrahend).
 * @return Difference as a new quad-double.
 */
inline qdbl_t operator - (mz::StdArithmetic auto a, qdbl_t const& b) {
    return (-b) + a;
}

/**
 * @brief Multiplication operator for standard arithmetic type and quad-double.
 *
 * Multiplies a standard arithmetic value by a quad-double.
 * Delegates to the reverse operation for simplicity.
 *
 * @param a Standard arithmetic operand.
 * @param b Quad-double operand.
 * @return Product as a new quad-double.
 */
inline qdbl_t operator * (mz::StdArithmetic auto a, qdbl_t const& b) {
    return b * a;
}

/**
 * @brief Division operator for standard arithmetic type and quad-double.
 *
 * Divides a standard arithmetic value by a quad-double.
 *
 * @param a Numerator (standard arithmetic).
 * @param b Denominator (quad-double).
 * @return Quotient as a new quad-double.
 */
inline qdbl_t operator / (mz::StdArithmetic auto a, qdbl_t const& b) {
    return qdbl_t(a) / b;
}

//-----------------------------------------------------------------------------
// Mathematical functions for quad-double type
//-----------------------------------------------------------------------------


/**
 * @brief Multiplies a quad-double by a power of 2.
 *
 * Simple scalar multiplication of each component.
 *
 * @param a Quad-double operand.
 * @param b Power of 2 to multiply by.
 * @return Product as a quad-double.
 */
qdbl_t mul_pwr2(qdbl_t const& a, double b) noexcept;

/**
 * @brief Power function for quad-double raised to integer power.
 *
 * Computes a^n for a quad-double base and integer exponent.
 *
 * @param a Base (quad-double).
 * @param n Exponent (integer).
 * @return Result as a quad-double.
 */
qdbl_t pow(qdbl_t const& a, int n) noexcept;

/**
 * @brief Square function for quad-double.
 *
 * Computes the square of a quad-double value, optimized for this special case.
 *
 * @param a Quad-double operand.
 * @return Square as a quad-double.
 */
qdbl_t sqr(qdbl_t const& a) noexcept;

/**
 * @brief Square root function for quad-double.
 *
 * Computes the square root of a quad-double value.
 *
 * @param a Quad-double operand (must be non-negative).
 * @return Square root as a quad-double.
 */
qdbl_t sqrt(qdbl_t const& a) noexcept;

//-----------------------------------------------------------------------------
// Rounding functions for quad-double type
//-----------------------------------------------------------------------------

/**
 * @brief Nearest integer function for quad-double.
 *
 * Rounds a quad-double to the nearest integer, with ties rounded to even.
 *
 * @param a Quad-double operand.
 * @return Nearest integer as a quad-double.
 */
qdbl_t nint(qdbl_t const& a) noexcept;

/**
 * @brief Integer part function for quad-double.
 *
 * Returns the integer part of a quad-double (truncation toward zero).
 *
 * @param a Quad-double operand.
 * @return Integer part as a quad-double.
 */
qdbl_t aint(qdbl_t const& a) noexcept;

/**
 * @brief Ceiling function for quad-double.
 *
 * Returns the smallest integer greater than or equal to a quad-double.
 *
 * @param a Quad-double operand.
 * @return Ceiling value as a quad-double.
 */
qdbl_t ceil(qdbl_t const& a) noexcept;

/**
 * @brief Floor function for quad-double.
 *
 * Returns the largest integer less than or equal to a quad-double.
 *
 * @param a Quad-double operand.
 * @return Floor value as a quad-double.
 */
qdbl_t floor(qdbl_t const& a) noexcept;

//-----------------------------------------------------------------------------
// Miscellaneous functions for quad-double type
//-----------------------------------------------------------------------------

/**
 * @brief Absolute value function for quad-double.
 *
 * Returns the absolute value of a quad-double.
 *
 * @param a Quad-double operand.
 * @return Absolute value as a quad-double.
 */
inline qdbl_t abs(qdbl_t const& a) noexcept {
    return (a[0] < 0.0) ? -a : a;
}

/**
 * @brief Reciprocal function for quad-double.
 *
 * Returns the reciprocal (1/x) of a quad-double.
 *
 * @param qd Quad-double operand.
 * @return Reciprocal as a quad-double.
 */
inline qdbl_t inv(qdbl_t const& qd) noexcept {
    return 1.0 / qd;
}



#endif /* QDBL_HEADER_FILE */
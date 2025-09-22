#pragma once
#include <limits>
#include <cmath>
#include <float.h>

/**
 * @file qdbl_ieee_functions.h
 * @brief IEEE-style arithmetic primitives for quad-double arithmetic.
 *
 * This header provides low-level, error-free arithmetic operations for double-precision values,
 * which are essential for building high-precision types like quad-double (qdbl_t).
 * The functions here use IEEE floating-point properties to compute both the result and the rounding error,
 * enabling robust summation, multiplication, and renormalization of multi-component floating-point numbers.
 */

#define QDBL_IEEE_OPERATIONS

namespace qd {

    // Special constants for NaN and infinity, used for error signaling and special value handling.
    static const double _d_nan = std::numeric_limits<double>::quiet_NaN();
    static const double _d_inf = std::numeric_limits<double>::infinity();

    /*********** Basic Functions ************/

    /**
     * @brief Error-free addition of two doubles (assumes |a| >= |b|).
     * Computes the sum and the rounding error.
     *
     * @param a First operand (should be larger in magnitude).
     * @param b Second operand.
     * @param err Output: the rounding error of the addition.
     * @return The sum a + b.
     */
    constexpr double ordered_two_add(double a, double b, double& err) noexcept
    {
        double s = a + b;
        // The error is the part of b that was lost due to rounding.
        err = b - (s - a);
        return s;
    }

    /**
     * @brief Error-free subtraction of two doubles (assumes |a| >= |b|).
     * Computes the difference and the rounding error.
     *
     * @param a First operand (should be larger in magnitude).
     * @param b Second operand.
     * @param err Output: the rounding error of the subtraction.
     * @return The difference a - b.
     */
    constexpr double ordered_two_sub(double a, double b, double& err) noexcept
    {
        double s = a - b;
        // The error is the part of b that was lost due to rounding.
        err = (a - s) - b;
        return s;
    }

    /**
     * @brief Error-free addition of two doubles (no magnitude assumption).
     * Computes the sum and the rounding error using the standard IEEE algorithm.
     *
     * @param a First operand.
     * @param b Second operand.
     * @param err Output: the rounding error of the addition.
     * @return The sum a + b.
     */
    constexpr double ieee_two_add(double a, double b, double& err) noexcept
    {
        double s = a + b;
        double bb = s - a;
        // The error is the sum of the rounding errors from both operands.
        err = (a - (s - bb)) + (b - bb);
        return s;
    }

    /**
     * @brief Error-free subtraction of two doubles (no magnitude assumption).
     * Computes the difference and the rounding error using the standard IEEE algorithm.
     *
     * @param a First operand.
     * @param b Second operand.
     * @param err Output: the rounding error of the subtraction.
     * @return The difference a - b.
     */
    constexpr double ieee_two_sub(double a, double b, double& err) noexcept
    {
        double sum{ a - b };
        double rem{ sum - a };
        // The error is the sum of the rounding errors from both operands.
        err = (a - (sum - rem)) - (b + rem);
        return sum;
    }

    /**
     * @brief Error-free addition of three doubles.
     * Computes the sum and the rounding error, updating the input variables.
     *
     * @param a First operand (updated to part of the result).
     * @param b Second operand (updated to part of the result).
     * @param c Third operand (updated to part of the result).
     */
    constexpr void ieee_three_add(double& a, double& b, double& c) noexcept {
        double t1, t2, t3;
        // Add a and b, store error in t2
        t1 = qd::ieee_two_add(a, b, t2);
        // Add c and t1, store error in t3
        a = qd::ieee_two_add(c, t1, t3);
        // Add t2 and t3, store error in c
        b = qd::ieee_two_add(t2, t3, c);
    }

    /**
     * @brief Splits a double into high and low parts for error-free multiplication.
     * This is used in Dekker's algorithm for two-product.
     *
     * @param a Input double.
     * @param hi Output: high part.
     * @param lo Output: low part.
     */
    constexpr void split(double a, double& hi, double& lo) noexcept
    {
        constexpr double const _QD_SPLITTER{ 134217729.0 };   // = 2^27 + 1
        double temp;
        temp = _QD_SPLITTER * a;
        hi = temp - (temp - a);
        lo = a - hi;
    }

    /**
     * @brief Error-free multiplication of two doubles.
     * Computes the product and the rounding error using Dekker's algorithm.
     *
     * @param a First operand.
     * @param b Second operand.
     * @param err Output: the rounding error of the multiplication.
     * @return The product a * b.
     */
    inline constexpr double ieee_two_prod(double a, double b, double& err) noexcept {
        double a_hi, a_lo, b_hi, b_lo;
        double p = a * b;
        split(a, a_hi, a_lo);
        split(b, b_hi, b_lo);
        // The error is the sum of the products of the low parts and the cross terms.
        err = ((a_hi * b_hi - p) + a_hi * b_lo + a_lo * b_hi) + a_lo * b_lo;
        return p;
    }

    /**
     * @brief Error-free squaring of a double.
     * Computes the square and the rounding error using a single split.
     *
     * @param a Input double.
     * @param err Output: the rounding error of the squaring.
     * @return The square a * a.
     */
    inline constexpr double ieee_two_sqr(double a, double& err) noexcept {
        double hi, lo;
        double q = a * a;
        split(a, hi, lo);
        // The error is the sum of the products of the high and low parts.
        err = ((hi * hi - q) + 2.0 * hi * lo) + lo * lo;
        return q;
    }

    /********** Renormalization **********/
    /**
     * @brief Renormalizes four double components to minimize error and maintain precision.
     * Used in quad-double arithmetic to keep the representation canonical.
     *
     * @param c0 First component (most significant).
     * @param c1 Second component.
     * @param c2 Third component.
     * @param c3 Fourth component (least significant).
     */
    inline void ieee_renorm(double& c0, double& c1,
        double& c2, double& c3) noexcept {
        double s0, s1, s2 = 0.0, s3 = 0.0;

        // If the most significant component is not finite, abort renormalization.
        if (!_finite(c0)) return;

        // Step 1: Combine c2 and c3, propagate error to c3.
        s0 = qd::ordered_two_add(c2, c3, c3);
        // Step 2: Combine c1 and s0, propagate error to c2.
        s0 = qd::ordered_two_add(c1, s0, c2);
        // Step 3: Combine c0 and s0, propagate error to c1.
        c0 = qd::ordered_two_add(c0, s0, c1);

        // Further error propagation and normalization.
        s0 = c0;
        s1 = c1;
        if (s1 != 0.0) {
            s1 = qd::ordered_two_add(s1, c2, s2);
            if (s2 != 0.0)
                s2 = qd::ordered_two_add(s2, c3, s3);
            else
                s1 = qd::ordered_two_add(s1, c3, s2);
        }
        else {
            s0 = qd::ordered_two_add(s0, c2, s1);
            if (s1 != 0.0)
                s1 = qd::ordered_two_add(s1, c3, s2);
            else
                s0 = qd::ordered_two_add(s0, c3, s1);
        }

        // Update the components with the normalized values.
        c0 = s0;
        c1 = s1;
        c2 = s2;
        c3 = s3;
    }

    /**
     * @brief Renormalizes five double components to minimize error and maintain precision.
     * Used in quad-double arithmetic for operations that produce an extra term.
     *
     * @param c0 First component (most significant).
     * @param c1 Second component.
     * @param c2 Third component.
     * @param c3 Fourth component.
     * @param c4 Fifth component (least significant).
     */
    inline void ieee_renorm(double& c0, double& c1,
        double& c2, double& c3, double& c4) noexcept {
        double s0, s1, s2 = 0.0, s3 = 0.0;

        // If the most significant component is not finite, abort renormalization.
        if (!_finite(c0)) return;

        // Step 1: Combine c3 and c4, propagate error to c4.
        s0 = qd::ordered_two_add(c3, c4, c4);
        // Step 2: Combine c2 and s0, propagate error to c3.
        s0 = qd::ordered_two_add(c2, s0, c3);
        // Step 3: Combine c1 and s0, propagate error to c2.
        s0 = qd::ordered_two_add(c1, s0, c2);
        // Step 4: Combine c0 and s0, propagate error to c1.
        c0 = qd::ordered_two_add(c0, s0, c1);

        // Further error propagation and normalization.
        s0 = c0;
        s1 = c1;

        s0 = qd::ordered_two_add(c0, c1, s1);
        if (s1 != 0.0) {
            s1 = qd::ordered_two_add(s1, c2, s2);
            if (s2 != 0.0) {
                s2 = qd::ordered_two_add(s2, c3, s3);
                if (s3 != 0.0)
                    s3 += c4;
                else
                    s2 += c4;
            }
            else {
                s1 = qd::ordered_two_add(s1, c3, s2);
                if (s2 != 0.0)
                    s2 = qd::ordered_two_add(s2, c4, s3);
                else
                    s1 = qd::ordered_two_add(s1, c4, s2);
            }
        }
        else {
            s0 = qd::ordered_two_add(s0, c2, s1);
            if (s1 != 0.0) {
                s1 = qd::ordered_two_add(s1, c3, s2);
                if (s2 != 0.0)
                    s2 = qd::ordered_two_add(s2, c4, s3);
                else
                    s1 = qd::ordered_two_add(s1, c4, s2);
            }
            else {
                s0 = qd::ordered_two_add(s0, c3, s1);
                if (s1 != 0.0)
                    s1 = qd::ordered_two_add(s1, c4, s2);
                else
                    s0 = qd::ordered_two_add(s0, c4, s1);
            }
        }

        // Update the components with the normalized values.
        c0 = s0;
        c1 = s1;
        c2 = s2;
        c3 = s3;
    }
}
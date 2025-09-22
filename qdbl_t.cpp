/*
 * src/qdbl_t.cc
 *
 * Contains implementation of non-inlined methods of quad-double (qdbl_t) class.
 */

#include <stdio.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <string>

#include "qdbl_t.h"

 //-----------------------------------------------------------------------------
 // Static constants
 //-----------------------------------------------------------------------------

 /**
  * @brief Maximum representable quad-double value.
  * This value is set such that all four components are near their maximum,
  * providing approximately 62 decimal digits of precision.
  */
qdbl_t const qdbl_t::_max{
    1.79769313486231570815e+308,
    9.97920154767359795037e+291,
    5.53956966280111259858e+275,
    3.07507889307840487279e+259 };

/**
 * @brief Maximum safe quad-double value for arithmetic operations.
 * Slightly smaller than _max to provide a safety margin.
 */
qdbl_t const qdbl_t::_safe_max{
    1.7976931080746007281e+308,
    9.97920154767359795037e+291,
    5.53956966280111259858e+275,
    3.07507889307840487279e+259 };

/**
 * @brief Not-a-number quad-double constant.
 * Each component is set to IEEE NaN.
 */
qdbl_t const qdbl_t::_nan{ qd::_d_nan, qd::_d_nan, qd::_d_nan, qd::_d_nan };

/**
 * @brief Infinity quad-double constant.
 * Each component is set to IEEE infinity.
 */
qdbl_t const qdbl_t::_inf{ qd::_d_inf, qd::_d_inf, qd::_d_inf, qd::_d_inf };

//-----------------------------------------------------------------------------
// Helper functions
//-----------------------------------------------------------------------------

/**
 * @brief Adds a quad-double and a double-double.
 *
 * Helper function for adding a quad-double value to a pair of doubles
 * representing a double-double precision value.
 *
 * @param a Quad-double operand.
 * @param b_hi High part of double-double.
 * @param b_lo Low part of double-double.
 * @return Sum as a quad-double.
 */
static qdbl_t add(qdbl_t const& a, double b_hi, double b_lo) noexcept {

    double s0, s1, s2, s3;
    double t0, t1;

    // Add high parts with error tracking
    s0 = qd::ieee_two_add(a[0], b_hi, t0);

    // Add low parts with error tracking
    s1 = qd::ieee_two_add(a[1], b_lo, t1);

    // Accumulate first error term
    s1 = qd::ieee_two_add(s1, t0, t0);

    // Prepare for three-sum
    s2 = a[2];

    // Propagate error terms
    qd::ieee_three_add(s2, t0, t1);

    // Add error to third component
    s3 = qd::ieee_two_add(t0, a[3], t0);

    // Combine remaining error
    t0 += t1;

    // Renormalize to ensure proper representation
    qd::ieee_renorm(s0, s1, s2, s3, t0);

    return qdbl_t(s0, s1, s2, s3);
}

/**
 * @brief Specialized three-term accumulation.
 *
 * Adds a value c to the double-double pair (a,b). If the result fits in two doubles,
 * the sum is stored in (a,b) and 0 is returned. Otherwise, a+b is stored and the
 * third component is returned.
 *
 * @param a High part of double-double (modified).
 * @param b Low part of double-double (modified).
 * @param c Value to add.
 * @return Extra overflow term, or 0 if no overflow.
 */
static double quick_three_accum(double& a, double& b, double c) noexcept {
    double s;

    // Add c to b, storing error in b
    s = qd::ieee_two_add(b, c, b);

    // Add result to a, storing error in a
    s = qd::ieee_two_add(a, s, a);

    // If both a and b are non-zero, we have overflow
    if (a != 0.0 && b != 0.0)
        return s;

    // No overflow but need to reorganize
    if (b == 0.0) {
        b = a;
        a = s;
    }
    else {
        a = s;
    }

    return 0.0;
}

//-----------------------------------------------------------------------------
// Arithmetic operations
//-----------------------------------------------------------------------------

/**
 * @brief Addition of a quad-double and a double.
 *
 * Adds a double value to a quad-double with full precision.
 *
 * @param a Quad-double operand.
 * @param d Double operand.
 * @return Sum as a quad-double.
 */
qdbl_t qdbl_t::add(qdbl_t const& a, double const& d) noexcept {


    // Special case: d is zero
    if (d == 0.0) return a;

    // Special case: first component is zero
    if (a[0] == 0.0) return qdbl_t(d, 0.0, 0.0, 0.0);

    // Special case: d is much smaller than a[0]
    if (std::abs(d) < 1e-200 * std::abs(a[0])) return a;

    // Special case: a[0] is much smaller than d
    if (std::abs(a[0]) < 1e-200 * std::abs(d)) {
        return qdbl_t(d, a[0], a[1], a[2]);
    }


    // General case
    double c0, c1, c2, c3, e;
    c0 = qd::ieee_two_add(a[0], d, e);

    // Early return if no error to propagate
    if (e == 0.0) {
		c1 = a[1];
		c2 = a[2];
		c3 = a[3];
		qd::ieee_renorm(c0, c1, c2, c3);
        return qdbl_t(c0, c1, c2, c3);
    }

    c1 = qd::ieee_two_add(a[1], e, e);

    // Early return if no more error to propagate
    if (e == 0.0) {
		c2 = a[2];
		c3 = a[3];
		qd::ieee_renorm(c0, c1, c2, c3);
		return  qdbl_t(c0, c1, c2, c3);
	}

    c2 = qd::ieee_two_add(a[2], e, e);

    // Early return if no more error to propagate
    if (e == 0.0) {
        c3 = a[3];
		qd::ieee_renorm(c0, c1, c2, c3);
		return qdbl_t(c0, c1, c2, c3);
    }

    c3 = qd::ieee_two_add(a[3], e, e);

    qd::ieee_renorm(c0, c1, c2, c3, e);

    return qdbl_t(c0, c1, c2, c3);
/*
*/



    // Add d to first component, track error
    c0 = qd::ieee_two_add(a[0], d, e);

    // Propagate error through the components
    c1 = qd::ieee_two_add(a[1], e, e);
    c2 = qd::ieee_two_add(a[2], e, e);
    c3 = qd::ieee_two_add(a[3], e, e);

    // Normalize result (shift significant bits between components)
    qd::ieee_renorm(c0, c1, c2, c3, e);

    return qdbl_t(c0, c1, c2, c3);
}

/**
 * @brief Addition of two quad-doubles.
 *
 * Carefully adds two quad-double values using a sophisticated
 * algorithm that maintains precision.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return Sum as a quad-double.
 */
qdbl_t qdbl_t::add(qdbl_t const& a, qdbl_t const& b) noexcept {

    // Fast path for common case when |a| >> |b| or |b| >> |a|
    if (std::abs(a[0]) > 1e40 * std::abs(b[0])) {
        // Simply add b to the lowest component of a
        qdbl_t result = a;
        double sum = result[3] + b[0];
        qd::ieee_renorm(result[0], result[1], result[2], sum);
        return result;
    }
    if (std::abs(b[0]) > 1e40 * std::abs(a[0])) {
        // Simply add a to the lowest component of b
        qdbl_t result = b;
        double sum = result[3] + a[0];
        qd::ieee_renorm(result[0], result[1], result[2], sum);
        return result;
    }


    int i, j, k;
    double s, t;
    double u, v;   /* double-length accumulator */
    qdbl_t result{ 0.0, 0.0, 0.0, 0.0 };
    auto& x = result.x;

    // Initialize indices
    i = j = k = 0;

    // Start with larger magnitude component
    if (std::abs(a[i]) > std::abs(b[j]))
        u = a[i++];
    else
        u = b[j++];

    // Add second largest component
    if (std::abs(a[i]) > std::abs(b[j]))
        v = a[i++];
    else
        v = b[j++];

    // Combine first two components with error tracking
    u = qd::ordered_two_add(u, v, v);

    // Process remaining components in order of magnitude
    while (k < 4) {
        // If we've processed all components, store accumulated values
        if (i >= 4 && j >= 4) {
            x[k] = u;
            if (k < 3)
                x[++k] = v;
            break;
        }

        // Get next component from appropriate operand
        if (i >= 4)
            t = b[j++];
        else if (j >= 4)
            t = a[i++];
        else if (std::abs(a[i]) > std::abs(b[j])) {
            t = a[i++];
        }
        else
            t = b[j++];

        // Accumulate next component
        s = quick_three_accum(u, v, t);

        // If we have overflow, store it
        if (s != 0.0) {
            x[k++] = s;
        }
    }

    // Add any remaining components to the last component
    for (k = i; k < 4; k++)
        x[3] += a[k];
    for (k = j; k < 4; k++)
        x[3] += b[k];

    // Renormalize to ensure proper representation
    qd::ieee_renorm(x[0], x[1], x[2], x[3]);

    return result;
}

/**
 * @brief Multiplication of a quad-double by a double.
 *
 * Carefully multiplies each component by the scalar and tracks all error terms.
 *
 * @param a Quad-double operand.
 * @param d Double operand.
 * @return Product as a quad-double.
 */
qdbl_t qdbl_t::prod(qdbl_t const& a, double const& d) noexcept {
    double p0, p1, p2, p3;    // Products of a components with d
    double q0, q1, q2;        // Error terms from two_prod
    double s0, s1, s2, s3, s4; // Accumulated sum components

    // Multiply each component by d, tracking errors
    p0 = qd::ieee_two_prod(a[0], d, q0);
    p1 = qd::ieee_two_prod(a[1], d, q1);
    p2 = qd::ieee_two_prod(a[2], d, q2);
    p3 = a[3] * d;

    // Start accumulation
    s0 = p0;

    // Add first error term to p1, tracking new error
    s1 = qd::ieee_two_add(q0, p1, s2);

    // Propagate errors through remaining terms
    qd::ieee_three_add(s2, q1, p2);

    // Compute sum of remaining terms
    {
        p0 = qd::ieee_two_add(q1, q2, p1);
        q1 = qd::ieee_two_add(p3, p0, p2);
        q2 = p1 + p2;
    }

    s3 = q1;
    s4 = q2 + p2;

    // Normalize result
    qd::ieee_renorm(s0, s1, s2, s3, s4);

    return qdbl_t(s0, s1, s2, s3);
}

/**
 * @brief Multiplication of two quad-doubles.
 *
 * Implements full quad-double multiplication by computing all cross products
 * between components and carefully propagating errors.
 *
 * Algorithm complexity is O(n²) where n is the number of components (4).
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return Product as a quad-double.
 */
qdbl_t qdbl_t::prod(qdbl_t const& a, qdbl_t const& b) noexcept {
    double p00, p01, p10, p02, p11, p20;  // Main cross products
    double q0, q1, q2, q3, q4, q5;        // Error terms
    double p6, p7, p8, p9;                // Additional cross products
    double q6, q7, q8, q9;                // Error terms
    double r0, r1;                        // Temporary storage
    double t0, t1;                        // More temporary storage
    double s0, s1, s2;                    // Accumulation components

    // Compute main cross products with error tracking
    p00 = qd::ieee_two_prod(a[0], b[0], q0);    // a0*b0
    p01 = qd::ieee_two_prod(a[0], b[1], q1);    // a0*b1
    p10 = qd::ieee_two_prod(a[1], b[0], q2);    // a1*b0
    p02 = qd::ieee_two_prod(a[0], b[2], q3);    // a0*b2
    p11 = qd::ieee_two_prod(a[1], b[1], q4);    // a1*b1
    p20 = qd::ieee_two_prod(a[2], b[0], q5);    // a2*b0

    /* Start Accumulation */
    // Combine p01, p10, q0 terms (second order terms)
    qd::ieee_three_add(p01, p10, q0);

    /* Six-Three Sum of p10, q1, q2, p02, p11, p20 (third order terms) */
    qd::ieee_three_add(p10, q1, q2);
    qd::ieee_three_add(p02, p11, p20);

    /* Compute (s0, s1, s2) = (p10, q1, q2) + (p02, p11, p20) */
    s0 = qd::ieee_two_add(p10, p02, t0);
    s1 = qd::ieee_two_add(q1, p11, t1);
    s2 = q2 + p20;
    s1 = qd::ieee_two_add(s1, t0, t0);
    s2 += (t0 + t1);

    /* Compute O(eps^3) order terms */
    p6 = qd::ieee_two_prod(a[0], b[3], q6);    // a0*b3
    p7 = qd::ieee_two_prod(a[1], b[2], q7);    // a1*b2
    p8 = qd::ieee_two_prod(a[2], b[1], q8);    // a2*b1
    p9 = qd::ieee_two_prod(a[3], b[0], q9);    // a3*b0

    /* Nine-Two-Sum of q0, s1, q3, q4, q5, p6, p7, p8, p9 */
    q0 = qd::ieee_two_add(q0, q3, q3);
    q4 = qd::ieee_two_add(q4, q5, q5);
    p6 = qd::ieee_two_add(p6, p7, p7);
    p8 = qd::ieee_two_add(p8, p9, p9);

    /* Compute (t0, t1) = (q0, q3) + (q4, q5) */
    t0 = qd::ieee_two_add(q0, q4, t1);
    t1 += (q3 + q5);

    /* Compute (r0, r1) = (p6, p7) + (p8, p9) */
    r0 = qd::ieee_two_add(p6, p8, r1);
    r1 += (p7 + p9);

    /* Compute (q3, q4) = (t0, t1) + (r0, r1) */
    q3 = qd::ieee_two_add(t0, r0, q4);
    q4 += (t1 + r1);

    /* Compute (t0, t1) = (q3, q4) + s1 */
    t0 = qd::ieee_two_add(q3, s1, t1);
    t1 += q4;

    /* O(eps^4) terms - compute remaining cross products */
    t1 += a[1] * b[3] + a[2] * b[2] + a[3] * b[1] + q6 + q7 + q8 + q9 + s2;

    // Normalize the result
    qd::ieee_renorm(p00, p01, s0, t0, t1);

    return qdbl_t(p00, p01, s0, t0);
}

/**
 * @brief Squaring of a quad-double.
 *
 * Specialized algorithm for squaring a quad-double value,
 * more efficient than general multiplication.
 *
 * Mathematical expansion:
 *   (x0 + x1 + x2 + x3)² =
 *     x0² + 2x0x1 + (2x0x2 + x1²) + (2x0x3 + 2x1x2)
 *
 * @param a Quad-double operand.
 * @return Square as a quad-double.
 */
qdbl_t sqr(qdbl_t const& a) noexcept {
    double p0, p1, p2, p3, p4, p5;
    double q0, q1, q2, q3;
    double s0, s1;
    double t0, t1;

    // p0 = x0² + error
    p0 = qd::ieee_two_sqr(a[0], q0);

    // p1 = 2x0x1 + error
    p1 = qd::ieee_two_prod(2.0 * a[0], a[1], q1);

    // p2 = 2x0x2 + error
    p2 = qd::ieee_two_prod(2.0 * a[0], a[2], q2);

    // p3 = x1² + error
    p3 = qd::ieee_two_sqr(a[1], q3);

    // Add q0 to p1, with error tracking
    p1 = qd::ieee_two_add(q0, p1, q0);

    // Add q0 to q1, with error tracking
    q0 = qd::ieee_two_add(q0, q1, q1);

    // Add p2 to p3, with error tracking
    p2 = qd::ieee_two_add(p2, p3, p3);

    // Compute s0 = q0 + p2, with error t0
    s0 = qd::ieee_two_add(q0, p2, t0);

    // Compute s1 = q1 + p3, with error t1
    s1 = qd::ieee_two_add(q1, p3, t1);

    // Add t0 to s1, tracking error
    s1 = qd::ieee_two_add(s1, t0, t0);

    // Combine remaining errors
    t0 += t1;

    // Further refinement, ordered to minimize error
    s1 = qd::ordered_two_add(s1, t0, t0);
    p2 = qd::ordered_two_add(s0, s1, t1);
    p3 = qd::ordered_two_add(t1, t0, q0);

    // Compute remaining cross-products
    p4 = 2.0 * a[0] * a[3];  // 2x0x3
    p5 = 2.0 * a[1] * a[2];  // 2x1x2

    // Sum remaining terms
    p4 = qd::ieee_two_add(p4, p5, p5);
    q2 = qd::ieee_two_add(q2, q3, q3);
    t0 = qd::ieee_two_add(p4, q2, t1);
    t1 = t1 + p5 + q3;

    // Final accumulation
    p3 = qd::ieee_two_add(p3, t0, p4);
    p4 = p4 + q0 + t1;

    // Normalize the result
    qd::ieee_renorm(p0, p1, p2, p3, p4);

    return qdbl_t(p0, p1, p2, p3);
}

/**
 * @brief Division of a quad-double by a double.
 *
 * Implements division using an iterative algorithm with error correction.
 *
 * @param a Numerator (quad-double).
 * @param d Denominator (double).
 * @return Quotient as a quad-double.
 */
qdbl_t qdbl_t::divide(qdbl_t const& a, double const& d) noexcept {
    double t0, t1;
    double q0, q1, q2, q3;
    qdbl_t r{ a };  // Copy of numerator, will hold remainders

    /**
     * @brief Helper function to subtract a double-double from the remainder.
     *
     * @param b_hi High part of double-double to subtract.
     * @param b_lo Low part of double-double to subtract.
     */
    auto sub2 = [&](double b_hi, double b_lo) noexcept -> void {
        // Subtract from first component
        r[0] = qd::ieee_two_add(r[0], -b_hi, t0);

        // Subtract from second component
        r[1] = qd::ieee_two_add(r[1], -b_lo, t1);

        // Add error from first subtraction
        r[1] = qd::ieee_two_add(r[1], t0, t0);

        // Propagate errors to third component
        qd::ieee_three_add(r[2], t0, t1);

        // Add final error to fourth component
        r[3] = qd::ieee_two_add(t0, r[3], t0);
        };

    // First approximation of quotient
    q0 = r[0] / d;

    // Compute remainder after first approximation
    t0 = qd::ieee_two_prod(q0, d, t1);
    sub2(t0, t1);

    // First correction to quotient using remainder
    q1 = r[0] / d;
    t0 = qd::ieee_two_prod(q1, d, t1);
    sub2(t0, t1);

    // Second correction to quotient
    q2 = r[0] / d;
    t0 = qd::ieee_two_prod(q2, d, t1);
    sub2(t0, t1);

    // Final correction to quotient
    q3 = r[0] / d;

    // Normalize the result
    qd::ieee_renorm(q0, q1, q2, q3);

    return qdbl_t(q0, q1, q2, q3);
}

/**
 * @brief Division of two quad-doubles.
 *
 * Implements division using Newton-Raphson iteration for the reciprocal
 * followed by multiplication.
 *
 * @param a Numerator (quad-double).
 * @param b Denominator (quad-double).
 * @return Quotient as a quad-double.
 */
qdbl_t qdbl_t::divide(qdbl_t const& a, qdbl_t const& b) noexcept {
    double q0, q1, q2, q3;
    qdbl_t r;

    // First approximation: a0/b0
    q0 = a[0] / b[0];

    // Compute first remainder: a - q0*b
    r = a - (b * q0);

    // First correction: r0/b0
    q1 = r[0] / b[0];
    r -= (b * q1);

    // Second correction: r0/b0
    q2 = r[0] / b[0];
    r -= (b * q2);

    // Third correction: r0/b0
    q3 = r[0] / b[0];
    r -= (b * q3);

    // Fourth correction (used for renormalization)
    double q4 = r[0] / b[0];

    // Normalize the result
    qd::ieee_renorm(q0, q1, q2, q3, q4);

    return qdbl_t(q0, q1, q2, q3);
}

/**
 * @brief Multiplies a quad-double by a power of 2.
 *
 * Simple scalar multiplication of each component.
 *
 * @param a Quad-double operand.
 * @param b Power of 2 to multiply by.
 * @return Product as a quad-double.
 */
qdbl_t mul_pwr2(qdbl_t const& a, double b) noexcept {
#ifdef __SSE2__
    // Use SSE2 for vectorized multiplication
    __m128d v1 = _mm_set_pd(a[1], a[0]);
    __m128d v2 = _mm_set_pd(a[3], a[2]);
    __m128d scale = _mm_set1_pd(b);

    v1 = _mm_mul_pd(v1, scale);
    v2 = _mm_mul_pd(v2, scale);

    return qdbl_t(_mm_cvtsd_f64(_mm_shuffle_pd(v1, v1, 0)),
        _mm_cvtsd_f64(_mm_shuffle_pd(v1, v1, 1)),
        _mm_cvtsd_f64(_mm_shuffle_pd(v2, v2, 0)),
        _mm_cvtsd_f64(_mm_shuffle_pd(v2, v2, 1)));
#else
    // Fallback to scalar multiplication
    return qdbl_t(a[0] * b, a[1] * b, a[2] * b, a[3] * b);
#endif
}


/**
 * @brief Power function for quad-double raised to integer power.
 *
 * Uses binary exponentiation algorithm for efficiency.
 *
 * @param a Base (quad-double).
 * @param n Exponent (integer).
 * @return a^n as a quad-double.
 */
qdbl_t pow(qdbl_t const& a, int n) noexcept {

    // Special cases
    if (n == 0) return 1.0;
    if (n == 1) return a;
    if (n == -1) return 1.0 / a;
    if (a.is_zero()) return 0.0;
    if (a.is_one()) return a;

    // Handle negative exponents by computing 1/a^|n|
    bool invert = (n < 0);
    int N = std::abs(n);


    qdbl_t r = a;   /* odd-case multiplier */
    qdbl_t s = 1.0;  /* current answer */
    
    while (N > 0) {
        if (N & 1) s *= r;  // Bitwise check for odd number
        N >>= 1;  // Divide by 2
        if (N > 0) r = sqr(r);
    }

    return invert ? (1.0 / s) : s;
}

/**
 * @brief Power operator implementation.
 *
 * @param n Exponent (integer).
 * @return this^n as a quad-double.
 */
qdbl_t qdbl_t::operator^(int n) const noexcept {
    return pow(*this, n);
}

//-----------------------------------------------------------------------------
// Rounding functions
//-----------------------------------------------------------------------------

/**
 * @brief Returns the nearest integer to a quad-double.
 *
 * Rounds to nearest integer, with ties rounded to even.
 *
 * @param a Input quad-double.
 * @return Nearest integer as a quad-double.
 */
qdbl_t nint(qdbl_t const& a) noexcept {
    double x0, x1, x2, x3;

    // Start with nearest integer of first component
    x0 = nint(a[0]);
    x1 = x2 = x3 = 0.0;

    if (x0 == a[0]) {
        /* First component is already an integer */
        x1 = nint(a[1]);

        if (x1 == a[1]) {
            /* Second component is already an integer */
            x2 = nint(a[2]);

            if (x2 == a[2]) {
                /* Third component is already an integer */
                x3 = nint(a[3]);
            }
            else {
                /* Handle tie case for third component */
                if (std::abs(x2 - a[2]) == 0.5 && a[3] < 0.0) {
                    x2 -= 1.0;  // Round toward negative infinity
                }
            }
        }
        else {
            /* Handle tie case for second component */
            if (std::abs(x1 - a[1]) == 0.5 && a[2] < 0.0) {
                x1 -= 1.0;  // Round toward negative infinity
            }
        }
    }
    else {
        /* Handle tie case for first component */
        if (std::abs(x0 - a[0]) == 0.5 && a[1] < 0.0) {
            x0 -= 1.0;  // Round toward negative infinity
        }
    }

    // Normalize the result
    qd::ieee_renorm(x0, x1, x2, x3);

    return qdbl_t(x0, x1, x2, x3);
}

/**
 * @brief Returns the largest integer less than or equal to a quad-double.
 *
 * @param a Input quad-double.
 * @return Floor value as a quad-double.
 */
qdbl_t floor(qdbl_t const& a) noexcept {
    double x0, x1, x2, x3;

    x1 = x2 = x3 = 0.0;
    // Find floor of first component
    x0 = std::floor(a[0]);

    if (x0 == a[0]) {
        // First component is already an integer
        x1 = std::floor(a[1]);

        if (x1 == a[1]) {
            // Second component is already an integer
            x2 = std::floor(a[2]);

            if (x2 == a[2]) {
                // Third component is already an integer
                x3 = std::floor(a[3]);
            }
        }

        // Normalize the result
        qd::ieee_renorm(x0, x1, x2, x3);
        return qdbl_t(x0, x1, x2, x3);
    }

    // Simple case: first component is not an integer
    return qdbl_t(x0, x1, x2, x3);
}

/**
 * @brief Returns the smallest integer greater than or equal to a quad-double.
 *
 * @param a Input quad-double.
 * @return Ceiling value as a quad-double.
 */
qdbl_t ceil(qdbl_t const& a) noexcept {
    double x0, x1, x2, x3;
    x1 = x2 = x3 = 0.0;

    // Find ceiling of first component
    x0 = std::ceil(a[0]);

    if (x0 == a[0]) {
        // First component is already an integer
        x1 = std::ceil(a[1]);

        if (x1 == a[1]) {
            // Second component is already an integer
            x2 = std::ceil(a[2]);

            if (x2 == a[2]) {
                // Third component is already an integer
                x3 = std::ceil(a[3]);
            }
        }

        // Normalize the result
        qd::ieee_renorm(x0, x1, x2, x3);
        return qdbl_t(x0, x1, x2, x3);
    }

    // Simple case: first component is not an integer
    return qdbl_t(x0, x1, x2, x3);
}

/**
 * @brief Returns the integer part of a quad-double.
 *
 * Truncates toward zero.
 *
 * @param a Input quad-double.
 * @return Integer part as a quad-double.
 */
qdbl_t aint(qdbl_t const& a) noexcept {
    return (a[0] >= 0) ? floor(a) : ceil(a);
}

//-----------------------------------------------------------------------------
// Square root and related functions
//-----------------------------------------------------------------------------

/**
 * @brief Square root of a quad-double.
 *
 * Uses Newton-Raphson iteration to compute 1/sqrt(a),
 * then multiplies by a to get sqrt(a).
 *
 * @param a Input quad-double (must be non-negative).
 * @return Square root as a quad-double.
 */
qdbl_t sqrt(qdbl_t const& a) noexcept {
    /*
       The following Newton iteration:

         x' = x + (1 - a * x^2) * x / 2;

       converges to 1/sqrt(a), starting with the
       double precision approximation to 1/sqrt(a).
       Newton's iteration more or less doubles the
       number of correct digits, we only need to perform it
       three times for quad-double precision.
    */

    if (a.is_zero()) return 0.0;
    if (a.is_one()) return 1.0;
    if (a.is_negative()) {
        printf("(qdbl_t::sqrt): Negative argument.");
        return qdbl_t::_nan;
    }

    // Start with double precision approximation
    double a0 = a[0];
    qdbl_t r = (1.0 / std::sqrt(a0));
    qdbl_t h = mul_pwr2(a, 0.5);

    // Track previous iteration for convergence check
    qdbl_t prev_r;

    // First Newton iteration
    r += ((0.5 - h * sqr(r)) * r);

    // Second iteration with convergence check
    prev_r = r;
    r += ((0.5 - h * sqr(r)) * r);

    // Check if we've already converged
    if ((r - prev_r).ax_zero(1e-60)) {
        return r * a;
    }

    // Final iteration
    r += ((0.5 - h * sqr(r)) * r);

    return r * a;
}

//-----------------------------------------------------------------------------
// Comparison functions
//-----------------------------------------------------------------------------

/**
 * @brief Approximate comparison with another quad-double.
 *
 * Compares two quad-doubles with a threshold to handle
 * floating-point imprecision.
 *
 * @param rhs Other quad-double to compare with.
 * @param threshold Tolerance for comparison (default: 1e-55).
 * @return -1 if this < rhs, 1 if this > rhs, 0 if approximately equal.
 */
int qdbl_t::ax_cmp(qdbl_t const& rhs, double threshold) const noexcept {

    // First compare most significant components
    double diff = x[0] - rhs.x[0];
    if (diff < -threshold) return -1;
    if (diff > threshold) return +1;

    // Compare second components
    diff = x[1] - rhs.x[1];
    if (diff < -threshold) return -1;
    if (diff > threshold) return +1;

    // Compare third components
    diff = x[2] - rhs.x[2];
    if (diff < -threshold) return -1;
    if (diff > threshold) return +1;

    // Compare fourth components
    diff = x[3] - rhs.x[3];
    if (diff < -threshold) return -1;
    if (diff > threshold) return +1;

    return 0;
}

/**
 * @brief L1-normalized comparison with another quad-double.
 *
 * Normalizes the difference by the sum of absolute values,
 * useful for comparing values of widely different magnitudes.
 *
 * @param rhs Other quad-double to compare with.
 * @param threshold Tolerance for comparison (default: 1e-55).
 * @return -1 if this < rhs, 1 if this > rhs, 0 if approximately equal.
 */
int qdbl_t::ax_cmpL1(qdbl_t const& rhs, double threshold) const noexcept {
    // Compute L1 norm of inputs
    double L1sum = std::abs(x[0]) + std::abs(rhs.x[0]);

    // If both are very small, use regular comparison
    if (L1sum < 1.0) return ax_cmp(rhs);

    // Normalize the difference by L1 sum
    double L1diff = (x[0] - rhs.x[0]) / L1sum;
    int sign = L1diff < -threshold ? -1 : threshold < L1diff ? +1 : 0;

    // If they're close, do a full comparison
    if (!sign) {
        L1diff = (*this - rhs)[0] / L1sum;
        sign = L1diff < -threshold ? -1 : threshold < L1diff ? +1 : 0;
    }

    return sign;
}

//-----------------------------------------------------------------------------
// I/O functions
//-----------------------------------------------------------------------------

/**
 * @brief Output operator for quad-double.
 *
 * Currently only outputs the most significant component.
 *
 * @param os Output stream.
 * @param qd Quad-double to output.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& os, qdbl_t const& qd) {
    return os << qd[0];
    // For full precision, could use:
    // bool showpos = (os.flags() & ios_base::showpos) != 0;
    // bool uppercase = (os.flags() & ios_base::uppercase) != 0;
    // return os << qd.to_string(int(os.precision()), int(os.width()), os.flags(), showpos, uppercase, os.fill());
}
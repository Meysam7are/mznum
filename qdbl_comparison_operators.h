#ifdef QDBL_HEADER_FILE
#pragma once

/**
 * @file qdbl_comparison_operators.h
 * @brief Comparison operators and utilities for quad-double precision type.
 *
 * This file provides comparison operators, min/max functions, and specialized
 * comparison utilities for the quad-double precision floating point type.
 * All comparisons consider the full precision of quad-double values.
 */

 //-----------------------------------------------------------------------------
 // Comparison operators between quad-double and standard arithmetic types
 //-----------------------------------------------------------------------------

 /**
  * @brief Less-than operator for quad-double and standard arithmetic types.
  *
  * Compares a quad-double with a standard arithmetic type by first checking
  * the most significant component, then the second component if needed.
  *
  * @param a Quad-double operand.
  * @param b Standard arithmetic operand.
  * @return true if a < b, false otherwise.
  */
constexpr bool operator < (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a < b if a[0] < b, or if a[0] = b and a[1] < 0
    return (a[0] < b || (a[0] == b && a[1] < 0.0));
}

/**
 * @brief Greater-than operator for quad-double and standard arithmetic types.
 *
 * Compares a quad-double with a standard arithmetic type by first checking
 * the most significant component, then the second component if needed.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return true if a > b, false otherwise.
 */
constexpr bool operator > (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a > b if a[0] > b, or if a[0] = b and a[1] > 0
    return (a[0] > b || (a[0] == b && a[1] > 0.0));
}

/**
 * @brief Less-than-or-equal operator for quad-double and standard arithmetic types.
 *
 * Compares a quad-double with a standard arithmetic type by first checking
 * the most significant component, then the second component if needed.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return true if a <= b, false otherwise.
 */
constexpr bool operator <= (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a <= b if a[0] < b, or if a[0] = b and a[1] <= 0
    return (a[0] < b || (a[0] == b && a[1] <= 0.0));
}

/**
 * @brief Greater-than-or-equal operator for quad-double and standard arithmetic types.
 *
 * Compares a quad-double with a standard arithmetic type by first checking
 * the most significant component, then the second component if needed.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return true if a >= b, false otherwise.
 */
constexpr bool operator >= (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a >= b if a[0] > b, or if a[0] = b and a[1] >= 0
    return (a[0] > b || (a[0] == b && a[1] >= 0.0));
}

/**
 * @brief Equality operator for quad-double and standard arithmetic types.
 *
 * A quad-double equals a standard arithmetic type if its first component
 * equals the value and all other components are zero.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return true if a == b, false otherwise.
 */
constexpr bool operator == (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a == b if a[0] = b and a[1] = 0 (which implies a[2] = a[3] = 0)
    return (a[0] == b && a[1] == 0.0);
}

/**
 * @brief Inequality operator for quad-double and standard arithmetic types.
 *
 * A quad-double does not equal a standard arithmetic type if its first component
 * differs from the value or any other component is non-zero.
 *
 * @param a Quad-double operand.
 * @param b Standard arithmetic operand.
 * @return true if a != b, false otherwise.
 */
constexpr bool operator != (qdbl_t const& a, mz::StdArithmetic auto b) noexcept {
    // a != b if a[0] != b or a[1] != 0
    return (a[0] != b || a[1] != 0.0);
}

//-----------------------------------------------------------------------------
// Comparison operators between standard arithmetic types and quad-double
//-----------------------------------------------------------------------------

/**
 * @brief Greater-than operator between standard arithmetic and quad-double.
 *
 * Implements b > a by reusing the logic for a < b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b > a, false otherwise.
 */
constexpr bool operator > (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b > a is equivalent to a < b
    return (a[0] < b || (a[0] == b && a[1] < 0.0));
}

/**
 * @brief Less-than operator between standard arithmetic and quad-double.
 *
 * Implements b < a by reusing the logic for a > b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b < a, false otherwise.
 */
constexpr bool operator < (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b < a is equivalent to a > b
    return (a[0] > b || (a[0] == b && a[1] > 0.0));
}

/**
 * @brief Greater-than-or-equal operator between standard arithmetic and quad-double.
 *
 * Implements b >= a by reusing the logic for a <= b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b >= a, false otherwise.
 */
constexpr bool operator >= (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b >= a is equivalent to a <= b
    return (a[0] < b || (a[0] == b && a[1] <= 0.0));
}

/**
 * @brief Less-than-or-equal operator between standard arithmetic and quad-double.
 *
 * Implements b <= a by reusing the logic for a >= b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b <= a, false otherwise.
 */
constexpr bool operator <= (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b <= a is equivalent to a >= b
    return (a[0] > b || (a[0] == b && a[1] >= 0.0));
}

/**
 * @brief Equality operator between standard arithmetic and quad-double.
 *
 * Implements b == a by reusing the logic for a == b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b == a, false otherwise.
 */
constexpr bool operator == (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b == a is equivalent to a == b
    return (a[0] == b && a[1] == 0.0);
}

/**
 * @brief Inequality operator between standard arithmetic and quad-double.
 *
 * Implements b != a by reusing the logic for a != b.
 *
 * @param b Standard arithmetic operand.
 * @param a Quad-double operand.
 * @return true if b != a, false otherwise.
 */
constexpr bool operator != (mz::StdArithmetic auto b, qdbl_t const& a) noexcept {
    // b != a is equivalent to a != b
    return (a[0] != b || a[1] != 0.0);
}

//-----------------------------------------------------------------------------
// Comparison operators between two quad-doubles
//-----------------------------------------------------------------------------

/**
 * @brief Equality operator between two quad-doubles.
 *
 * Two quad-doubles are equal if all four components are equal.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a == b, false otherwise.
 */
constexpr bool operator==(qdbl_t const& a, qdbl_t const& b) noexcept {
    return (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3]);
}

/**
 * @brief Inequality operator between two quad-doubles.
 *
 * Two quad-doubles are not equal if any of their components differ.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a != b, false otherwise.
 */
constexpr bool operator!=(qdbl_t const& a, qdbl_t const& b) noexcept {
    return (a[0] != b[0] || a[1] != b[1] || a[2] != b[2] || a[3] != b[3]);
}

/**
 * @brief Less-than operator between two quad-doubles.
 *
 * Performs lexicographical comparison of all components.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a < b, false otherwise.
 */
constexpr bool operator<(qdbl_t const& a, qdbl_t const& b) noexcept {
    // Lexicographical comparison of all components
    return (a[0] < b[0]
        || (a[0] == b[0] && (a[1] < b[1]
            || (a[1] == b[1] && (a[2] < b[2]
                || (a[2] == b[2] && a[3] < b[3]))))));
}

/**
 * @brief Greater-than operator between two quad-doubles.
 *
 * Performs lexicographical comparison of all components.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a > b, false otherwise.
 */
constexpr bool operator>(qdbl_t const& a, qdbl_t const& b) noexcept {
    // Lexicographical comparison of all components
    return (a[0] > b[0]
        || (a[0] == b[0] && (a[1] > b[1]
            || (a[1] == b[1] && (a[2] > b[2]
                || (a[2] == b[2] && a[3] > b[3]))))));
}

/**
 * @brief Less-than-or-equal operator between two quad-doubles.
 *
 * Performs lexicographical comparison of all components.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a <= b, false otherwise.
 */
constexpr bool operator<=(qdbl_t const& a, qdbl_t const& b) noexcept {
    // Lexicographical comparison of all components
    return (a[0] < b[0]
        || (a[0] == b[0] && (a[1] < b[1]
            || (a[1] == b[1] && (a[2] < b[2]
                || (a[2] == b[2] && a[3] <= b[3]))))));
}

/**
 * @brief Greater-than-or-equal operator between two quad-doubles.
 *
 * Performs lexicographical comparison of all components.
 *
 * @param a First quad-double operand.
 * @param b Second quad-double operand.
 * @return true if a >= b, false otherwise.
 */
inline constexpr bool operator>=(qdbl_t const& a, qdbl_t const& b) noexcept {
    // Lexicographical comparison of all components
    return (a[0] > b[0]
        || (a[0] == b[0] && (a[1] > b[1]
            || (a[1] == b[1] && (a[2] > b[2]
                || (a[2] == b[2] && a[3] >= b[3]))))));
}




//-----------------------------------------------------------------------------
// Advanced comparison utilities in mz namespace
//-----------------------------------------------------------------------------

namespace mz
{


/* Min/Max functions */

    /**
     * @brief Returns the minimum of two quad-doubles.
     *
     * @param a First quad-double operand.
     * @param b Second quad-double operand.
     * @return The minimum value.
     */
    constexpr qdbl_t min(qdbl_t const& a, qdbl_t const& b) noexcept {

        // Directly compare components instead of using operator<
        if (a[0] < b[0] || (a[0] == b[0] &&
            (a[1] < b[1] || (a[1] == b[1] &&
                (a[2] < b[2] || (a[2] == b[2] && a[3] < b[3])))))) {
            return a;
        }
        return b;

        // older version:
        // return (a < b) ? ((a < c) ? a : c) : ((b < c) ? b : c);
    }


    /**
     * @brief Returns the maximum of two quad-doubles.
     *
     * @param a First quad-double operand.
     * @param b Second quad-double operand.
     * @return The maximum value.
     */
    constexpr qdbl_t max(qdbl_t const& a, qdbl_t const& b) noexcept {

        // Directly compare components instead of using operator<
        if (a[0] < b[0] || (a[0] == b[0] &&
            (a[1] < b[1] || (a[1] == b[1] &&
                (a[2] < b[2] || (a[2] == b[2] && a[3] < b[3])))))) {
            return b;
        }
        return a;

        // older version:
        // return (a > b) ? a : b;
    }

    /**
     * @brief Returns the maximum of two integral values.
     *
     * @param a First integral operand.
     * @param b Second integral operand.
     * @return The maximum value.
     */
    constexpr auto max(std::integral auto a, std::integral auto b) noexcept {
        return (a < b) ? b : a;
    }

    /**
     * @brief Returns the minimum of two integral values.
     *
     * @param a First integral operand.
     * @param b Second integral operand.
     * @return The minimum value.
     */
    constexpr auto min(std::integral auto a, std::integral auto b) noexcept {
        return (a < b) ? a : b;
    }
    
    
/* COMPARISON FUNCTIONS */
    /**
     * @brief Three-way comparison of standard arithmetic types.
     *
     * @param L Left operand.
     * @param R Right operand.
     * @return -1 if L < R, 0 if L == R, 1 if L > R.
     */
    constexpr int cmp(mz::StdArithmetic auto L, mz::StdArithmetic auto R) noexcept {
        return L < R ? -1 : L > R ? +1 : 0;
    }

    /**
     * @brief Three-way comparison between quad-double and standard arithmetic.
     *
     * Compares a quad-double with a standard arithmetic type by first checking
     * the most significant component, then the second component if needed.
     *
     * @param L Quad-double operand.
     * @param R Standard arithmetic operand.
     * @return -1 if L < R, 0 if L == R, 1 if L > R.
     */
    constexpr int cmp(qdbl_t const& L, mz::StdArithmetic auto R) noexcept {
        double const* pl = L.x;
        // First compare the primary component
        if (*pl < R) return -1;
        if (R < *pl) return +1;

        // If first components are equal, check the second component
        ++pl; // Move to second component
        if (*pl < 0) return -1;
        if (*pl > 0) return +1;

        // If both first and second components match, they're equal
        return 0;
    }

    /**
     * @brief Three-way comparison between standard arithmetic and quad-double.
     *
     * Compares a standard arithmetic type with a quad-double.
     *
     * @param L Standard arithmetic operand.
     * @param R Quad-double operand.
     * @return -1 if L < R, 0 if L == R, 1 if L > R.
     */
    constexpr int cmp(mz::StdArithmetic auto L, qdbl_t const& R) noexcept {
        double const* pl = R.x;
        // First compare the primary component (reversed from the previous function)
        if (*pl < L) return +1;
        if (L < *pl) return -1;

        // If first components are equal, check the second component
        ++pl; // Move to second component
        if (*pl < 0.0) return +1;
        if (*pl > 0.0) return -1;

        // If both first and second components match, they're equal
        return 0;
    }

    /**
     * @brief Three-way comparison between two quad-doubles.
     *
     * Performs lexicographical comparison of all components.
     *
     * @param L First quad-double operand.
     * @param R Second quad-double operand.
     * @return -1 if L < R, 0 if L == R, 1 if L > R.
     */
    constexpr int cmp(qdbl_t const& L, qdbl_t const& R) noexcept {
        // Get pointers to the components
        double const* pl = L.x;
        double const* pr = R.x;

        // Compare each component in order
        if (*pl < *pr) return -1;
        if (*pr < *pl) return +1;

        ++pl; ++pr; // Move to second component
        if (*pl < *pr) return -1;
        if (*pr < *pl) return +1;

        ++pl; ++pr; // Move to third component
        if (*pl < *pr) return -1;
        if (*pr < *pl) return +1;

        ++pl; ++pr; // Move to fourth component
        if (*pl < *pr) return -1;
        if (*pr < *pl) return +1;

        // All components are equal
        return 0;
    }

    /**
     * @brief Three-way comparison of arrays of values.
     *
     * Compares arrays element by element until a difference is found.
     *
     * @param L Pointer to first array.
     * @param R Pointer to second array.
     * @param dim Number of elements to compare.
     * @return -1 if L < R, 0 if L == R, 1 if L > R.
     */
    template <typename T, typename U>
    //requires requires (T const& l, U const& r) { cmp(l, r); }
    int cmp(const T* L, const U* R, long long dim) noexcept {

        // Special fast-path for common small dimensions
        if (dim == 2) {
            int s = cmp(L[0], R[0]);
            return s ? s : cmp(L[1], R[1]);
        }
        else if (dim == 3) {
            int s = cmp(L[0], R[0]);
            if (s) return s;
            s = cmp(L[1], R[1]);
            return s ? s : cmp(L[2], R[2]);
        }

        // General case
        for (long long i = 0; i < dim; ++i) {
            int s = cmp(L[i], R[i]);
            if (s != 0) return s;
        }
        return 0;



        // older version:
        // int s{ 0 };
        // while (dim-- && (s = cmp(*L++, *R++)) == 0);
        // return s;
    }

    //-----------------------------------------------------------------------------
    // Approximate comparison functions with thresholds
    //-----------------------------------------------------------------------------

    /**
     * @brief Approximate three-way comparison of doubles with a threshold.
     *
     * Considers values within the threshold to be equal.
     *
     * @param L First double operand.
     * @param R Second double operand.
     * @param zero_threshold Tolerance for equality (default: 1e-50).
     * @return -1 if L < R, 0 if approximately equal, 1 if L > R.
     */
    constexpr int axcmp(double const& L, double const& R, double zero_threshold = 1e-50) noexcept {
        double diff{ L - R };
        return diff < -zero_threshold ? -1 : zero_threshold < diff ? +1 : 0;
    }

    /**
     * @brief Approximate three-way comparison between quad-double and double.
     *
     * Delegates to quad-double's ax_cmp method.
     *
     * @param L Quad-double operand.
     * @param R Double operand.
     * @param zero_threshold Tolerance for equality (default: 1e-50).
     * @return -1 if L < R, 0 if approximately equal, 1 if L > R.
     */
    constexpr int axcmp(qdbl_t const& L, double R, double zero_threshold = 1e-50) noexcept {
        return L.ax_cmp(R, zero_threshold);
    }

    /**
     * @brief Approximate three-way comparison between double and quad-double.
     *
     * Delegates to quad-double's ax_cmp method with negated result.
     *
     * @param L Double operand.
     * @param R Quad-double operand.
     * @param zero_threshold Tolerance for equality (default: 1e-50).
     * @return -1 if L < R, 0 if approximately equal, 1 if L > R.
     */
    constexpr int axcmp(double L, qdbl_t const& R, double zero_threshold = 1e-50) noexcept {
        return -R.ax_cmp(L, zero_threshold);
    }

    /**
     * @brief Approximate three-way comparison between two quad-doubles.
     *
     * Delegates to quad-double's ax_cmp method.
     *
     * @param L First quad-double operand.
     * @param R Second quad-double operand.
     * @param zero_threshold Tolerance for equality (default: 1e-50).
     * @return -1 if L < R, 0 if approximately equal, 1 if L > R.
     */
    inline int axcmp(qdbl_t const& L, qdbl_t const& R, double zero_threshold = 1e-50) noexcept {
        return L.ax_cmp(R, zero_threshold);
    }

    /**
     * @brief Approximate three-way comparison of arrays of quad-doubles.
     *
     * Compares arrays element by element until a difference is found.
     *
     * @param lhs Pointer to first array of quad-doubles.
     * @param rhs Pointer to second array of quad-doubles.
     * @param cnt Number of elements to compare.
     * @param zero_threshold Tolerance for equality.
     * @return -1 if lhs < rhs, 0 if approximately equal, 1 if lhs > rhs.
     */
    inline int axcmp(qdbl_t const* lhs, qdbl_t const* rhs, long long cnt, double zero_threshold) noexcept {
        int sign = axcmp(*lhs, *rhs, zero_threshold);
        while (!sign && --cnt) sign = axcmp(*++lhs, *++rhs, zero_threshold);
        return sign;
    }

    /**
     * @brief Approximate three-way comparison of arrays of quad-doubles and doubles.
     *
     * Compares arrays element by element until a difference is found.
     *
     * @param lhs Pointer to array of quad-doubles.
     * @param rhs Pointer to array of doubles.
     * @param cnt Number of elements to compare.
     * @param zero_threshold Tolerance for equality.
     * @return -1 if lhs < rhs, 0 if approximately equal, 1 if lhs > rhs.
     */
    inline int axcmp(qdbl_t const* lhs, double const* rhs, long long cnt, double zero_threshold) noexcept {
        int sign = axcmp(*lhs, *rhs, zero_threshold);
        while (!sign && --cnt) sign = axcmp(*++lhs, *++rhs, zero_threshold);
        return sign;
    }

    /**
     * @brief Approximate three-way comparison of arrays of doubles and quad-doubles.
     *
     * Compares arrays element by element until a difference is found.
     *
     * @param lhs Pointer to array of doubles.
     * @param rhs Pointer to array of quad-doubles.
     * @param cnt Number of elements to compare.
     * @param zero_threshold Tolerance for equality.
     * @return -1 if lhs < rhs, 0 if approximately equal, 1 if lhs > rhs.
     */
    inline int axcmp(double const* lhs, qdbl_t const* rhs, long long cnt, double zero_threshold) noexcept {
        int sign = axcmp(*lhs, *rhs, zero_threshold);
        while (!sign && --cnt) sign = axcmp(*++lhs, *++rhs, zero_threshold);
        return sign;
    }

    /**
     * @brief Approximate three-way comparison of arrays of doubles.
     *
     * Compares arrays element by element until a difference is found.
     *
     * @param lhs Pointer to first array of doubles.
     * @param rhs Pointer to second array of doubles.
     * @param cnt Number of elements to compare.
     * @param zero_threshold Tolerance for equality.
     * @return -1 if lhs < rhs, 0 if approximately equal, 1 if lhs > rhs.
     */
    inline int axcmp(double const* lhs, double const* rhs, long long cnt, double zero_threshold) noexcept {
        int sign = axcmp(*lhs, *rhs, zero_threshold);
        while (!sign && --cnt) sign = axcmp(*++lhs, *++rhs, zero_threshold);
        return sign;
    }
}

#endif
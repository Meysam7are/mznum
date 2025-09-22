#ifndef QDBL_HEADER_FILE
#define QDBL_HEADER_FILE
#pragma once
#include <iostream>
#include <string>
#include "globals.h"
#include "qdbl_ieee_functions.h"

/**
 * @file qdbl_t.h
 * @brief Quad-double precision floating point number implementation.
 *
 * This class implements a quad-double precision floating point number type (qdbl_t).
 * It represents a number as an unevaluated sum of four IEEE double-precision values,
 * providing approximately 62 decimal digits of precision (compared to 15-17 for double).
 *
 * This work is based on the original work by Bailey, Hida, Li, and Thompson.
 */



  /**
   * @class qdbl_t
   * @brief Quad-double precision floating-point number type.
   *
   * The qdbl_t class represents a high-precision floating-point number as an unevaluated
   * sum of four IEEE double-precision values. This representation allows for
   * approximately 62 decimal digits of precision with the invariant:
   * |x[i]| >> |x[i+1]| (each component is much larger than the next).
   */
class qdbl_t {

    /**
     * @brief Swaps the contents of two qdbl_t objects.
     * @param lhs First qdbl_t object.
     * @param rhs Second qdbl_t object.
     */
    friend constexpr void swap(qdbl_t& lhs, qdbl_t& rhs) noexcept { std::swap(lhs.x, rhs.x); }

    /**
     * @brief Swaps the contents of a qdbl_t with an rvalue qdbl_t.
     * @param lhs qdbl_t object to swap into.
     * @param rhs rvalue qdbl_t object to swap from.
     */
    friend constexpr void swap(qdbl_t& lhs, qdbl_t&& rhs) noexcept {
        lhs.x[0] = rhs.x[0];
        lhs.x[1] = rhs.x[1];
        lhs.x[2] = rhs.x[2];
        lhs.x[3] = rhs.x[3];
    }


public:

    /**
     * @brief The four double components representing the quad-double number.
     * The value is represented as x[0] + x[1] + x[2] + x[3], where each component
     * is much smaller than the previous one.
     */
    double x[4]{ 0.0, 0.0, 0.0, 0.0 };

    /**
     * @brief Default constructor. Initializes to zero.
     */
    constexpr qdbl_t() noexcept = default;

    /**
     * @brief Constructor from four double components.
     * @param x0 The most significant component.
     * @param x1 The second component.
     * @param x2 The third component.
     * @param x3 The least significant component.
     */
    constexpr qdbl_t(double x0, double x1, double x2, double x3) noexcept : x{ x0, x1, x2, x3 } {}

    /**
     * @brief Constructor from an array of four doubles.
     * @param components Pointer to an array of four doubles.
     */
    explicit constexpr qdbl_t(double const* components) noexcept : x{ components[0], components[1], components[2], components[3] } {}

    /**
     * @brief Special constant representing NaN (Not a Number).
     */
    static const qdbl_t _nan;

    /**
     * @brief Special constant representing infinity.
     */
    static const qdbl_t _inf;

    /**
     * @brief Maximum representable value.
     */
    static const qdbl_t _max;

    /**
     * @brief Maximum safe value for arithmetic operations.
     */
    static const qdbl_t _safe_max;

    /**
     * @brief Number of decimal digits of precision.
     */
    static constexpr int _ndigits = 62;

    /**
     * @brief Machine epsilon (smallest value such that 1 + eps != 1).
     */
    static constexpr double _eps = 1.21543267145725e-63; // = 2^-209

    /**
     * @brief Minimum normalized value.
     */
    static constexpr double _min_normalized = 1.6259745436952323e-260; // = 2^(-1022 + 3*53)

    /**
     * @brief Adds two quad-double numbers.
     * @param a First operand.
     * @param b Second operand.
     * @return Sum as a new qdbl_t.
     */
    static qdbl_t add(qdbl_t const& a, qdbl_t const& b) noexcept;

    /**
     * @brief Multiplies two quad-double numbers.
     * @param a First operand.
     * @param b Second operand.
     * @return Product as a new qdbl_t.
     */
    static qdbl_t prod(qdbl_t const& a, qdbl_t const& b) noexcept;

    /**
     * @brief Divides one quad-double by another.
     * @param a Numerator.
     * @param b Denominator.
     * @return Quotient as a new qdbl_t.
     */
    static qdbl_t divide(qdbl_t const& a, qdbl_t const& b) noexcept;

    /**
     * @brief Adds a quad-double and a double.
     * @param a Quad-double operand.
     * @param b Double operand.
     * @return Sum as a new qdbl_t.
     */
    static qdbl_t add(qdbl_t const& a, double const& b) noexcept;

    /**
     * @brief Multiplies a quad-double by a double.
     * @param a Quad-double operand.
     * @param b Double operand.
     * @return Product as a new qdbl_t.
     */
    static qdbl_t prod(qdbl_t const& a, double const& b) noexcept;

    /**
     * @brief Divides a quad-double by a double.
     * @param a Numerator (quad-double).
     * @param b Denominator (double).
     * @return Quotient as a new qdbl_t.
     */
    static qdbl_t divide(qdbl_t const& a, double const& b) noexcept;

    /**
     * @brief Constructor from standard arithmetic type.
     * @param value Value to convert to quad-double.
     */
    constexpr qdbl_t(mz::StdArithmetic auto value) noexcept : x{ double(value), 0, 0, 0 } {}

    /**
     * @brief Assignment from standard arithmetic type.
     * @param value Value to assign.
     * @return Reference to this object.
     */
    constexpr qdbl_t& operator = (mz::StdArithmetic auto value) noexcept {
        x[0] = value;
        x[1] = x[2] = x[3] = 0.0;
        return *this;
    }

    /**
     * @brief Array subscript operator (mutable).
     * @param index Index of component to access (0-3).
     * @return Reference to the component.
     */
    constexpr double& operator[](std::integral auto index) noexcept { return x[index]; }

    /**
     * @brief Array subscript operator (const).
     * @param index Index of component to access (0-3).
     * @return Value of the component.
     */
    constexpr double operator[](std::integral auto index) const noexcept { return x[index]; }

    /**
     * @brief Unary minus operator.
     * @return Negation of this quad-double.
     */
    constexpr qdbl_t operator-() const noexcept { return qdbl_t{ -x[0], -x[1], -x[2], -x[3] }; }

    /**
     * @brief Checks if any component is NaN.
     * @return true if the number is NaN.
     */
    bool isnan() const noexcept { return _isnan(x[0]) || _isnan(x[1]) || _isnan(x[2]) || _isnan(x[3]); }

    /**
     * @brief Checks if the number is infinite.
     * @return true if the number is infinite.
     */
    bool isinf() const noexcept { return !_finite(x[0]); }

    /**
     * @brief Checks if the number is finite.
     * @return true if the number is finite.
     */
    bool isfinite() const  noexcept { return _finite(x[0]); }

    /**
     * @brief Addition assignment operator.
     * @param other Quad-double to add.
     * @return Reference to this object.
     */
    qdbl_t& operator+=(qdbl_t const& other) noexcept { swap(*this, add(*this, other)); return *this; }

    /**
     * @brief Subtraction assignment operator.
     * @param other Quad-double to subtract.
     * @return Reference to this object.
     */
    qdbl_t& operator-=(qdbl_t const& other) noexcept { swap(*this, add(*this, -other)); return *this; }

    /**
     * @brief Multiplication assignment operator.
     * @param other Quad-double to multiply by.
     * @return Reference to this object.
     */
    qdbl_t& operator*=(qdbl_t const& other) noexcept { swap(*this, prod(*this, other)); return *this; }

    /**
     * @brief Division assignment operator.
     * @param other Quad-double to divide by.
     * @return Reference to this object.
     */
    qdbl_t& operator/=(qdbl_t const& other) noexcept { swap(*this, divide(*this, other)); return *this; }

    /**
     * @brief Addition assignment operator with standard arithmetic type.
     * @param value Value to add.
     * @return Reference to this object.
     */
    qdbl_t& operator += (mz::StdArithmetic auto value) { swap(*this, add(*this, double(value))); return *this; }

    /**
     * @brief Subtraction assignment operator with standard arithmetic type.
     * @param value Value to subtract.
     * @return Reference to this object.
     */
    qdbl_t& operator -= (mz::StdArithmetic auto value) { swap(*this, add(*this, -double(value))); return *this; }

    /**
     * @brief Multiplication assignment operator with standard arithmetic type.
     * @param value Value to multiply by.
     * @return Reference to this object.
     */
    qdbl_t& operator *= (mz::StdArithmetic auto value) { swap(*this, prod(*this, double(value))); return *this; }

    /**
     * @brief Division assignment operator with standard arithmetic type.
     * @param value Value to divide by.
     * @return Reference to this object.
     */
    qdbl_t& operator /= (mz::StdArithmetic auto value) { swap(*this, divide(*this, double(value))); return *this; }

    /**
     * @brief Power operator.
     * @param exponent Integer exponent.
     * @return This value raised to the given power.
     */
    qdbl_t operator^(int exponent) const noexcept;

    /**
     * @brief Gets the sign of the number.
     * @return -1 if negative, 0 if zero, 1 if positive.
     */
    constexpr int sign() const noexcept { return x[0] < 0.0 ? -1 : x[0] > 0.0 ? +1 : 0; }

    /**
     * @brief Checks if the number is positive.
     * @return true if positive.
     */
    constexpr bool is_positive() const noexcept { return (x[0] > 0.0); }

    /**
     * @brief Checks if the number is negative.
     * @return true if negative.
     */
    constexpr bool is_negative() const noexcept { return (x[0] < 0.0); }

    /**
     * @brief Checks if the number is non-zero.
     * @return true if non-zero.
     */
    constexpr bool non_zero() const noexcept { return (x[0] != 0.0); }

    /**
     * @brief Checks if the number is zero.
     * @return true if zero.
     */
    constexpr bool is_zero() const noexcept { return (x[0] == 0.0); }

    /**
     * @brief Checks if the number is exactly one.
     * @return true if exactly 1.0.
     */
    constexpr bool is_one() const noexcept { return (x[0] == 1.0 && x[1] == 0.0 && x[2] == 0.0 && x[3] == 0.0); }

    /**
     * @brief Checks if the number is negative with a threshold.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return true if number < -threshold.
     */
    constexpr bool ax_negative(double threshold = 1e-55) const noexcept { return (x[0] < -threshold); }

    /**
     * @brief Checks if the number is positive with a threshold.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return true if number > threshold.
     */
    constexpr bool ax_positive(double threshold = 1e-55) const noexcept { return (x[0] > threshold); }

    /**
     * @brief Checks if the number is non-zero with a threshold.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return true if |number| > threshold.
     */
    constexpr bool nax_zero(double threshold = 1e-55) const noexcept { return (x[0] < -threshold || x[0] > threshold); }

    /**
     * @brief Checks if the number is approximately zero.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return true if |number| <= threshold.
     */
    constexpr bool ax_zero(double threshold = 1e-55) const noexcept { return (x[0] >= -threshold && x[0] <= threshold); }

    /**
     * @brief Gets the sign of the number with a threshold.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return -1 if < -threshold, 1 if > threshold, 0 otherwise.
     */
    constexpr int ax_sign(double threshold = 1e-55) const noexcept { return x[0] < -threshold ? -1 : x[0] > threshold ? +1 : 0; }

    /**
     * @brief Compares to one with a threshold.
     * @param threshold Tolerance for comparison (default: 1e-20).
     * @return -1 if < 1, 1 if > 1, or sign of second component if first is ~1.
     */
    constexpr int ax_one(double threshold = 1e-20) const noexcept {
        return x[0] < 1.0 ? -1 : x[0] > 1.0 ? +1 : x[1] < -threshold ? -1 : x[1] > threshold ? +1 : 0;
    }

    /**
     * @brief Compares to a double with a threshold.
     * @param value Double to compare against.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return -1 if < value, 1 if > value, 0 if approximately equal.
     */
    constexpr int ax_cmp(double value, double threshold = 1e-55) const noexcept {
        return (x[0] > value ? 1 : x[0] < value ? -1 : x[1] > threshold ? 1 : x[1] < -threshold ? -1 : 0);
    }

    /**
     * @brief Compares to another quad-double with a threshold.
     * @param other Quad-double to compare against.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return -1 if < other, 1 if > other, 0 if approximately equal.
     */
    int ax_cmp(qdbl_t const& other, double threshold = 1e-55) const noexcept;

    /**
     * @brief Compares to another quad-double using L1 norm with a threshold.
     * @param other Quad-double to compare against.
     * @param threshold Tolerance for comparison (default: 1e-55).
     * @return -1 if < other, 1 if > other, 0 if approximately equal.
     */
    int ax_cmpL1(qdbl_t const& other, double threshold = 1e-55) const noexcept;

    /**
     * @brief Renormalizes the components using IEEE arithmetic.
     *
     * Ensures that the components satisfy the invariant by redistributing
     * their values so that each component is much smaller than the previous one.
     */
    void ieee_renorm() noexcept { qd::ieee_renorm(x[0], x[1], x[2], x[3]); }

    /**
     * @brief Renormalizes with an extra component.
     * @param extra Output parameter for any remaining value after renormalization.
     */
    void ieee_renorm(double& extra) noexcept { qd::ieee_renorm(x[0], x[1], x[2], x[3], extra); }

    /**
     * @brief Conversion operator to double.
     * @return The most significant component as a double.
     */
    constexpr operator double() const noexcept { return x[0]; }

    /**
     * @brief Binary serialization to an iostream.
     * @param stream Output stream.
     * @param value Quad-double to write.
     * @return Reference to the stream.
     */
    friend std::iostream& operator << (std::iostream& stream, qdbl_t const& value) noexcept {
        stream.write((const char*)value.x, sizeof(double) * 4);
        return stream;
    }

    /**
     * @brief Binary deserialization from an iostream.
     * @param stream Input stream.
     * @param value Quad-double to read into.
     * @return Reference to the stream.
     */
    friend std::iostream& operator >> (std::iostream& stream, qdbl_t& value) noexcept {
        stream.read((char*)value.x, sizeof(double) * 4);
        return stream;
    }
};

/**
 * @brief Custom formatter for qdbl_t.
 *
 * Allows formatting a quad-double using std::format.
 * Only formats the most significant component.
 */
template <>
struct std::formatter<qdbl_t> : public mz::basic_formatter16 {
    auto format(qdbl_t const& value, auto& ctx) const {
        return std::vformat_to(ctx.out(), std::string_view{ FMT, size_t{count} }, std::make_format_args(value.x[0]));
    }
};

/**
 * @brief Specialization of std::numeric_limits for qdbl_t.
 *
 * Provides type traits and limits for the qdbl_t type.
 */
namespace std {
    template <>
    class numeric_limits<qdbl_t> : public numeric_limits<double> {
    public:
        /**
         * @brief Returns the machine epsilon for qdbl_t.
         */
        inline static double epsilon() { return qdbl_t::_eps; }

        /**
         * @brief Returns the minimum normalized value for qdbl_t.
         */
        inline static double min() { return qdbl_t::_min_normalized; }

        /**
         * @brief Returns the maximum value for qdbl_t.
         */
        inline static qdbl_t max() { return qdbl_t::_max; }

        /**
         * @brief Returns the maximum safe value for qdbl_t.
         */
        inline static qdbl_t safe_max() { return qdbl_t::_safe_max; }

        /**
         * @brief Number of binary digits of precision.
         */
        static const int digits = 209;

        /**
         * @brief Number of decimal digits of precision.
         */
        static const int digits10 = 62;
    };
}

/**
 * @brief Stream insertion operator for qdbl_t.
 * @param os Output stream.
 * @param value Quad-double to output.
 * @return Reference to the stream.
 */
std::ostream& operator<<(std::ostream& os, qdbl_t const& value);

#ifndef QDBL_COMPARISON_OPERATIONS
#define QDBL_COMPARISON_OPERATIONS
#include "qdbl_comparison_operators.h"
#endif

#ifndef QDBL_ARITHMETIC_OPERATIONS
#define QDBL_ARITHMETIC_OPERATIONS
#include "qdbl_arithmetic_operators.h"
#endif


#endif
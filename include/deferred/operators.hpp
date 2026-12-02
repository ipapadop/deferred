// SPDX-FileCopyrightText: 2019-2026 Yiannis Papadopoulos <giannis.papadopoulos@gmail.com>
// SPDX-License-Identifier: MIT

#ifndef DEFERRED_OPERATORS_HPP
#define DEFERRED_OPERATORS_HPP

#include <functional>
#include <utility>

#include "assign.hpp"
#include "invoke.hpp"
#include "logical.hpp"
#include "type_traits/is_deferred.hpp"

namespace deferred {

namespace detail {

/** @brief Function object that applies unary plus. */
struct unary_plus
{
  /// @brief Applies unary plus to @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(noexcept(+std::forward<T>(value)))
  {
    return +std::forward<T>(value);
  }
};

/**
 * @brief Result type of an operation whose result may refer into its operand.
 *
 * Prefix increment, dereference and subscripting hand back a reference into, or reached
 * through, their operand. That reference outlives the evaluation when the operand is an
 * lvalue, or a raw pointer, which never owns what it points to. Any other operand is a
 * temporary of the evaluation, so the result is returned by value instead.
 *
 * @tparam Operand Type of the operand, as deduced for a forwarding reference.
 * @tparam Result Type the operation yields.
 */
template<typename Operand, typename Result>
using operand_result_t = std::conditional_t<std::is_lvalue_reference_v<Operand>
                                              || std::is_pointer_v<std::remove_cvref_t<Operand>>,
                                            Result,
                                            std::decay_t<Result>>;

/** @brief Function object that applies prefix increment. */
struct pre_increment
{
  /// @brief Prefix-increments @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(
    noexcept(++std::forward<T>(value))
    && std::is_nothrow_constructible_v<operand_result_t<T, decltype(++std::forward<T>(value))>,
                                       decltype(++std::forward<T>(value))>)
    -> operand_result_t<T, decltype(++std::forward<T>(value))>
  {
    return ++std::forward<T>(value);
  }
};

/** @brief Function object that applies postfix increment. */
struct post_increment
{
  /// @brief Postfix-increments @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(noexcept(std::forward<T>(value)++))
  {
    return std::forward<T>(value)++;
  }
};

/** @brief Function object that applies prefix decrement. */
struct pre_decrement
{
  /// @brief Prefix-decrements @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(
    noexcept(--std::forward<T>(value))
    && std::is_nothrow_constructible_v<operand_result_t<T, decltype(--std::forward<T>(value))>,
                                       decltype(--std::forward<T>(value))>)
    -> operand_result_t<T, decltype(--std::forward<T>(value))>
  {
    return --std::forward<T>(value);
  }
};

/** @brief Function object that applies postfix decrement. */
struct post_decrement
{
  /// @brief Postfix-decrements @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(noexcept(std::forward<T>(value)--))
  {
    return std::forward<T>(value)--;
  }
};

/** @brief Function object that applies dereference. */
struct dereference
{
  /// @brief Dereferences @p value.
  template<typename T>
  constexpr auto operator()(T&& value) const noexcept(
    noexcept(*std::forward<T>(value))
    && std::is_nothrow_constructible_v<operand_result_t<T, decltype(*std::forward<T>(value))>,
                                       decltype(*std::forward<T>(value))>)
    -> operand_result_t<T, decltype(*std::forward<T>(value))>
  {
    return *std::forward<T>(value);
  }
};

/** @brief Function object that applies subscripting. */
struct subscript_at
{
  /// @brief Subscripts @p value with @p index.
  template<typename T, typename U>
  constexpr auto operator()(T&& value, U&& index) const
    noexcept(noexcept(std::forward<T>(value)[std::forward<U>(index)])
             && std::is_nothrow_constructible_v<
               operand_result_t<T, decltype(std::forward<T>(value)[std::forward<U>(index)])>,
               decltype(std::forward<T>(value)[std::forward<U>(index)])>)
      -> operand_result_t<T, decltype(std::forward<T>(value)[std::forward<U>(index)])>
  {
    return std::forward<T>(value)[std::forward<U>(index)];
  }
};

/** @brief Function object that applies left shift. */
struct shift_left
{
  /// @brief Shifts @p left left by @p right.
  template<typename T, typename U>
  constexpr auto operator()(T&& left, U&& right) const
    noexcept(noexcept(std::forward<T>(left) << std::forward<U>(right)))
  {
    return std::forward<T>(left) << std::forward<U>(right);
  }
};

/** @brief Function object that applies right shift. */
struct shift_right
{
  /// @brief Shifts @p left right by @p right.
  template<typename T, typename U>
  constexpr auto operator()(T&& left, U&& right) const
    noexcept(noexcept(std::forward<T>(left) >> std::forward<U>(right)))
  {
    return std::forward<T>(left) >> std::forward<U>(right);
  }
};

/** @brief Function object that applies += assignment. */
struct plus_assign
{
  /// @brief Applies @c += to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) += std::forward<U>(value)))
      -> decltype(std::forward<T>(target) += std::forward<U>(value))
  {
    return std::forward<T>(target) += std::forward<U>(value);
  }
};

/** @brief Function object that applies -= assignment. */
struct minus_assign
{
  /// @brief Applies @c -= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) -= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) -= std::forward<U>(value))
  {
    return std::forward<T>(target) -= std::forward<U>(value);
  }
};

/** @brief Function object that applies *= assignment. */
struct multiplies_assign
{
  /// @brief Applies @c *= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) *= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) *= std::forward<U>(value))
  {
    return std::forward<T>(target) *= std::forward<U>(value);
  }
};

/** @brief Function object that applies /= assignment. */
struct divides_assign
{
  /// @brief Applies @c /= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) /= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) /= std::forward<U>(value))
  {
    return std::forward<T>(target) /= std::forward<U>(value);
  }
};

/** @brief Function object that applies %= assignment. */
struct modulus_assign
{
  /// @brief Applies @c %= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) %= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) %= std::forward<U>(value))
  {
    return std::forward<T>(target) %= std::forward<U>(value);
  }
};

/** @brief Function object that applies &= assignment. */
struct bit_and_assign
{
  /// @brief Applies @c &= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) &= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) &= std::forward<U>(value))
  {
    return std::forward<T>(target) &= std::forward<U>(value);
  }
};

/** @brief Function object that applies |= assignment. */
struct bit_or_assign
{
  /// @brief Applies @c |= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) |= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) |= std::forward<U>(value))
  {
    return std::forward<T>(target) |= std::forward<U>(value);
  }
};

/** @brief Function object that applies ^= assignment. */
struct bit_xor_assign
{
  /// @brief Applies @c ^= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) ^= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) ^= std::forward<U>(value))
  {
    return std::forward<T>(target) ^= std::forward<U>(value);
  }
};

/** @brief Function object that applies <<= assignment. */
struct shift_left_assign
{
  /// @brief Applies @c <<= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) <<= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) <<= std::forward<U>(value))
  {
    return std::forward<T>(target) <<= std::forward<U>(value);
  }
};

/** @brief Function object that applies >>= assignment. */
struct shift_right_assign
{
  /// @brief Applies @c >>= to @p target with @p value.
  template<typename T, typename U>
  constexpr auto operator()(T&& target, U&& value) const
    noexcept(noexcept(std::forward<T>(target) >>= std::forward<U>(value)))
      -> decltype(std::forward<T>(target) >>= std::forward<U>(value))
  {
    return std::forward<T>(target) >>= std::forward<U>(value);
  }
};

} // namespace detail

/**
 * @brief Adds two deferred operands.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator+(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::plus<>, T, U>())
{
  return invoke(std::plus<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Subtracts the right operand from the left operand.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator-(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::minus<>, T, U>())
{
  return invoke(std::minus<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Applies unary plus to a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator+(T&& t) noexcept(detail::invoke_is_nothrow<detail::unary_plus, T>())
{
  return invoke(detail::unary_plus{}, std::forward<T>(t));
}

/**
 * @brief Negates a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator-(T&& t) noexcept(detail::invoke_is_nothrow<std::negate<>, T>())
{
  return invoke(std::negate<>{}, std::forward<T>(t));
}

/**
 * @brief Multiplies two deferred operands.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator*(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::multiplies<>, T, U>())
{
  return invoke(std::multiplies<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Divides the left operand by the right operand.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator/(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::divides<>, T, U>())
{
  return invoke(std::divides<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the remainder of dividing the left operand by the right operand.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator%(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::modulus<>, T, U>())
{
  return invoke(std::modulus<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Applies unary plus to a deferred operand.+
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator++(T&& t) noexcept(detail::invoke_is_nothrow<detail::pre_increment, T>())
{
  return invoke(detail::pre_increment{}, std::forward<T>(t));
}

/**
 * @brief Postfix-increments a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @param \<unnamed\> An int for postfix differentiation.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator++(T&& t, int) noexcept(detail::invoke_is_nothrow<detail::post_increment, T>())
{
  return invoke(detail::post_increment{}, std::forward<T>(t));
}

/**
 * @brief Negates a deferred operand.-
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator--(T&& t) noexcept(detail::invoke_is_nothrow<detail::pre_decrement, T>())
{
  return invoke(detail::pre_decrement{}, std::forward<T>(t));
}

/**
 * @brief Postfix-decrements a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @param \<unnamed\> An int for postfix differentiation.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator--(T&& t, int) noexcept(detail::invoke_is_nothrow<detail::post_decrement, T>())
{
  return invoke(detail::post_decrement{}, std::forward<T>(t));
}

/**
 * @brief Compares two deferred operands for equality.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator==(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::equal_to<>, T, U>())
{
  return invoke(std::equal_to<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Compares two deferred operands for inequality.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator!=(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::not_equal_to<>, T, U>())
{
  return invoke(std::not_equal_to<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Checks whether the left operand is greater than the right operand.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator>(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::greater<>, T, U>())
{
  return invoke(std::greater<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Checks whether the left operand is less than the right operand.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator<(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::less<>, T, U>())
{
  return invoke(std::less<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Checks whether the left operand is greater than the right operand.=
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator>=(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::greater_equal<>, T, U>())
{
  return invoke(std::greater_equal<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Checks whether the left operand is less than the right operand.=
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator<=(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::less_equal<>, T, U>())
{
  return invoke(std::less_equal<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the short-circuiting logical conjunction of two deferred operands.
 *
 * @p u is evaluated only when @p t does not already decide the result, as the built-in
 * operator does.
 *
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U> && detail::short_circuits<detail::conjunction, T, U>
[[nodiscard]] constexpr auto
operator&&(T&& t, U&& u) noexcept(detail::logical_is_nothrow<detail::conjunction, T, U>())
{
  return detail::logical_expression_t<detail::conjunction, T, U>(std::forward<T>(t),
                                                                 std::forward<U>(u));
}

/**
 * @brief Computes the elementwise logical conjunction of two deferred operands.
 *
 * The overload for operands that do not convert to @c bool, such as @c std::valarray.
 * Like an overloaded @c && in C++, it evaluates both operands.
 *
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U> && (!detail::short_circuits<detail::conjunction, T, U>)
[[nodiscard]] constexpr auto
operator&&(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::logical_and<>, T, U>())
{
  return deferred::invoke(std::logical_and<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the short-circuiting logical disjunction of two deferred operands.
 *
 * @p u is evaluated only when @p t does not already decide the result, as the built-in
 * operator does.
 *
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U> && detail::short_circuits<detail::disjunction, T, U>
[[nodiscard]] constexpr auto
operator||(T&& t, U&& u) noexcept(detail::logical_is_nothrow<detail::disjunction, T, U>())
{
  return detail::logical_expression_t<detail::disjunction, T, U>(std::forward<T>(t),
                                                                 std::forward<U>(u));
}

/**
 * @brief Computes the elementwise logical disjunction of two deferred operands.
 *
 * The overload for operands that do not convert to @c bool, such as @c std::valarray.
 * Like an overloaded @c || in C++, it evaluates both operands.
 *
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U> && (!detail::short_circuits<detail::disjunction, T, U>)
[[nodiscard]] constexpr auto
operator||(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::logical_or<>, T, U>())
{
  return deferred::invoke(std::logical_or<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the logical negation of a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator!(T&& t) noexcept(detail::invoke_is_nothrow<std::logical_not<>, T>())
{
  return invoke(std::logical_not<>{}, std::forward<T>(t));
}

/**
 * @brief Computes the bitwise conjunction of two deferred operands.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator&(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::bit_and<>, T, U>())
{
  return invoke(std::bit_and<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the bitwise disjunction of two deferred operands.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator|(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::bit_or<>, T, U>())
{
  return invoke(std::bit_or<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the bitwise exclusive disjunction of two deferred operands.
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator^(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<std::bit_xor<>, T, U>())
{
  return invoke(std::bit_xor<>{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Computes the bitwise negation of a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator~(T&& t) noexcept(detail::invoke_is_nothrow<std::bit_not<>, T>())
{
  return invoke(std::bit_not<>{}, std::forward<T>(t));
}

/**
 * @brief Checks whether the left operand is less than the right operand.<
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator<<(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<detail::shift_left, T, U>())
{
  return invoke(detail::shift_left{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Checks whether the left operand is greater than the right operand.>
 * @tparam T Type of the left operand.
 * @tparam U Type of the right operand.
 * @param t The left operand.
 * @param u The right operand.
 * @return A deferred expression representing the operation.
 */
template<typename T, typename U>
  requires any_deferred<T, U>
[[nodiscard]] constexpr auto
operator>>(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<detail::shift_right, T, U>())
{
  return invoke(detail::shift_right{}, std::forward<T>(t), std::forward<U>(u));
}

/**
 * @brief Applies compound assignment += to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c += when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::plus_assign, T, U>
[[nodiscard]] constexpr auto
operator+=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::plus_assign, T, U>())
{
  return detail::assign_expression_t<detail::plus_assign, T, U>(std::forward<T>(t),
                                                                std::forward<U>(u));
}

/**
 * @brief Applies compound assignment -= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c -= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::minus_assign, T, U>
[[nodiscard]] constexpr auto
operator-=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::minus_assign, T, U>())
{
  return detail::assign_expression_t<detail::minus_assign, T, U>(std::forward<T>(t),
                                                                 std::forward<U>(u));
}

/**
 * @brief Applies compound assignment *= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c *= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::multiplies_assign, T, U>
[[nodiscard]] constexpr auto
operator*=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::multiplies_assign, T, U>())
{
  return detail::assign_expression_t<detail::multiplies_assign, T, U>(std::forward<T>(t),
                                                                      std::forward<U>(u));
}

/**
 * @brief Applies compound assignment /= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c /= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::divides_assign, T, U>
[[nodiscard]] constexpr auto
operator/=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::divides_assign, T, U>())
{
  return detail::assign_expression_t<detail::divides_assign, T, U>(std::forward<T>(t),
                                                                   std::forward<U>(u));
}

/**
 * @brief Applies compound assignment %= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c %= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::modulus_assign, T, U>
[[nodiscard]] constexpr auto
operator%=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::modulus_assign, T, U>())
{
  return detail::assign_expression_t<detail::modulus_assign, T, U>(std::forward<T>(t),
                                                                   std::forward<U>(u));
}

/**
 * @brief Applies compound assignment &= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c &= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::bit_and_assign, T, U>
[[nodiscard]] constexpr auto
operator&=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::bit_and_assign, T, U>())
{
  return detail::assign_expression_t<detail::bit_and_assign, T, U>(std::forward<T>(t),
                                                                   std::forward<U>(u));
}

/**
 * @brief Applies compound assignment |= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c |= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::bit_or_assign, T, U>
[[nodiscard]] constexpr auto
operator|=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::bit_or_assign, T, U>())
{
  return detail::assign_expression_t<detail::bit_or_assign, T, U>(std::forward<T>(t),
                                                                  std::forward<U>(u));
}

/**
 * @brief Applies compound assignment ^= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c ^= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::bit_xor_assign, T, U>
[[nodiscard]] constexpr auto
operator^=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::bit_xor_assign, T, U>())
{
  return detail::assign_expression_t<detail::bit_xor_assign, T, U>(std::forward<T>(t),
                                                                   std::forward<U>(u));
}

/**
 * @brief Applies compound assignment <<= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c <<= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::shift_left_assign, T, U>
[[nodiscard]] constexpr auto
operator<<=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::shift_left_assign, T, U>())
{
  return detail::assign_expression_t<detail::shift_left_assign, T, U>(std::forward<T>(t),
                                                                      std::forward<U>(u));
}

/**
 * @brief Applies compound assignment >>= to a deferred target.
 * @tparam T Type of the assignment target.
 * @tparam U Type of the right operand.
 * @param t The assignment target; must be a deferred expression yielding an lvalue.
 * @param u The right operand.
 * @return An @ref assign_expression performing @c >>= when evaluated.
 */
template<typename T, typename U>
  requires detail::assignable_with<detail::shift_right_assign, T, U>
[[nodiscard]] constexpr auto
operator>>=(T&& t, U&& u) noexcept(detail::assign_is_nothrow<detail::shift_right_assign, T, U>())
{
  return detail::assign_expression_t<detail::shift_right_assign, T, U>(std::forward<T>(t),
                                                                       std::forward<U>(u));
}

/**
 * @brief Dereferences a deferred operand.
 * @tparam T Type of the operand.
 * @param t The operand.
 * @return A deferred expression representing the operation.
 */
template<deferred_operand T>
[[nodiscard]] constexpr auto
operator*(T&& t) noexcept(detail::invoke_is_nothrow<detail::dereference, T>())
{
  return deferred::invoke(detail::dereference{}, std::forward<T>(t));
}

/**
 * @brief Subscripts a deferred container expression with an index expression.
 *
 * The named form of @c operator[].
 *
 * @c operator[] can only be a non-static member function, so it cannot be supplied for
 * every deferred expression the way the other operators are. This is the free-function
 * spelling of it.
 *
 * @tparam T Type of the subscripted operand.
 * @tparam U Type of the index.
 * @param t The operand to subscript.
 * @param u The index.
 * @return A deferred expression representing the subscripting.
 */
template<deferred_operand T, typename U>
[[nodiscard]] constexpr auto
subscript(T&& t, U&& u) noexcept(detail::invoke_is_nothrow<detail::subscript_at, T, U>())
{
  return deferred::invoke(detail::subscript_at{}, std::forward<T>(t), std::forward<U>(u));
}

} // namespace deferred

#endif

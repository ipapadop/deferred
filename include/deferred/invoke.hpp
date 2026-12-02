// SPDX-FileCopyrightText: 2019-2026 Yiannis Papadopoulos <giannis.papadopoulos@gmail.com>
// SPDX-License-Identifier: MIT

#ifndef DEFERRED_INVOKE_HPP
#define DEFERRED_INVOKE_HPP

#include <utility>

#include "expression.hpp"
#include "type_traits/is_deferred.hpp"

namespace deferred {

namespace detail {

/**
 * @brief The expression type produced by a deferred invocation.
 * @tparam F Callable argument type.
 * @tparam Args Invocation argument types.
 */
template<typename F, typename... Args>
using invoke_expression_t = expression_<std::decay_t<F>, make_deferred_t<Args>...>;

/**
 * @brief Checks whether constructing a deferred invocation cannot throw.
 * @tparam F Callable argument type.
 * @tparam Args Invocation argument types.
 * @return `true` if storing the callable and arguments cannot throw; `false` otherwise.
 */
template<typename F, typename... Args>
consteval bool invoke_is_nothrow()
{
  if constexpr (deferred_operand<F>)
  {
    return std::is_nothrow_constructible_v<make_deferred_t<F>, F&&>;
  }
  else
  {
    return std::is_nothrow_constructible_v<invoke_expression_t<F, Args...>, F&&, Args&&...>;
  }
}

} // namespace detail

/**
 * @brief Invokes the callable object @p f with parameters @p args....
 *
 * If @p args... are not @c deferred objects, they are transformed into
 * @ref constant objects.
 *
 * @tparam F Type of the callable object.
 * @tparam Args Types of the parameters.
 * @param f The callable object.
 * @param args The parameters to pass to the callable object.
 * @return An expression representing the invocation.
 */
template<typename F, typename... Args>
[[nodiscard]] constexpr auto
invoke(F&& f, Args&&... args) noexcept(detail::invoke_is_nothrow<F, Args...>())
{
  if constexpr (deferred_operand<F>)
  {
    // A node is stored as any operand is: a variable or a std::ref is referred to, a
    // named node that owns state is rejected, anything else is copied or moved in.
    static_assert(sizeof...(Args) == 0);
    return make_deferred_t<F>(std::forward<F>(f));
  }
  else
  {
    return detail::invoke_expression_t<F, Args...>(std::forward<F>(f), std::forward<Args>(args)...);
  }
}

} // namespace deferred

#endif

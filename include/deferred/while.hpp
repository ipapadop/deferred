// SPDX-FileCopyrightText: 2019-2026 Yiannis Papadopoulos <giannis.papadopoulos@gmail.com>
// SPDX-License-Identifier: MIT

#ifndef DEFERRED_WHILE_HPP
#define DEFERRED_WHILE_HPP

#include <tuple>
#include <type_traits>
#include <utility>

#include "concepts.hpp"
#include "detail/is_nothrow_visitable.hpp"
#include "detail/no_unique_address.hpp"
#include "evaluate.hpp"
#include "expression.hpp"
#include "type_traits/expression_visitor.hpp"

namespace deferred {

/**
 * @brief A deferred while loop that evaluates @p BodyExpression while
 * @p ConditionExpression evaluates to @c true.
 *
 * @tparam ConditionExpression Type of the condition expression.
 * @tparam BodyExpression Type of the body expression.
 */
template<deferred_expression ConditionExpression, deferred_expression BodyExpression>
class while_expression
{
public:
  using subexpression_types = std::tuple<ConditionExpression, BodyExpression>;

  /// @brief Result type of the loop.
  using result_type = void;

private:
  DEFERRED_NO_UNIQUE_ADDRESS ConditionExpression m_condition;
  DEFERRED_NO_UNIQUE_ADDRESS BodyExpression m_body;

public:
  /**
   * @brief Constructs a while_expression.
   * @tparam Condition Type of the condition expression.
   * @tparam Body Type of the body expression.
   * @param condition The condition expression.
   * @param body The body expression.
   */
  template<typename Condition, typename Body>
  constexpr explicit while_expression(Condition&& condition, Body&& body) noexcept(
    std::is_nothrow_constructible_v<ConditionExpression, Condition&&>
    && std::is_nothrow_constructible_v<BodyExpression, Body&&>) :
    m_condition(std::forward<Condition>(condition)), m_body(std::forward<Body>(body))
  { }

  /// @brief Evaluates the while loop.
  constexpr void operator()() const noexcept(noexcept(static_cast<bool>(evaluate_ref(m_condition)))
                                             && noexcept(evaluate_ref(m_body)))
  {
    while (evaluate_ref(m_condition))
    {
      evaluate_ref(m_body);
    }
  }

  /// @copydoc while_expression::operator()() const
  constexpr void operator()() noexcept(noexcept(static_cast<bool>(evaluate_ref(m_condition)))
                                       && noexcept(evaluate_ref(m_body)))
  {
    while (evaluate_ref(m_condition))
    {
      evaluate_ref(m_body);
    }
  }

  /**
   * @brief Evaluates the expression.
   *
   * A named spelling of @c operator().
   *
   * @return The result of calling the expression.
   */
  constexpr decltype(auto) eval() const noexcept(noexcept((*this)()))
  {
    return (*this)();
  }

  /// @copydoc while_expression::eval() const
  constexpr decltype(auto) eval() noexcept(noexcept((*this)()))
  {
    return (*this)();
  }

  /**
   * @brief Returns references to the subexpressions.
   * @return A @c std::tuple of references, in @c subexpression_types order.
   */
  [[nodiscard]] constexpr auto subexpressions() const noexcept
  {
    return std::forward_as_tuple(m_condition, m_body);
  }

  /**
   * @brief Visits the while expression with a visitor.
   * @tparam Visitor The type of the visitor.
   * @param v The visitor.
   * @param nesting The nesting level.
   */
  template<typename Visitor>
    requires expression_visitor<Visitor, while_expression>
  constexpr void visit(Visitor&& v, std::size_t nesting = 0) const
    noexcept(detail::is_nothrow_visitable_v<Visitor, while_expression, subexpression_types>)
  {
    v(*this, nesting);
    m_condition.visit(v, nesting + 1);
    m_body.visit(v, nesting + 1);
  }
};

/**
 * @brief A builder for a while loop awaiting its body expression.
 * @tparam ConditionExpression Type of the condition expression.
 */
template<deferred_expression ConditionExpression>
class while_builder
{
  DEFERRED_NO_UNIQUE_ADDRESS ConditionExpression m_condition;

public:
  /**
   * @brief Constructs a while_builder.
   * @tparam Condition Type of the condition expression.
   * @param condition The condition expression awaiting a body expression.
   */
  template<typename Condition>
    requires(!std::is_same_v<std::remove_cvref_t<Condition>, while_builder>)
  constexpr explicit while_builder(Condition&& condition) noexcept(
    std::is_nothrow_constructible_v<ConditionExpression, Condition&&>) :
    m_condition(std::forward<Condition>(condition))
  { }

  /**
   * @brief Completes the loop with its body expression.
   * @tparam BodyExpression Type of the body expression.
   * @param body The body expression.
   * @return A @ref while_expression capturing the condition and body.
   */
  template<typename BodyExpression>
  [[nodiscard]] constexpr auto do_(BodyExpression&& body) && //
    noexcept(std::is_nothrow_constructible_v<
             while_expression<ConditionExpression, make_deferred_t<BodyExpression>>,
             ConditionExpression&&,
             BodyExpression&&>)
  {
    using body_expression = make_deferred_t<BodyExpression>;
    return while_expression<ConditionExpression, body_expression>(
      std::forward<ConditionExpression>(m_condition),
      std::forward<BodyExpression>(body));
  }

  /// @copydoc do_
  template<typename BodyExpression>
  [[nodiscard]] constexpr auto do_(BodyExpression&& body) const& //
    noexcept(std::is_nothrow_constructible_v<
             while_expression<ConditionExpression, make_deferred_t<BodyExpression>>,
             ConditionExpression const&,
             BodyExpression&&>)
  {
    using body_expression = make_deferred_t<BodyExpression>;
    return while_expression<ConditionExpression, body_expression>(
      m_condition,
      std::forward<BodyExpression>(body));
  }
};

/**
 * @brief Starts a @c deferred while loop that runs while @p condition is @c true.
 *
 * Example:
 * @code
 * auto ex = while_(cond).do_(body);
 * @endcode
 *
 * @tparam ConditionExpression Type of the condition expression.
 * @param condition The condition expression.
 * @return A @ref while_builder awaiting the body expression.
 */
template<condition ConditionExpression>
[[nodiscard]] constexpr auto while_(ConditionExpression&& condition) noexcept(
  std::is_nothrow_constructible_v<make_deferred_t<ConditionExpression>, ConditionExpression&&>)
{
  return while_builder<make_deferred_t<ConditionExpression>>(
    std::forward<ConditionExpression>(condition));
}

} // namespace deferred

#endif

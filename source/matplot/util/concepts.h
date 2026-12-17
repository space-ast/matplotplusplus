//
// Created by Alan Freitas on 2020-07-03.
//

#ifndef MATPLOTPLUSPLUS_CONCEPTS_H
#define MATPLOTPLUSPLUS_CONCEPTS_H

#include <matplot/util/handle_types.h>
#include <matplot/util/type_traits.h>
#include <string>

namespace matplot {
    // https://github.com/Neargye/yacppl/blob/master/include/concepts.hpp
    // Fallback to type T if Enable is not void
    template <typename T, typename Enable = void> using type_concept = T;

    // type_concept where Enable is void if C is false
    template <typename T, bool C>
    using TypeConcept = type_concept<T, typename std::enable_if<C>::type>;

    // Keep the enable_if condition in the alias template's own parameter list.
    // If it is hidden inside another alias (like TypeConcept above), MSVC 19.00
    // (v140) fails to treat the invalid substitution as a SFINAE failure when
    // matching constrained function template overloads. Putting the defaulted
    // enable_if parameter here works on both v140 and newer MSVC versions,
    // while still allowing T to be deduced from the function arguments.

    // TypeConcept where C is true only if T is RValue
    template <typename T,
              typename std::enable_if<
                  std::is_rvalue_reference<T>::value &&
                      !std::is_const<
                          typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using RValue = T &&;

    // TypeConcept where C is true only if T is Const
    template <typename T,
              typename std::enable_if<
                  std::is_const<typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using Const = T;

    // TypeConcept where C is true only if T is NotConst
    template <typename T,
              typename std::enable_if<
                  !std::is_const<typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using NotConst = T;

    // TypeConcept where C is true only if T is Arithmetic
    template <typename T,
              typename std::enable_if<
                  std::is_arithmetic<
                      typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using Arithmetic = T;

    // TypeConcept where C is true only if T is Integral
    template <typename T,
              typename std::enable_if<
                  std::is_integral<
                      typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using Integral = T;

    // TypeConcept where C is true only if T is Pointer
    template <typename T,
              typename std::enable_if<
                  std::is_pointer<
                      typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using Pointer = T;

    // TypeConcept where C is true only if T is Trivial
    template <typename T,
              typename std::enable_if<
                  std::is_trivial<
                      typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using Trivial = T;

    // TypeConcept where C is true only if T is TriviallyCopyable
    template <typename T,
              typename std::enable_if<
                  std::is_trivially_copyable<
                      typename std::remove_reference<T>::type>::value,
                  int>::type = 0>
    using TriviallyCopyable = T;

    // TypeConcept where C is true only if T is String
    template <typename T,
              typename std::enable_if<
                  std::is_same<typename std::decay<T>::type,
                               std::string>::value,
                  int>::type = 0>
    using String = T;

    // TypeConcept where C is true only if T is NotString
    template <typename T,
              typename std::enable_if<
                  !std::is_same<typename std::decay<T>::type,
                                std::string>::value,
                  int>::type = 0>
    using NotString = T;

    // TypeConcept where C is true only if T is NotString
    template <typename T,
              typename std::enable_if<
                  !std::is_convertible<typename std::decay<T>::type,
                                       std::string>::value,
                  int>::type = 0>
    using NotStringConvertible = T;

    class figure_type;
    // TypeConcept where C is true only if T is FigureHandle
    template <typename T,
              typename std::enable_if<
                  std::is_same<typename std::decay<T>::type,
                               std::shared_ptr<class figure_type>>::value,
                  int>::type = 0>
    using FigureHandle = T;

    // TypeConcept where C is true only if T is NotFigureHandle
    template <typename T,
              typename std::enable_if<
                  !std::is_same<typename std::decay<T>::type,
                                std::shared_ptr<class figure_type>>::value,
                  int>::type = 0>
    using NotFigureHandle = T;

    // TypeConcept where C is true only if T is Iterable
    template <typename T,
              typename std::enable_if<
                  is_iterable<typename std::decay<T>::type>::value,
                  int>::type = 0>
    using Iterable = T;

    // TypeConcept where C is true only if T is IterableValues
    template <typename T,
              typename std::enable_if<
                  is_iterable_value<typename std::decay<T>::type>::value,
                  int>::type = 0>
    using IterableValues = T;

    // TypeConcept where C is true only if T is IterablePair
    template <typename T,
              typename std::enable_if<
                  is_iterable_pair<typename std::decay<T>::type>::value,
                  int>::type = 0>
    using IterablePairs = T;

    // TypeConcept where C is true only if T is IterableIterables
    template <typename T,
              typename std::enable_if<
                  is_iterable_iterable<typename std::decay<T>::type>::value,
                  int>::type = 0>
    using IterableIterables = T;

    // TypeConcept where C is true only if T is not an axes handle
    template <typename T,
              typename std::enable_if<
                  !std::is_same<typename std::decay<T>::type,
                                axes_handle>::value,
                  int>::type = 0>
    using NotAxesHandle = T;

    // TypeConcept where C is true only if T is an initializer list
    template <typename T,
              typename std::enable_if<is_initializer_list<T>::value,
                                      int>::type = 0>
    using InitializerList = T;

    // TypeConcept where C is true only if T is not an initializer list
    template <typename T,
              typename std::enable_if<!is_initializer_list<T>::value,
                                      int>::type = 0>
    using NotInitializerList = T;

    // TypeConcept where C is true only if T is a vector
    template <typename T,
              typename std::enable_if<is_vector<T>::value, int>::type = 0>
    using Vector = T;

    // TypeConcept where C is true only if T is not a vector
    template <typename T,
              typename std::enable_if<is_vector<T>::value, int>::type = 0>
    using NotVector = T;

    // TypeConcept where C is true only if T is a pair
    template <typename T,
              typename std::enable_if<is_pair<T>::value, int>::type = 0>
    using Pair = T;

    // TypeConcept where C is true only if T is not a pair
    template <typename T,
              typename std::enable_if<is_pair<T>::value, int>::type = 0>
    using NotPair = T;

} // namespace matplot

#endif // MATPLOTPLUSPLUS_CONCEPTS_H

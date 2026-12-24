#pragma once

#include <type_traits>

#define template_require_arithmetic(T) \
    static_assert(std::is_arithmetic_v<T>, \
                  #T " must be an arithmetic type")

#define template_require_floating_point(T) \
    static_assert(std::is_floating_point_v<T>, \
                  #T " must be a floating-point type")

#ifndef __INLINING__
#define __INLINING__ 1
#endif


// Inlining in statement-level
#if __INLINING__
    #if defined(__clang__)
        #define inlining [[clang::always_inline]]
    #else
        #define inlining
    #endif
#else
    #define inlining
#endif
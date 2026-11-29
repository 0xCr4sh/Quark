/**
 * @file SyntaxException.h
 * @brief Brief explaination goes here...
 * @details Detailed explaination goes here...
 *
 * @author ridham
 * @date 2026-11-29
 *
 * @bug No known bugs
 *
 * @copyright (c) 2026
 */

#ifndef QUARK_SYNTAXEXCEPTION_H
#define QUARK_SYNTAXEXCEPTION_H

#include <stdexcept>

namespace quark {
    class InvalidSyntaxException final : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
    };
} // quark

#endif //QUARK_SYNTAXEXCEPTION_H

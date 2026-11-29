
/**
 * @file Token.h
 * @brief Defines token types and token representation for the Quark compiler.
 *
 * @details
 * This file provides the fundamental data structures used to represent
 * lexical tokens throughout the Quark compiler.
 *
 * It defines:
 * - TokenType: An enumeration of all recognized token categories,
 *   including literals, identifiers, keywords, operators, and punctuation.
 * - Token: A structure representing an individual token, containing its
 *   type and optional associated textual value.
 * - Formatting and stream output support for readable token representations.
 *
 * The header also provides utility functions for converting token types
 * into readable strings and querying token categories.
 *
 * @note Requires C++20 or later for std::format support.
 *
 * @see Lexer.h
 *
 * @author Ridham
 * @date 2026-11-29
 *
 * @bug No known bugs
 *
 * @copyright (c) 2026
 */

#ifndef QUARK_TOKEN_H
#define QUARK_TOKEN_H

#include <cstdint>
#include <format>
#include <string>
#include <string_view>

/**
 * @namespace quark
 * @brief Contains the core components of the Quark compiler.
 */
namespace quark {

    /**
     * @enum TokenType
     * @brief Represents the different categories of lexical tokens.
     *
     * @details
     * Each enumerator identifies a specific kind of token recognized by
     * the Quark lexer.
     *
     * Token types are grouped into the following categories:
     * - General tokens: Invalid, Identifier, and literal types.
     * - Keywords: Language keywords and built-in type names.
     * - Arithmetic operators: Mathematical operations.
     * - Comparison operators: Relational comparisons.
     * - Logical operators: Boolean logic operations.
     * - Bitwise operators: Bit-level operations and shifts.
     * - Assignment operators: Assignment and compound assignment.
     * - Delimiters: Parentheses, braces, and brackets.
     * - Punctuation: Separators and other syntactic symbols.
     * - Special tokens: EndOfFile.
     *
     * @note The underlying type is uint16_t.
     */
    enum class TokenType : uint16_t {
        Invalid = 0,
        Identifier,
        IntLiteral,
        FloatLiteral,
        StringLiteral,
        CharacterLiteral,
        BooleanLiteral,

        // Keywords
        KwIf,
        KwElif,
        KwElse,
        KwWhile,
        KwFor,
        KwReturn,
        KwBreak,
        KwContinue,

        KwI8,
        KwI16,
        KwI32,
        KwI64,
        KwU8,
        KwU16,
        KwU32,
        KwU64,
        KwF32,
        KwF64,
        KwChar,
        KwBool,
        KwVoid,

        // Arithmetic operators
        Plus,
        Minus,
        Multiply,
        Divide,
        Modulo,
        Increment,
        Decrement,

        // Comparison operators
        Equal,
        NotEqual,
        Less,
        Greater,
        LessEqual,
        GreaterEqual,

        // Logical operators
        LogicalAnd,
        LogicalOr,
        LogicalNot,

        // Bitwise operators
        BitwiseAnd,
        BitwiseOr,
        BitwiseXor,
        BitwiseNot,
        LeftShift,
        RightShift,

        // Assignment operators
        Assign,
        PlusAssign,
        MinusAssign,
        MultiplyAssign,
        DivideAssign,
        ModuloAssign,
        AndAssign,
        OrAssign,
        XorAssign,
        LeftShiftAssign,
        RightShiftAssign,

        // Delimiters
        LeftParen,
        RightParen,
        LeftBrace,
        RightBrace,
        LeftBracket,
        RightBracket,

        // Punctuation
        Semicolon,
        Comma,
        Dot,
        Colon,
        Question,
        Arrow,
        ScopeResolution,

        // Special
        EndOfFile
    };

    /**
     * @brief Converts a token type into its readable string representation.
     *
     * @param type The token type to convert.
     *
     * @return A string view containing the name associated with the
     *         specified token type, or "UNKNOWN" if the type is not
     *         recognized.
     *
     * @note This function does not allocate memory.
     */
    constexpr std::string_view toString(TokenType type) noexcept {
        switch (type)
        {
            case TokenType::Invalid:             return "INVALID";
            case TokenType::Identifier:          return "IDENTIFIER";
            case TokenType::IntLiteral:          return "INT_LITERAL";
            case TokenType::FloatLiteral:        return "FLOAT_LITERAL";
            case TokenType::StringLiteral:       return "STRING_LITERAL";
            case TokenType::CharacterLiteral:    return "CHARACTER_LITERAL";
            case TokenType::BooleanLiteral:      return "BOOLEAN_LITERAL";

            // Keywords
            case TokenType::KwIf:                return "KW_IF";
            case TokenType::KwElif:              return "KW_ELIF";
            case TokenType::KwElse:              return "KW_ELSE";
            case TokenType::KwWhile:             return "KW_WHILE";
            case TokenType::KwFor:               return "KW_FOR";
            case TokenType::KwReturn:            return "KW_RETURN";
            case TokenType::KwBreak:             return "KW_BREAK";
            case TokenType::KwContinue:          return "KW_CONTINUE";

            case TokenType::KwI8:                return "KW_I8";
            case TokenType::KwI16:               return "KW_I16";
            case TokenType::KwI32:               return "KW_I32";
            case TokenType::KwI64:               return "KW_I64";
            case TokenType::KwU8:                return "KW_U8";
            case TokenType::KwU16:               return "KW_U16";
            case TokenType::KwU32:               return "KW_U32";
            case TokenType::KwU64:               return "KW_U64";
            case TokenType::KwF32:               return "KW_F32";
            case TokenType::KwF64:               return "KW_F64";
            case TokenType::KwChar:              return "KW_CHAR";
            case TokenType::KwBool:              return "KW_BOOL";
            case TokenType::KwVoid:              return "KW_VOID";

            // Arithmetic operators
            case TokenType::Plus:               return "PLUS";
            case TokenType::Minus:              return "MINUS";
            case TokenType::Multiply:           return "MULTIPLY";
            case TokenType::Divide:             return "DIVIDE";
            case TokenType::Modulo:             return "MODULO";
            case TokenType::Increment:          return "INCREMENT";
            case TokenType::Decrement:          return "DECREMENT";

            // Comparison operators
            case TokenType::Equal:              return "EQUAL";
            case TokenType::NotEqual:           return "NOT_EQUAL";
            case TokenType::Less:               return "LESS";
            case TokenType::Greater:            return "GREATER";
            case TokenType::LessEqual:           return "LESS_EQUAL";
            case TokenType::GreaterEqual:        return "GREATER_EQUAL";

            // Logical operators
            case TokenType::LogicalAnd:          return "LOGICAL_AND";
            case TokenType::LogicalOr:           return "LOGICAL_OR";
            case TokenType::LogicalNot:          return "LOGICAL_NOT";

            // Bitwise operators
            case TokenType::BitwiseAnd:          return "BITWISE_AND";
            case TokenType::BitwiseOr:           return "BITWISE_OR";
            case TokenType::BitwiseXor:          return "BITWISE_XOR";
            case TokenType::BitwiseNot:          return "BITWISE_NOT";
            case TokenType::LeftShift:           return "LEFT_SHIFT";
            case TokenType::RightShift:          return "RIGHT_SHIFT";

            // Assignment operators
            case TokenType::Assign:              return "ASSIGN";
            case TokenType::PlusAssign:          return "PLUS_ASSIGN";
            case TokenType::MinusAssign:         return "MINUS_ASSIGN";
            case TokenType::MultiplyAssign:      return "MULTIPLY_ASSIGN";
            case TokenType::DivideAssign:        return "DIVIDE_ASSIGN";
            case TokenType::ModuloAssign:        return "MODULO_ASSIGN";
            case TokenType::AndAssign:           return "AND_ASSIGN";
            case TokenType::OrAssign:            return "OR_ASSIGN";
            case TokenType::XorAssign:           return "XOR_ASSIGN";
            case TokenType::LeftShiftAssign:     return "LEFT_SHIFT_ASSIGN";
            case TokenType::RightShiftAssign:    return "RIGHT_SHIFT_ASSIGN";

            // Delimiters
            case TokenType::LeftParen:           return "LEFT_PAREN";
            case TokenType::RightParen:          return "RIGHT_PAREN";
            case TokenType::LeftBrace:           return "LEFT_BRACE";
            case TokenType::RightBrace:          return "RIGHT_BRACE";
            case TokenType::LeftBracket:         return "LEFT_BRACKET";
            case TokenType::RightBracket:        return "RIGHT_BRACKET";

            // Punctuation
            case TokenType::Semicolon:           return "SEMICOLON";
            case TokenType::Comma:               return "COMMA";
            case TokenType::Dot:                 return "DOT";
            case TokenType::Colon:               return "COLON";
            case TokenType::Question:            return "QUESTION";
            case TokenType::Arrow:               return "ARROW";
            case TokenType::ScopeResolution:     return "SCOPE_RESOLUTION";

            // Special
            case TokenType::EndOfFile:           return "EOF";

            default:                             return "UNKNOWN";
        }
    }

    /**
     * @brief Writes a token type to an output stream.
     *
     * @param os The output stream.
     * @param type The token type to write.
     *
     * @return A reference to the output stream.
     *
     * @details
     * Uses toString() to obtain the readable representation of the
     * specified token type.
     */
    inline std::ostream& operator<<(std::ostream& os, TokenType type) {
        return os << toString(type);
    }

} // namespace quark

/**
 * @brief Provides std::format support for quark::TokenType.
 *
 * @details
 * Inherits from std::formatter<std::string_view> and formats a TokenType
 * using its string representation obtained through quark::toString().
 */
template <>
struct std::formatter<quark::TokenType> : std::formatter<std::string_view> {
    auto format(quark::TokenType type, std::format_context& ctx) const {
        return std::formatter<std::string_view>::format(quark::toString(type), ctx);
    }
};

namespace quark {

    /**
     * @struct Token
     * @brief Represents an individual lexical token.
     *
     * @details
     * A token stores the category of a lexical element and its associated
     * textual value, if applicable.
     *
     * The lexer produces tokens, which are subsequently consumed by
     * the parser and other compiler stages.
     *
     * @note Tokens do not currently store source location information.
     */
    struct Token {

        /** @brief The category of this token. Defaults to Invalid. */
        TokenType type = TokenType::Invalid;

        /**
         * @brief The textual value associated with this token.
         *
         * @details
         * Stores the token's lexeme or interpreted textual content,
         * depending on the token type. May be empty for tokens that
         * do not require an associated value.
         */
        std::string value;

        /**
         * @brief Checks whether this token has the specified type.
         *
         * @param k The token type to compare against.
         *
         * @return True if the token's type matches k; otherwise, false.
         */
        constexpr bool is(const TokenType k) const noexcept {
            return type == k;
        }

        /**
         * @brief Checks whether this token does not have the specified type.
         *
         * @param k The token type to compare against.
         *
         * @return True if the token's type differs from k; otherwise, false.
         */
        constexpr bool isNot(const TokenType k) const noexcept {
            return type != k;
        }

        /**
         * @brief Checks whether this token matches any of the specified types.
         *
         * @tparam Kinds Types of the supplied token type arguments.
         *
         * @param kinds Token types to compare against.
         *
         * @return True if the token's type matches at least one supplied
         *         type; otherwise, false.
         *
         * @note Uses a fold expression to perform the comparisons.
         */
        template <typename... Kinds>
        constexpr bool isOneOf(Kinds... kinds) const noexcept {
            return ((type == kinds) || ...);
        }

        /**
         * @brief Converts this token into a readable string representation.
         *
         * @return A formatted string containing the token type and,
         *         when available, its associated value.
         *
         * @details
         * Produces one of the following representations:
         * - Without a value: [Token(type=IDENTIFIER)]
         * - With a value: [Token(type=IDENTIFIER | value="example")]
         */
        std::string toString() const {
            if (value.empty())
                return std::format("[Token(type={})]", type);

            return std::format("[Token(type={} | value=\"{}\")]", type, value);
        }
    };

    /**
     * @brief Writes a token to an output stream.
     *
     * @param os The output stream.
     * @param token The token to write.
     *
     * @return A reference to the output stream.
     *
     * @details
     * Uses Token::toString() to produce the token's readable representation.
     */
    inline std::ostream& operator<<(std::ostream& os, const Token& token) {
        return os << token.toString();
    }

} // namespace quark

/**
 * @brief Provides std::format support for quark::Token.
 *
 * @details
 * Inherits from std::formatter<std::string_view> and formats a Token
 * using its Token::toString() representation.
 */
template <>
struct std::formatter<quark::Token> : std::formatter<std::string_view> {
    auto format(const quark::Token& token, std::format_context& ctx) const {
        return std::formatter<std::string_view>::format(token.toString(), ctx);
    }
};

#endif // QUARK_TOKEN_H
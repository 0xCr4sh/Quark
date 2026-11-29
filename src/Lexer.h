
/**
 * @file Lexer.h
 * @brief Declares the lexical analyzer for the Quark programming language.
 *
 * @details
 * The Lexer class converts raw source code into a sequence of tokens that
 * can be consumed by subsequent compiler stages, such as parsing.
 *
 * It scans the source character by character, identifying keywords,
 * identifiers, literals, operators, symbols, comments, and whitespace.
 *
 * The lexer does not own the source buffer. It stores a std::string_view
 * referencing the provided source, which must remain valid for the
 * lifetime of the Lexer instance.
 *
 * @see Token.h
 * @see Lexer.cpp
 *
 * @author Ridham
 * @date 2026-11-29
 *
 * @bug No known bugs
 *
 * @copyright (c) 2026
 */

#ifndef QUARK_LEXER_H
#define QUARK_LEXER_H

#include <vector>
#include <string>
#include "Token.h"

namespace quark {

    /**
     * @class Lexer
     * @brief Converts source code into a sequence of tokens.
     *
     * @details
     * Maintains a position within the source buffer and provides
     * functionality for recognizing and extracting individual tokens.
     *
     * The lexer processes the source from beginning to end and produces
     * an EndOfFile token once all input has been consumed.
     */
    class Lexer {
    public:

        /**
         * @brief Constructs a lexer for the specified source code.
         *
         * @param source The source code to tokenize.
         *
         * @note The lexer does not take ownership of the source.
         *       The underlying character data must remain valid while
         *       the lexer is in use.
         */
        explicit Lexer(std::string_view source);

        /**
         * @brief Tokenizes the entire source buffer.
         *
         * @return A vector containing the tokens extracted from the source,
         *         terminated by an EndOfFile token.
         *
         * @throws InvalidSyntaxException If an invalid or malformed
         *         lexical construct is encountered.
         */
        std::vector<Token> Tokenize();

    private:

        /**
         * @brief Returns the character at the specified lookahead offset.
         *
         * @param offset Number of characters ahead of the current position.
         *               Defaults to zero (the current character).
         *
         * @return The requested character, or '\0' if the position is
         *         outside the source buffer.
         */
        [[nodiscard]] inline char Peek(size_t offset = 0) const;

        /**
         * @brief Consumes and returns the current character.
         *
         * @return The character at the current position.
         *
         * @note Assumes the lexer is not at the end of the source.
         */
        inline char Advance();

        /**
         * @brief Checks whether the end of the source has been reached.
         *
         * @return True if all source characters have been consumed;
         *         otherwise, false.
         */
        [[nodiscard]] inline bool IsAtEnd() const;

        /**
         * @brief Matches and consumes an expected character.
         *
         * @param expected The character to match.
         *
         * @return True if the character matched and was consumed;
         *         otherwise, false.
         */
        bool Match(char expected);

        /**
         * @brief Matches and consumes an expected character sequence.
         *
         * @param expected The character sequence to match.
         *
         * @return True if the sequence matched and was consumed;
         *         otherwise, false.
         */
        bool MatchToken(std::string_view expected);

        /**
         * @brief Skips consecutive whitespace characters.
         */
        void SkipWhitespace();

        /**
         * @brief Checks whether the current character is whitespace.
         *
         * @return True if the current character is whitespace;
         *         otherwise, false.
         */
        [[nodiscard]] inline bool IsWhitespace() const;

        /**
         * @brief Skips a single-line or multi-line comment.
         *
         * @throws InvalidSyntaxException If a multi-line comment
         *         is not terminated.
         */
        void SkipComment();

        /**
         * @brief Checks whether the current character starts a valid symbol.
         *
         * @return True if the current character can begin a symbol or
         *         operator token; otherwise, false.
         */
        [[nodiscard]] bool IsSymbol() const;

        /**
         * @brief Checks whether the current position starts a comment.
         *
         * @return True if the current character sequence begins a
         *         supported comment; otherwise, false.
         */
        [[nodiscard]] bool IsComment() const;

        /**
         * @brief Scans an identifier or keyword.
         *
         * @return The resulting identifier or keyword token.
         */
        Token ScanIdentifier();

        /**
         * @brief Scans and validates a numeric literal.
         *
         * @return An integer or floating-point literal token.
         *
         * @throws InvalidSyntaxException If the numeric literal is malformed
         *         or uses an unsupported precision.
         */
        Token ScanNumber();

        /**
         * @brief Scans a string literal.
         *
         * @return The resulting string literal token.
         *
         * @throws InvalidSyntaxException If the string literal is unterminated.
         */
        Token ScanString();

        /**
         * @brief Scans a character literal.
         *
         * @return The resulting character literal token.
         *
         * @throws InvalidSyntaxException If the character literal is malformed.
         */
        Token ScanCharacter();

        /**
         * @brief Scans an operator or punctuation symbol.
         *
         * @return The resulting symbol token.
         */
        Token ScanSymbol();

        /**
         * @brief Determines whether an identifier represents a keyword.
         *
         * @param identifier The identifier to classify.
         *
         * @return The corresponding keyword token type, or
         *         TokenType::Identifier if it is not a keyword.
         */
        static TokenType IdentifyKeyword(std::string_view identifier);

        /**
         * @brief Determines the token type corresponding to a symbol.
         *
         * @param value The symbol or operator to classify.
         *
         * @return The corresponding symbol token type.
         */
        static TokenType IdentifySymbol(std::string_view value);

        /** @brief Non-owning view of the source code being tokenized. */
        std::string_view m_Source;

        /** @brief Current character position within the source buffer. */
        size_t m_Position = 0;
    };

} // namespace quark

#endif // QUARK_LEXER_H

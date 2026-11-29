/**
* @file Lexer.cpp
 * @brief Implements the lexical analyzer for the Quark programming language.
 *
 * @details
 * This file contains the implementation of the Lexer class, responsible for
 * converting raw source code into a sequence of tokens.
 *
 * The lexer scans the source code character by character and identifies
 * different lexical elements, including:
 * - Keywords and identifiers.
 * - Integer and floating-point literals.
 * - String and character literals.
 * - Operators and punctuation symbols.
 * - Whitespace and comments.
 *
 * The lexer provides helper methods for character inspection, advancing
 * through the source, matching character sequences, and scanning individual
 * token types.
 *
 * Invalid or malformed lexical constructs are reported through
 * InvalidSyntaxException.
 *
 * Tokenization continues until the end of the source is reached, at which
 * point an EndOfFile token is appended to the resulting token sequence.
 *
 * @note The lexer operates on a std::string_view and does not own the
 *       underlying source buffer. The source must remain valid throughout
 *       the lifetime of the Lexer instance.
 *
 * @see Lexer.h
 * @see Token.h
 *
 * @author Ridham
 * @date 2026-11-29
 *
 * @copyright (c) 2026
 */

#include "Lexer.h"
#include "InvalidSyntaxException.h"
#include <algorithm>
#include <cctype>

namespace quark {
    Lexer::Lexer(std::string_view source)
        : m_Source(source) {}

    inline char Lexer::Peek(size_t offset) const
    {
        if (m_Position >= m_Source.size() ||
            offset >= m_Source.size() - m_Position)
        {
            return '\0';
        }

        return m_Source[m_Position + offset];
    }

    inline char Lexer::Advance()
    {
        return m_Source[m_Position++];
    }

    void Lexer::SkipWhitespace()
    {
        while (!IsAtEnd()) {
            if (const char c = Peek(); c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                Advance();
            } // if
            else {
                break;
            } // else
        } // while

    }

    inline bool Lexer::IsWhitespace() const {
        const char c = Peek();
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }

    void Lexer::SkipComment()
    {
        Advance(); // consume /

        if (const char type = Advance(); type == '/') {
            while (!IsAtEnd() && !Match('\n'))
                Advance();
        }
        else if (type == '*') {
            while (!IsAtEnd()) {
                if (MatchToken("*/"))
                    return;

                Advance();
            }

            throw InvalidSyntaxException("Unterminated comment");
        }
    }

    inline bool Lexer::IsAtEnd() const {
        return m_Position >= m_Source.length();
    }

    bool Lexer::MatchToken(std::string_view expected) {
        if (m_Source.substr(m_Position).starts_with(expected)) {
            m_Position += expected.size();
            return true;
        }

        return false;
    }

    bool Lexer::Match(char expected)
    {
        if (Peek() != expected)
            return false;

        Advance();
        return true;
    }

    Token Lexer::ScanNumber()
    {
        std::string value;

        auto c = static_cast<unsigned char>(Peek());
        while (std::isdigit(c) || c == '.' || c == 'f')
        {
            value.push_back(Advance());
            c = static_cast<unsigned char>(Peek());
        }

        if (const auto next = static_cast<unsigned char>(Peek()); std::isalpha(next) || next == '_')
            throw InvalidSyntaxException("Invalid numeric literal.");

        const std::ptrdiff_t point_count = std::ranges::count(value, '.');
        const std::ptrdiff_t f_count = std::ranges::count(value, 'f');

        const std::size_t point_pos = value.find('.');
        const std::size_t f_pos = value.find('f');

        if (point_count > 1 || f_count > 1)
            throw InvalidSyntaxException("Invalid syntax.");

        if (!point_count && !f_count)
            return {
            .type = TokenType::IntLiteral,
            .value = value
        };

        if ((!point_count && f_count) ||
            (point_count && (point_pos == 0 || point_pos == value.length() - 1)) ||
            (f_count && f_pos != value.length() - 3))
        {
            throw InvalidSyntaxException("Invalid syntax.");
        }

        if (f_count) {
            const std::string precision = value.substr(f_pos + 1, 2);

            if (precision != "32" && precision != "64")
                throw InvalidSyntaxException("Invalid float precision.");
        }
        else {
            value += "f64";
        }

        return {
            .type = TokenType::FloatLiteral,
            .value = value
        };
    }

    Token Lexer::ScanString() {
        std::string str;
        Advance(); // consume opening quote

        while (!IsAtEnd() && Peek() != '"') {
            str.push_back(Advance());
        }
        if (IsAtEnd())
            throw InvalidSyntaxException("Unterminated string literal");

        Advance(); // consume closing quote

        return {.type = TokenType::StringLiteral, .value = str};
    }

    TokenType Lexer::IdentifyKeyword(std::string_view identifier) {
        if (identifier == "true" || identifier == "false") return TokenType::BooleanLiteral;
        if (identifier == "if")         return TokenType::KwIf;
        if (identifier == "elif")       return TokenType::KwElif;
        if (identifier == "else")       return TokenType::KwElse;
        if (identifier == "while")      return TokenType::KwWhile;
        if (identifier == "for")        return TokenType::KwFor;
        if (identifier == "return")     return TokenType::KwReturn;
        if (identifier == "break")      return TokenType::KwBreak;
        if (identifier == "continue")   return TokenType::KwContinue;
        if (identifier == "i8")         return TokenType::KwI8;
        if (identifier == "i16")        return TokenType::KwI16;
        if (identifier == "i32")        return TokenType::KwI32;
        if (identifier == "i64")        return TokenType::KwI64;
        if (identifier == "u8")         return TokenType::KwU8;
        if (identifier == "u16")        return TokenType::KwU16;
        if (identifier == "u32")        return TokenType::KwU32;
        if (identifier == "u64")        return TokenType::KwU64;
        if (identifier == "f32")        return TokenType::KwF32;
        if (identifier == "f64")        return TokenType::KwF64;
        if (identifier == "char")       return TokenType::KwChar;
        if (identifier == "bool")       return TokenType::KwBool;
        if (identifier == "void")       return TokenType::KwVoid;

        return TokenType::Identifier;
    }

    Token Lexer::ScanIdentifier() {
        std::string value;
        while (!IsAtEnd()) {
            if (const auto c = static_cast<unsigned char>(Peek()); isalnum(c) || c == '_') {
                value.push_back(Advance());
            }
            else {
                break;
            }
        }
        const TokenType type = IdentifyKeyword(value);
        return {
            .type=type,
            .value = type == TokenType::Identifier || type == TokenType::BooleanLiteral ? value : ""
        };
    }

    bool Lexer::IsSymbol() const {
        char c = Peek();
        switch (c) {
            case '%':
            case '+':
            case '-':
            case '*':
            case '/':
            case '=':
            case '!':
            case '<':
            case '>':
            case '&':
            case '|':
            case '^':
            case '~':
            case '(':
            case ')':
            case '[':
            case ']':
            case '{':
            case '}':
            case ';':
            case ',':
            case '.':
            case ':':
            case '?':
                return true;

            default:
                return false;
        }
    }

    Token Lexer::ScanSymbol()
    {
        // Try three-character operators first.
        if (MatchToken("<<="))
            return {.type = TokenType::LeftShiftAssign};

        if (MatchToken(">>="))
            return {.type = TokenType::RightShiftAssign};

        // Then two-character operators.
        if (MatchToken("++"))
            return {.type = TokenType::Increment};

        if (MatchToken("--"))
            return {.type = TokenType::Decrement};

        if (MatchToken("=="))
            return {.type = TokenType::Equal};

        if (MatchToken("!="))
            return {.type = TokenType::NotEqual};

        if (MatchToken("<="))
            return {.type = TokenType::LessEqual};

        if (MatchToken(">="))
            return {.type = TokenType::GreaterEqual};

        if (MatchToken("&&"))
            return {.type = TokenType::LogicalAnd};

        if (MatchToken("||"))
            return {.type = TokenType::LogicalOr};

        if (MatchToken("<<"))
            return {.type = TokenType::LeftShift};

        if (MatchToken(">>"))
            return {.type = TokenType::RightShift};

        if (MatchToken("+="))
            return {.type = TokenType::PlusAssign};

        if (MatchToken("-="))
            return {.type = TokenType::MinusAssign};

        if (MatchToken("*="))
            return {.type = TokenType::MultiplyAssign};

        if (MatchToken("/="))
            return {.type = TokenType::DivideAssign};

        if (MatchToken("%="))
            return {.type = TokenType::ModuloAssign};

        if (MatchToken("&="))
            return {.type = TokenType::AndAssign};

        if (MatchToken("|="))
            return {.type = TokenType::OrAssign};

        if (MatchToken("^="))
            return {.type = TokenType::XorAssign};

        if (MatchToken("->"))
            return {.type = TokenType::Arrow};

        if (MatchToken("::"))
            return {.type = TokenType::ScopeResolution};

        // Single-character symbols.
        switch (Advance())
        {
            case '+': return {.type = TokenType::Plus};
            case '-': return {.type = TokenType::Minus};
            case '*': return {.type = TokenType::Multiply};
            case '/': return {.type = TokenType::Divide};
            case '%': return {.type = TokenType::Modulo};

            case '=': return {.type = TokenType::Assign};
            case '!': return {.type = TokenType::LogicalNot};

            case '<': return {.type = TokenType::Less};
            case '>': return {.type = TokenType::Greater};

            case '&': return {.type = TokenType::BitwiseAnd};
            case '|': return {.type = TokenType::BitwiseOr};
            case '^': return {.type = TokenType::BitwiseXor};
            case '~': return {.type = TokenType::BitwiseNot};

            case '(': return {.type = TokenType::LeftParen};
            case ')': return {.type = TokenType::RightParen};
            case '[': return {.type = TokenType::LeftBracket};
            case ']': return {.type = TokenType::RightBracket};
            case '{': return {.type = TokenType::LeftBrace};
            case '}': return {.type = TokenType::RightBrace};

            case ';': return {.type = TokenType::Semicolon};
            case ',': return {.type = TokenType::Comma};
            case '.': return {.type = TokenType::Dot};
            case ':': return {.type = TokenType::Colon};
            case '?': return {.type = TokenType::Question};

            default:  return {.type = TokenType::Invalid};
        }
    }

    bool Lexer::IsComment() const {
        const char c = Peek();
        const char c1 = Peek(1);
        return c == '/' && (c1 == '/' || c1 == '*');
    }

    Token Lexer::ScanCharacter() {
        Advance(); // consume opening quote

        if (IsAtEnd() || Peek() == '\'')
            throw InvalidSyntaxException("Empty character literal.");

        const char value = Advance();

        if (IsAtEnd() || !Match('\''))
            throw InvalidSyntaxException("Invalid character literal.");

        return {
            .type = TokenType::CharacterLiteral,
            .value = std::string(1, value)
        };
    }

    std::vector<Token> Lexer::Tokenize() {
        std::vector<Token> tokens;

        while (!IsAtEnd()) {

            const auto c = static_cast<unsigned char>(Peek());

            if (IsWhitespace())
                SkipWhitespace();
            else if (IsComment())
                SkipComment();
            else if (std::isalpha(c) || c == '_')
                tokens.push_back(ScanIdentifier());
            else if (std::isdigit(c))
                tokens.push_back(ScanNumber());
            else if (IsSymbol())
                tokens.push_back(ScanSymbol());
            else if (c == '"')
                tokens.push_back(ScanString());
            else if (c == '\'')
                tokens.push_back(ScanCharacter());
            else
            {
                throw InvalidSyntaxException("Unexpected character");
            }

        }

        tokens.push_back({.type = TokenType::EndOfFile});

        return tokens;
    }
} // quark
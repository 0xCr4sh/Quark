/**
 * @file Compiler.cpp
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

#include "Compiler.h"

#include <string>
#include <sstream>
#include <print>
#include <fstream>
#include "Lexer.h"

namespace quark {
    Compiler::Compiler(const std::filesystem::path& path)
        : m_Path(path) {}

    std::string &Compiler::Compile() {
        LoadFile();

        Lexer lexer(m_Source);
        m_Tokens = lexer.Tokenize();

        ToASM();

        m_Compiled = true;

        return m_AsmSource;
    }

    void Compiler::WriteAsmToFile(const std::filesystem::path &path) {
        if (!m_Compiled) Compile();

        std::ofstream output(path);
        if (!output.is_open()) {
            throw std::runtime_error("Couldn't create asm source file.");
        }

        output << m_AsmSource;

    }

    void Compiler::LoadFile()
    {
        std::ifstream file(m_Path, std::ios::binary);

        if (!file) {
            std::println(stderr, "quark: fatal error: {}: No such file or directory.", m_Path.c_str());
            throw std::runtime_error("Failed to open file or directory.");
        }

        m_Source = {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    }

    void Compiler::ToASM() {
        std::stringstream asm_src("");
        asm_src << "section .text\n" << "global _start\n" << "_start:\n";

        for (size_t i = 0; i < m_Tokens.size(); i++) {

            if (m_Tokens[i].is(TokenType::KwReturn)) {
                asm_src << "\tmov rax, 60\n" << "\tmov rdi, " << m_Tokens[i + 1].value << "\n" << "\tsyscall\n";
            } // if

        } // for

        m_AsmSource = asm_src.str();
    } // ToASM
} // quark
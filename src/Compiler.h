/**
 * @file Compiler.h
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

#ifndef QUARK_COMPILER_H
#define QUARK_COMPILER_H

#include "Token.h"
#include <filesystem>

namespace quark {
    class Compiler {
    public:
        explicit Compiler(const std::filesystem::path& path);
        std::string& Compile();
        void WriteAsmToFile(const std::filesystem::path& path);
    private:
        void LoadFile();
        void ToASM();

        std::string m_Source;
        std::string m_AsmSource;
        const std::filesystem::path m_Path;
        std::vector<Token> m_Tokens = {};
        bool m_Compiled = false;

    };
} // quark

#endif //QUARK_COMPILER_H

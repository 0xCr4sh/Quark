#include <print>
#include <string>
#include <cstdlib>
#include "Compiler.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::println(stderr, "quark: fatal error: Incorrect usage!\nCorrect Usage: quark <input>");

        return EXIT_FAILURE;
    }

    quark::Compiler compiler(argv[1]);
    compiler.WriteAsmToFile("./a.asm");

    if (int assembler_exit_code = std::system("nasm -f elf64 ./a.asm -o ./a.o"); assembler_exit_code)
        std::println(stderr, "Assembler terminated with exit code {}", assembler_exit_code);

    if (int linker_exit_code = std::system("ld ./a.o -o ./a"); linker_exit_code)
        std::println(stderr, "Linker terminated with exit code {}", linker_exit_code);

    return EXIT_SUCCESS;
}
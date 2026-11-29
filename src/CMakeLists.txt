add_executable(quark)

target_sources(quark
        PRIVATE
        main.cpp
        Lexer.cpp
        Compiler.cpp
)

target_precompile_headers(quark PRIVATE
        <vector>
        <cstdint>
        <format>
        <ostream>
        <string>
        <string_view>
        <print>
        <fstream>
        <cstdlib>
        <sstream>
)
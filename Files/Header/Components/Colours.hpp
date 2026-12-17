#pragma once
#include <string_view>

namespace Colour {
    inline constexpr std::string_view Clear  = "\x1b[0m";
    inline constexpr std::string_view Bold   = "\x1b[1m";

    namespace Basic {
        inline constexpr std::string_view f_Black          = "\x1b[30m";
        inline constexpr std::string_view f_Gray           = "\x1b[90m";
        inline constexpr std::string_view f_Red            = "\x1b[31m";
        inline constexpr std::string_view f_Green          = "\x1b[32m";
        inline constexpr std::string_view f_Yellow         = "\x1b[33m";
        inline constexpr std::string_view f_Blue           = "\x1b[34m";
        inline constexpr std::string_view f_Purple         = "\x1b[35m";
        inline constexpr std::string_view f_Cyan           = "\x1b[36m";
        inline constexpr std::string_view f_BrightRed      = "\x1b[91m";
        inline constexpr std::string_view f_BrightGreen    = "\x1b[92m";
        inline constexpr std::string_view f_BrightYellow   = "\x1b[93m";
        inline constexpr std::string_view f_BrightBlue     = "\x1b[94m";
        inline constexpr std::string_view f_BrightMagenta  = "\x1b[95m";
        inline constexpr std::string_view f_BrightCyan     = "\x1b[96m";
        inline constexpr std::string_view b_Red            = "\x1b[41m";
    }
    namespace A256 {
        inline constexpr std::string_view f_LightPink      = "\x1b[38;5;183m";
        inline constexpr std::string_view f_Orange         = "\x1b[38;5;208m";
        inline constexpr std::string_view f_Gold           = "\x1b[38;5;214m";
        inline constexpr std::string_view f_Purple         = "\x1b[38;5;129m";
    }
}
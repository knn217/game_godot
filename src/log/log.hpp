#pragma once

#if defined(DEV_ENABLED)
    #warning "DEV_ENABLED is defined, adding log"
    #define LOG_ENABLED
#elif defined(DEBUG_ENABLED)
    #warning "DEBUG_ENABLED is defined, adding log"
    #define LOG_ENABLED
#else
    #warning "No flag for logging defined, this is a RELEASE build"
#endif


#ifdef LOG_ENABLED
    #include <cstdio>
    #include <format>
    #include <godot_cpp/variant/utility_functions.hpp>

    #define DBG_LOG_STD(fmt, ...) \
        std::printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)

    #define DBG_LOG_GODOT(fmt, ...)                           \
        godot::UtilityFunctions::print("[DEBUG] " fmt "\n", ##__VA_ARGS__)

#else
    #define EMPTY_FUNCTION_CALL(fmt, ...) \
        do {} while (0)

    #define DBG_LOG_STD           EMPTY_FUNCTION_CALL
    #define DBG_LOG_GODOT         EMPTY_FUNCTION_CALL
#endif

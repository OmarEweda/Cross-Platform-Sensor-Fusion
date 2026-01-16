#pragma once

// Detect Platform
#if defined(__QNXNTO__)
    #ifndef PLATFORM_QNX
        #define PLATFORM_QNX
    #endif
#elif defined(__linux__)
    #ifndef PLATFORM_LINUX
        #define PLATFORM_LINUX
    #endif
#else
    #if !defined(PLATFORM_QNX) && !defined(PLATFORM_LINUX)
        #define PLATFORM_UNKNOWN
    #endif
#endif

// Shared constants
#define DEFAULT_LOG_PATH "/var/log/embedded_service.log"
#define DEFAULT_LOG_LEVEL "INFO"
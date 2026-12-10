// log.h — тривиальный логгер без зависимости от F4SE-логера.
#pragma once
#include "pch.h"

#define LOG(...)      hmd::LogLine("[HMD] " __VA_ARGS__)
#define LOG_WARN(...) hmd::LogLine("[HMD][warn] " __VA_ARGS__)

namespace hmd {
        template <typename... Args>
        inline void LogLine(const char* fmt, Args... args)
        {
                char buf[512];
                _snprintf_s(buf, sizeof(buf), _TRUNCATE, fmt, args...);
                OutputDebugStringA(buf);
                OutputDebugStringA("\n");
        }
}

#ifndef _LOGGING_H
#define _LOGGING_H

#include "raylib.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Custom trace log callback for raylib.
 *
 * Install with SetTraceLogCallback(CustomLog) as early as possible (before InitWindow)
 * to capture all raylib and application log messages. For logging use TraceLog().
 *
 * @param msgType One of raylib's TraceLogLevel values (e.g., LOG_INFO, LOG_ERROR).
 * @param text    printf-style format string produced by TraceLog.
 * @param args    variadic argument list matching @p text.
 */
void CustomLog(int msgType, const char *text, va_list args);


#ifdef __cplusplus
}
#endif

#endif /* _LOGGING_H */


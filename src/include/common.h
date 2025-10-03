#ifndef _COMMON_H
#define _COMMON_H

#ifdef __cplusplus
extern "C" {
#endif


#define UNUSED(x) (void)(x)
#define when_null(cond, label) if (NULL == (cond)) { goto label; }
#define when_null_trace(cond, label, msg, ...) if (NULL == (cond)) { TraceLog(LOG_ERROR, msg, __VA_ARGS__); goto label; }


#ifdef __cplusplus
}
#endif

#endif /* _COMMON_H */


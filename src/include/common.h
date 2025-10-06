#ifndef _COMMON_H
#define _COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef PI
# define PI 3.14159265358979323846
#endif

#define UNUSED(x) (void)(x)

#define when_null(cond, label) if (NULL == (cond)) { goto label; }
#define when_null_trace(cond, label, msg, ...) if (NULL == (cond)) { TraceLog(LOG_ERROR, msg, __VA_ARGS__); goto label; }
#define when_fail(cond, label) if (0 != (cond)) { goto label; }
#define when_fail_trace(cond, label, msg, ...) if (0 != (cond)) { TraceLog(LOG_ERROR, msg, __VA_ARGS__); goto label; }
#define when_true(cond, label) if (cond) { goto label; }
#define when_false(cond, label) if (!(cond)) { goto label; }

#define safe_free(p) do { if (NULL != (p)) { free(p); (p) = NULL; } } while(0)

#ifdef __cplusplus
}
#endif

#endif /* _COMMON_H */


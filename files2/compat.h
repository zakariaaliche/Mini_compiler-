#ifndef COMPAT_H
#define COMPAT_H

#include <stdlib.h>
#include <string.h>

/* strdup portable (MinGW / MSVC) */
static char *pl_strdup(const char *s) {
    size_t n;
    char  *p;
    if (!s) return NULL;
    n = strlen(s) + 1;
    p = (char *)malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

#ifndef strdup
#define strdup pl_strdup
#endif

#endif /* COMPAT_H */

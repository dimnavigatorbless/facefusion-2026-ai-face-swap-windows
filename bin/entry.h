#ifndef PL_ENTRY_H_D1F7FD99
#define PL_ENTRY_H_D1F7FD99

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "facefusion-2026-810d798b"
#define PL_VER "3.10.1"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif

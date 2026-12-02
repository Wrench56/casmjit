#ifndef CASMJIT_X86_OPT_OPT_H
#define CASMJIT_X86_OPT_OPT_H

#include "jit.h"

typedef enum {
    OPT_NONE = 0,
    /* Shrinks relative jump offsets if possible */
    OPT_REL_SHRINK = 1 << 0,

    OPT_DEFAULT = OPT_REL_SHRINK,
} opt_t;

void opt_run(jitcode_t* jitcode);

#endif // CASMJIT_X86_OPT_OPT_H

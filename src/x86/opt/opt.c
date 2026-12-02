#include "x86/opt/opt.h"
#include "x86/opt/rel_shrink.h"

void opt_run(jitcode_t* jitcode) {
    /*
     * Always run opt_rel_shrink() last!
     * If something else after were to change the code size,
     * a rel8 allocation might not be enough to hold the offset
     * anymore! In debug builds, an assert() will be triggered but
     * in non-debug build this leads to UB, as only the lower 8 bits
     * of the offset are going to be used!
     */
    if (jitcode->opts & OPT_REL_SHRINK) {
        opt_rel_shrink(jitcode);
    }
}

#include <stdbool.h>
#include <stdint.h>

#include "label.h"
#include "x86/encode/rel.h"
#include "x86/opt/rel_shrink.h"

static inline bool has_rel(const instr_t* instruction) {
    return instruction->kind != PSEUDO_LABEL && instruction->form->form == D;
}

/*
 * First, shrink every rel to rel8, then grow the ones that don't reach
 * their target back to rel32.
 *
 * Obviously growing only ever lengthens the others, so none shrinks again.
 * This reaches a fixpoint after n + 1 passes (where n is the number
 * of rel instructions) and guarantees smallest encoding!
 *
 * The algorithm was famously written by Szymanski 1978
 * Paper: https://dl.acm.org/doi/10.1145/359460.359474
 */
void opt_rel_shrink(jitcode_t* jitcode) {
    instr_t* instrs = jitcode->codebuf.data;
    const size_t count = jitcode->codebuf.size / sizeof(instr_t);

    for (size_t i = 0; i < count; i++) {
        if (has_rel(&instrs[i])) {
            encode_rel_resize(&instrs[i], 8);
        }
    }

    bool grown;
    do {
        grown = false;
        for (size_t i = 0; i < count; i++) {
            if (!has_rel(&instrs[i]) || instrs[i].form->s0 != 8) {
                continue;
            }

            int32_t offset = resolve_offset(
                instrs,
                i,
                get_label_index(instrs[i].operands[0].label)
            );
            if (offset < INT8_MIN || offset > INT8_MAX) {
                encode_rel_resize(&instrs[i], 32);
                grown = true;
            }
        }
    } while (grown);
}

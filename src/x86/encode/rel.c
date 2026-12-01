#include <assert.h>

#include "label.h"
#include "x86/instr.h"

void encode_rel(instr_t* instruction) {
    if (instruction->form->form != D) {
        return;
    }

    /* Currently, labels only ever select rel32 forms (see check_bounds()) */
    assert(instruction->form->s0 == 32 && "Only rel32 branches are supported!");
    instruction->binary_index += 4;
}

int32_t resolve_offset(
    const instr_t* instrs,
    size_t index_instr,
    size_t index_label
) {
    int32_t bytes = 0;

    size_t start;
    size_t stop;

    /*
     * rel is counted from the end of the jump instruction!
     *
     * As such, forward (if branch) should skip the jump
     * instruction (index_instr + 1) because the core
     * is already past it.
     * Backward (else branch) should include the jump
     * instruction (index_instr).
     */
    if (index_instr < index_label) {
        start = index_instr + 1;
        stop = index_label;
    } else {
        start = index_label;
        stop = index_instr;
    }

    for (size_t i = start; i <= stop; i++) {
        bytes += instrs[i].binary_index;
    }

    return (index_instr < index_label) ? bytes : -bytes;
}

void encode_pass2_rel(instr_t* instruction, int32_t offset) {
    /* rel32 is always the last 4 bytes of the instruction */
    __builtin_memcpy(
        instruction->binary + instruction->binary_index - sizeof(offset),
        &offset,
        sizeof(offset)
    );
}

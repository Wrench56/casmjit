#include <assert.h>
#include <stdbool.h>

#include "label.h"
#include "x86/encode/form.h"
#include "x86/instr.h"

void encode_rel(instr_t* instruction) {
    if (instruction->form->form != D) {
        return;
    }

    /* Labels select rel32 (see check_bounds()) */
    assert(
        (instruction->form->s0 == 8 || instruction->form->s0 == 32) &&
        "Only rel8 and rel32 branches are supported!"
    );
    instruction->binary_index += instruction->form->s0 / 8;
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
    const uint8_t size = instruction->form->s0 / 8;
    assert(
        (size == 4 || (offset >= INT8_MIN && offset <= INT8_MAX)) &&
        "rel8 branch target out of range!"
    );

    /* rel is always the last bytes of the instruction */
    __builtin_memcpy(
        instruction->binary + instruction->binary_index - size,
        &offset,
        size
    );
}

bool encode_rel_resize(instr_t* instruction, int8_t size) {
    for (size_t i = 0; i < forms_count; i++) {
        if (forms[i].kind == instruction->kind && forms[i].form == D &&
            forms[i].s0 == size) {
            instruction->form = &forms[i];
            encode_instr(instruction);
            return true;
        }
    }

    return false;
}

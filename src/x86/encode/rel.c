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

void encode_pass2_rel(instr_t* instruction, int32_t offset) {
    /* rel32 is always the last 4 bytes of the instruction */
    __builtin_memcpy(
        instruction->binary + instruction->binary_index - sizeof(offset),
        &offset,
        sizeof(offset)
    );
}

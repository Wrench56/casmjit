#include "label.h"
#include "x86/instr.h"

void encode_rel(instr_t* instruction) {
    if (instruction->form->form != D) {
        return;
    }

    if (instruction->kind == JMP || instruction->kind == CALL) {
        instruction->binary_index += 4;
    }
}

void encode_pass2_rel(instr_t* instruction, int32_t offset) {
    __builtin_memcpy(instruction->binary + 1, &offset, sizeof(offset));
}

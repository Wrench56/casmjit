#include <assert.h>

#include "jit.h"
#include "xmem.h"

#include "x86/encode/rel.h"

void jitcode_init(jitcode_t* jitcode) {
    jitcode->codesize = 0;
    cb_reserve(&jitcode->codebuf, CB_DEFAULT_CAP * sizeof(instr_t));
}

void jitcode_free(jitcode_t* jitcode) {
    jitcode->codesize = 0;
    cb_free(&jitcode->codebuf);

    free_code(jitcode);
}

labelid_t jitcode_emit(
    jitcode_t* prog,
    instrkind_t kind,
    const operand_t ops[INSTR_MAX_OPERANDS]
) {
    instr_t instruction = { 0 };
    labelid_t lid = 0;

    if (kind == PSEUDO_LABEL) {
        assert(
            ops != NULL && ops[1].kind == OPK_LABEL &&
            "PSEUDO_LABEL requires a label id in ops[1]!"
        );
        labelid_t label = ops[1].label;

        instruction.kind = PSEUDO_LABEL;
        instruction.label = label;
        lid = label;

        if (ops != NULL && ops[0].kind == OPK_PSEUDO) {
            instruction.name = ops[0].pseudo_data;
        }
        add_label_mark(prog->codebuf.size / sizeof(instr_t), label);
    } else {
        to_instr(kind, ops, &instruction);
    }

    cb_add(&prog->codebuf, &instruction, sizeof(instr_t));
    return lid;
}

static int32_t resolve_offset(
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

void jitcode_assemble(jitcode_t* jitcode) {
    instr_t nullinstr = { 0 };
    cb_add(&jitcode->codebuf, &nullinstr, sizeof(instr_t));

    size_t index = 0;
    instr_t* instruction = &jitcode->codebuf.data[index];
    while (instruction->kind != PSEUDO_NULL) {
        jitcode->codesize += instruction->binary_index;
        if (instruction->kind != PSEUDO_LABEL && instruction->form->form == D) {
            int32_t offset = resolve_offset(
                jitcode->codebuf.data,
                index,
                get_label_index(instruction->operands[0].label)
            );

            encode_pass2_rel(instruction, offset);
        }

        instruction = &jitcode->codebuf.data[++index];
    }

    inj_code(jitcode);
}

uint64_t jitcode_execute(jitcode_t* jitcode) {
    typedef uint64_t (*jit_fn_t)(void);

    jit_fn_t fn = (jit_fn_t) jitcode->codepages;
    return fn();
}

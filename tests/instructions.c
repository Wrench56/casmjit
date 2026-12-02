#include "kritic.h"

#include <stdio.h>

#include "x86/instr.h"

static __attribute__((unused)) void debug(const instr_t* instr) {
    printf("Debug = ");
    for (size_t i = 0; i < instr->binary_index; i++) {
        printf("%02X", instr->binary[i]);
    }
    printf("\n");
    printf("Index = %u\n", instr->binary_index);
}

const operand_t m_ops[4] = {
    {
        .kind = OPK_MEM,
        .base = REG_RAX,
        .index = REG_INVD,
        .scale = 1,
    },
    {
        .kind = OPK_NULL,
    },
};

const operand_t r_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_NULL,
    },
};

const operand_t rr_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_REG,
        .reg = REG_RBX,
    }
};

const operand_t ri8_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_IMM,
        .immediate = 0x10,
    }
};

const operand_t ri32_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_IMM,
        .immediate = 0xAF,
    }
};

const operand_t ri64_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_IMM,
        .immediate = INT64_MAX,
    }
};

const operand_t rm_ops[4] = {
    {
        .kind = OPK_REG,
        .reg = REG_RAX,
    },
    {
        .kind = OPK_MEM,
        .base = REG_RBX,
        .index = REG_INVD,
        .scale = 1,
    },
};

const operand_t i8_ops[4] = {
    {
        .kind = OPK_IMM,
        .immediate = 0x10,
    },
    {
        .kind = OPK_NULL,
    }
};

const operand_t i32_ops[4] = {
    {
        .kind = OPK_IMM,
        .immediate = 0xAF,
    },
    {
        .kind = OPK_NULL,
    }
};

const operand_t zo_ops[4] = {
    {
        .kind = OPK_NULL
    },
};

const operand_t d_ops[4] = {
    {
        .kind = OPK_LABEL,
        .label = 1,
    },
    {
        .kind = OPK_NULL,
    },
};

KRITIC_TEST(instructions, add) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = {
        0x48, 0x01, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_rm[] = {
        0x48, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_ri32[] = {
        0x48, 0x05, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(ADD, rr_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(ADD, rm_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(ADD, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, mov) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = {
        0x48, 0x89, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_rm[] = {
        0x48, 0x8B, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_ri32[] = {
        0x48, 0xC7, 0xC0, 0xAF, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_ri64[] = {
        0x48, 0xB8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
        0xFF, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(MOV, rr_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(MOV, rm_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(MOV, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));

    to_instr(MOV, ri64_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri64, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, xor) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = {
        0x48, 0x31, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_rm[] = {
        0x48, 0x33, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_ri32[] = {
        0x48, 0x35, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(XOR, rr_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(XOR, rm_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(XOR, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, pause) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0xF3, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(PAUSE, NULL, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, lfence) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x0F, 0xAE, 0xE8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(LFENCE, NULL, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, mfence) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x0F, 0xAE, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(MFENCE, NULL, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, sfence) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x0F, 0xAE, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(SFENCE, NULL, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, clflushopt) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x66, 0x0F, 0xAE, 0x38, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(CLFLUSHOPT, m_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, nop) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(NOP, NULL, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, push) {
    instr_t instr = { 0 };

    const uint8_t out_r[] = {
        0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_i8[] = {
        0x40, 0x6A, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_i32[] = {
        0x40, 0x68, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(PUSH, r_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_r, instr.binary, instr.binary_index));

    to_instr(PUSH, i8_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_i8, instr.binary, instr.binary_index));

    to_instr(PUSH, i32_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_i32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, pop) {
    instr_t instr = { 0 };

    const uint8_t out_m[] = {
        0x8F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_r[] = {
        0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(POP, m_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_m, instr.binary, instr.binary_index));

    to_instr(POP, r_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_r, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, syscall) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0x0F, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(SYSCALL, zo_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instruction, ret) {
    instr_t instr = { 0 };

    const uint8_t out[] = {
        0xC3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(RET, zo_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, cmp) {
    instr_t instr = { 0 };

    const operand_t ops_rr64[4] = {
        { .kind = OPK_REG, .reg = REG_RAX },
        { .kind = OPK_REG, .reg = REG_RBX },
    };
    const uint8_t out_rr64[] = {
        0x48, 0x39, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    to_instr(CMP, ops_rr64, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr64, instr.binary, instr.binary_index));

    const operand_t ops_mi8[4] = {
        { .kind = OPK_REG, .reg = REG_RBX },
        { .kind = OPK_IMM, .immediate = 0x0 },
    };
    const uint8_t out_mi8[] = {
        0x48, 0x83, 0xFB, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    to_instr(CMP, ops_mi8, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi8, instr.binary, instr.binary_index));

    const operand_t ops_mi32[4] = {
        { .kind = OPK_REG, .reg = REG_RBX },
        { .kind = OPK_IMM, .immediate = 0x4D2 },
    };
    const uint8_t out_mi32[] = {
        0x48, 0x81, 0xFB, 0xD2, 0x04, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    to_instr(CMP, ops_mi32, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi32, instr.binary, instr.binary_index));

    const operand_t ops_acc32[4] = {
        { .kind = OPK_REG, .reg = REG_RAX },
        { .kind = OPK_IMM, .immediate = 0x4D2 },
    };
    const uint8_t out_acc32[] = {
        0x48, 0x3D, 0xD2, 0x04, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    to_instr(CMP, ops_acc32, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_acc32, instr.binary, instr.binary_index));

    const operand_t ops_rr8[4] = {
        { .kind = OPK_REG, .reg = REG_AL },
        { .kind = OPK_REG, .reg = REG_BL },
    };
    const uint8_t out_rr8[] = { 0x40, 0x38, 0xD8 };
    to_instr(CMP, ops_rr8, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 3, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr8, instr.binary, instr.binary_index));

    const operand_t ops_rr16[4] = {
        { .kind = OPK_REG, .reg = REG_AX },
        { .kind = OPK_REG, .reg = REG_BX },
    };
    const uint8_t out_rr16[] = { 0x66, 0x40, 0x39, 0xD8 };
    to_instr(CMP, ops_rr16, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 4, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr16, instr.binary, instr.binary_index));

    const operand_t ops_rr32[4] = {
        { .kind = OPK_REG, .reg = REG_EAX },
        { .kind = OPK_REG, .reg = REG_EBX },
    };
    const uint8_t out_rr32[] = { 0x40, 0x39, 0xD8 };
    to_instr(CMP, ops_rr32, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 3, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr32, instr.binary, instr.binary_index));

    const operand_t ops_mi8_8[4] = {
        { .kind = OPK_REG, .reg = REG_BL },
        { .kind = OPK_IMM, .immediate = 5 },
    };
    const uint8_t out_mi8_8[] = { 0x40, 0x80, 0xFB, 0x05 };
    to_instr(CMP, ops_mi8_8, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 4, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi8_8, instr.binary, instr.binary_index));

    const operand_t ops_mi16_8[4] = {
        { .kind = OPK_REG, .reg = REG_BX },
        { .kind = OPK_IMM, .immediate = 5 },
    };
    const uint8_t out_mi16_8[] = { 0x66, 0x40, 0x83, 0xFB, 0x05 };
    to_instr(CMP, ops_mi16_8, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 5, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi16_8, instr.binary, instr.binary_index));

    const operand_t ops_mi16_16[4] = {
        { .kind = OPK_REG, .reg = REG_BX },
        { .kind = OPK_IMM, .immediate = 0x4D2 },
    };
    const uint8_t out_mi16_16[] = { 0x66, 0x40, 0x81, 0xFB, 0xD2, 0x04 };
    to_instr(CMP, ops_mi16_16, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi16_16, instr.binary, instr.binary_index));

    const operand_t ops_mi32_8[4] = {
        { .kind = OPK_REG, .reg = REG_EBX },
        { .kind = OPK_IMM, .immediate = 5 },
    };
    const uint8_t out_mi32_8[] = { 0x40, 0x83, 0xFB, 0x05 };
    to_instr(CMP, ops_mi32_8, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 4, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_mi32_8, instr.binary, instr.binary_index));

    const operand_t ops_acc8[4] = {
        { .kind = OPK_IMM, .immediate = 5 },
        { .kind = OPK_NULL },
    };
    const uint8_t out_acc8[] = { 0x40, 0x3C, 0x05 };
    to_instr(CMP, ops_acc8, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 3, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_acc8, instr.binary, instr.binary_index));

    const operand_t ops_acc16[4] = {
        { .kind = OPK_IMM, .immediate = 0x4D2 },
        { .kind = OPK_NULL },
    };
    const uint8_t out_acc16[] = { 0x66, 0x40, 0x3D, 0xD2, 0x04 };
    to_instr(CMP, ops_acc16, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 5, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_acc16, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, jcc) {
    instr_t instr = { 0 };

    const uint8_t out_jo[] = { 0x0F, 0x80, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jno[] = { 0x0F, 0x81, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jb[] = { 0x0F, 0x82, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jae[] = { 0x0F, 0x83, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_je[] = { 0x0F, 0x84, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jne[] = { 0x0F, 0x85, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jbe[] = { 0x0F, 0x86, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_ja[] = { 0x0F, 0x87, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_js[] = { 0x0F, 0x88, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jns[] = { 0x0F, 0x89, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jp[] = { 0x0F, 0x8A, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jnp[] = { 0x0F, 0x8B, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jl[] = { 0x0F, 0x8C, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jge[] = { 0x0F, 0x8D, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jle[] = { 0x0F, 0x8E, 0x00, 0x00, 0x00, 0x00 };
    const uint8_t out_jg[] = { 0x0F, 0x8F, 0x00, 0x00, 0x00, 0x00 };

    to_instr(JO, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jo, instr.binary, instr.binary_index));

    to_instr(JNO, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jno, instr.binary, instr.binary_index));

    to_instr(JB, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jb, instr.binary, instr.binary_index));

    to_instr(JAE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jae, instr.binary, instr.binary_index));

    to_instr(JE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_je, instr.binary, instr.binary_index));

    to_instr(JNE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jne, instr.binary, instr.binary_index));

    to_instr(JBE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jbe, instr.binary, instr.binary_index));

    to_instr(JA, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_ja, instr.binary, instr.binary_index));

    to_instr(JS, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_js, instr.binary, instr.binary_index));

    to_instr(JNS, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jns, instr.binary, instr.binary_index));

    to_instr(JP, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jp, instr.binary, instr.binary_index));

    to_instr(JNP, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jnp, instr.binary, instr.binary_index));

    to_instr(JL, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jl, instr.binary, instr.binary_index));

    to_instr(JGE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jge, instr.binary, instr.binary_index));

    to_instr(JLE, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jle, instr.binary, instr.binary_index));

    to_instr(JG, d_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) 6, (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_jg, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, sub) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = {
        0x48, 0x29, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_rm[] = {
        0x48, 0x2B, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    const uint8_t out_ri32[] = {
        0x48, 0x2D, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };

    to_instr(SUB, rr_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(SUB, rm_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(SUB, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, prefetch) {
    instr_t instr = { 0 };

    const uint8_t out_t0[] = { 0x0F, 0x18, 0x08 };
    const uint8_t out_t1[] = { 0x0F, 0x18, 0x10 };
    const uint8_t out_t2[] = { 0x0F, 0x18, 0x18 };
    const uint8_t out_nta[] = { 0x0F, 0x18, 0x00 };
    const uint8_t out_w[] = { 0x0F, 0x0D, 0x08 };

    to_instr(PREFETCHT0, m_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_t0), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_t0, instr.binary, instr.binary_index));

    to_instr(PREFETCHT1, m_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_t1), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_t1, instr.binary, instr.binary_index));

    to_instr(PREFETCHT2, m_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_t2), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_t2, instr.binary, instr.binary_index));

    to_instr(PREFETCHNTA, m_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_nta), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_nta, instr.binary, instr.binary_index));

    to_instr(PREFETCHW, m_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_w), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_w, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, shl) {
    instr_t instr = { 0 };

    const uint8_t out_ri8[] = { 0x48, 0xC1, 0xE0, 0x10 };

    to_instr(SHL, ri8_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_ri8), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri8, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, test) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = { 0x48, 0x85, 0xD8 };
    const uint8_t out_rm[] = { 0x48, 0x85, 0x03 };
    const uint8_t out_ri32[] = { 0x48, 0xA9, 0xAF, 0x00, 0x00, 0x00 };

    to_instr(TEST, rr_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_rr), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(TEST, rm_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_rm), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(TEST, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(
        (uint32_t) sizeof(out_ri32),
        (uint32_t) instr.binary_index
    );
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, or) {
    instr_t instr = { 0 };

    const uint8_t out_rr[] = { 0x48, 0x09, 0xD8 };
    const uint8_t out_rm[] = { 0x48, 0x0B, 0x03 };
    const uint8_t out_ri8[] = { 0x48, 0x83, 0xC8, 0x10 };
    const uint8_t out_ri32[] = { 0x48, 0x0D, 0xAF, 0x00, 0x00, 0x00 };

    to_instr(OR, rr_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_rr), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rr, instr.binary, instr.binary_index));

    to_instr(OR, rm_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_rm), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_rm, instr.binary, instr.binary_index));

    to_instr(OR, ri8_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out_ri8), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out_ri8, instr.binary, instr.binary_index));

    to_instr(OR, ri32_ops, &instr);
    KRITIC_ASSERT_EQ(
        (uint32_t) sizeof(out_ri32),
        (uint32_t) instr.binary_index
    );
    KRITIC_ASSERT_EQ(0, memcmp(out_ri32, instr.binary, instr.binary_index));
}

KRITIC_TEST(instructions, rdtsc) {
    instr_t instr = { 0 };

    const uint8_t out[] = { 0x0F, 0x31 };

    to_instr(RDTSC, zo_ops, &instr);
    KRITIC_ASSERT_EQ((uint32_t) sizeof(out), (uint32_t) instr.binary_index);
    KRITIC_ASSERT_EQ(0, memcmp(out, instr.binary, instr.binary_index));
}

#include "kritic.h"

#include <stdio.h>

#include "debug.h"
#include "x86/helper.h"

KRITIC_TEST(helper, x86_syscall) {
    const uint8_t out[] = {
        0x48, 0xC7, 0xC0, 0xE7, 0x00, 0x00, 0x00, 0x48,
        0xC7, 0xC7, 0x05, 0x00, 0x00, 0x00, 0x0F, 0x05
    };

    INITCODE(code);

    jMOV(RAX, IMM(231));
    jMOV(RDI, IMM(5));
    jSYSCALL();

    FINICODE();
    JITCODE_DUMP(&code);

    KRITIC_ASSERT_EQ(0, memcmp(code.codepages, out, code.codesize));

    FREECODE(code);
}

KRITIC_TEST(helper, x86_branch) {
    const uint8_t out[] = {
        0x48, 0xC7, 0xC0, 0xE7, 0x00, 0x00, 0x00, 0x48,
        0xC7, 0xC7, 0x05, 0x00, 0x00, 0x00, 0x0F, 0x05
    };

    INITCODE(code);
    INITLABEL(branch);

    jMOV(RAX, IMM(0xB00B));
    jJMP(LABEL(branch));
    jMOV(RDI, IMM(0xDEAD));
    jLABEL(branch);
    jRET();

    FINICODE();
    JITCODE_DUMP(&code);

    size_t ret = RUNCODE(code);

    KRITIC_ASSERT_EQ(0xB00B, ret);

    FREECODE(code);
}

KRITIC_TEST(helper, x86_cmp_branch_loop) {
    const uint8_t out[] = {
        0x53,                                     /* push rbx      */
        0x48, 0xC7, 0xC3, 0x08, 0x00, 0x00, 0x00, /* mov rbx, 8    */
        0x48, 0x83, 0xC3, 0xFF,                   /* add rbx, -1   */
        0x48, 0x83, 0xFB, 0x00,                   /* cmp rbx, 0    */
        0x75, 0xF6,                               /* jne loop      */
        0x5B,                                     /* pop rbx       */
        0x0F, 0xAE, 0xE8,                         /* lfence        */
        0x48, 0x31, 0xC0,                         /* xor rax, rax  */
        0xC3,                                     /* ret           */
    };

    INITCODE(code);
    INITLABEL(loop);

    jPUSH(RBX);
    jMOV(RBX, IMM(8));
    jLABEL(loop);
    jADD(RBX, IMM(-1));
    jCMP(RBX, IMM(0));
    jJNE(LABEL(loop));
    jPOP(RBX);
    jLFENCE();
    jXOR(RAX, RAX);
    jRET();

    FINICODE();
    JITCODE_DUMP(&code);

    KRITIC_ASSERT_EQ(0, memcmp(code.codepages, out, code.codesize));

    /* The loop must terminate and return 0! */
    KRITIC_ASSERT_EQ((uint64_t) 0, jitcode_execute(&code));

    FREECODE(code);
}

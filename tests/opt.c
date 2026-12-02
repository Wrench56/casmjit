#include "kritic.h"

#include "debug.h"
#include "x86/helper.h"

KRITIC_TEST(opt, rel_shrink) {
    const uint8_t out_mov_dead[] = { 0x48, 0xC7, 0xC0, 0xAD, 0xDE, 0x00, 0x00 };
    const size_t far_movs = INT8_MAX / sizeof(out_mov_dead) + 1;
    const uint8_t out_head[] = {
        0x48, 0xC7, 0xC0, 0x03, 0x00, 0x00, 0x00, /* mov rax, 3       */
        0x48, 0x83, 0xC0, 0xFF,                   /* add rax, -1      */
        0x75, 0xFA,                               /* jne loop (rel8)  */
        0xEB, 0x07,                               /* jmp near (rel8)  */
        0x48, 0xC7, 0xC0, 0xAD, 0xDE, 0x00, 0x00, /* mov rax, 0xDEAD  */
        0xE9, 0x85, 0x00, 0x00, 0x00,             /* jmp far (rel32)  */
    };
    const uint8_t out_tail[] = {
        0xC3, /* ret */
    };

    INITCODE(code);
    INITLABEL(loop);
    INITLABEL(near);
    INITLABEL(far);

    jMOV(RAX, IMM(3));
    jLABEL(loop);
    jADD(RAX, IMM(-1));
    jJNE(LABEL(loop));
    jJMP(LABEL(near));
    jMOV(RAX, IMM(0xDEAD));
    jLABEL(near);
    jJMP(LABEL(far));
    for (size_t i = 0; i < far_movs; i++) {
        jMOV(RAX, IMM(0xDEAD));
    }
    jLABEL(far);
    jRET();

    FINICODE();
    JITCODE_DUMP(&code);

    const uint8_t* bytes = code.codepages;
    const size_t tail = sizeof(out_head) + far_movs * sizeof(out_mov_dead);
    KRITIC_ASSERT_EQ(
        (uint32_t) (tail + sizeof(out_tail)),
        (uint32_t) code.codesize
    );
    KRITIC_ASSERT_EQ(0, memcmp(bytes, out_head, sizeof(out_head)));
    KRITIC_ASSERT_EQ(0, memcmp(bytes + tail, out_tail, sizeof(out_tail)));
    KRITIC_ASSERT_EQ((uint64_t) 0, jitcode_execute(&code));

    FREECODE(code);
}

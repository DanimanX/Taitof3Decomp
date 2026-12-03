/* ROM 0x0A7C8A: common enemy initialization tail (mode 1, timer +0x12, target toggle +0x60, zero +0x64..+0x73). */
#include "bb_auto.h"

/* ROM 0x0A7CD2: increment A5+0x6A2C mod 32 and return it in D0.W. */
static void next_z_offset(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)((rd16(m, a5 + 0x6A2Cu) + 1u) & 0x1Fu); /* 0x0A7CD2-0x0A7CD6 */

    wr16(m, a5 + 0x6A2Cu, v);
    r->d[0] = set_word(r->d[0], v);                       /* 0x0A7CDC */
    r->a[7] += 4u;                                        /* 0x0A7CE0 */
}

/* ROM 0x0A7CE2: copy A5+0x6A44 to A6+0x60 and toggle bit 0 of A5+0x6A44. */
static void toggle_target_flag(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 0x60u, rd8(m, a5 + 0x6A44u));             /* 0x0A7CE2 */
    wr8(m, a5 + 0x6A44u, (uint8_t)(rd8(m, a5 + 0x6A44u) ^ 1u)); /* 0x0A7CE8 */
    r->a[7] += 4u;                                        /* 0x0A7CEE */
}

int Bb_0A7C8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, a6);                                  /* 0x0A7C8A */
    push_word(m, r, 1u);                                  /* 0x0A7C8C */
    push_long(m, r, 0x000A7C96u);                         /* 0x0A7C90 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0A7C96 */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0A7C9A */
    wr16(m, a6 + 0x12u, 0x000Au);                         /* 0x0A7C9E */
    push_long(m, r, 0x000A7CA8u);                         /* 0x0A7CA4 */
    next_z_offset(m, r);
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0A7CA8 */
    wr16(m, a6 + 0x16u, 0u);                              /* 0x0A7CAC */
    push_long(m, r, 0x000A7CB6u);                         /* 0x0A7CB2 */
    toggle_target_flag(m, r);
    r->a[2] = a6 + 0x64u;                                 /* 0x0A7CB6-0x0A7CB8 */
    for (int i = 0; i < 4; i++) {                         /* 0x0A7CBC-0x0A7CC2 */
        wr32(m, r->a[2], 0u);
        r->a[2] += 4u;
    }
    wr8(m, a6 + 0x56u, 0u);                               /* 0x0A7CC4 */
    wr8(m, a6 + 0x63u, 0u);                               /* 0x0A7CC8 */
    wr8(m, a6 + 0x57u, 0u);                               /* 0x0A7CCC */
    r->a[7] += 4u;                                        /* 0x0A7CD0 */
    return 0;
}

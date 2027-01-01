/* ROM 0x04A4EA: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; jump table 0x04A50C..0x04A518 entries 0..3 point to ROM data 0x12BEAC..0x12BF96, not code): pack (A0)+1 and 1(A0)+1 into D6 halves and jump via 0x04A50C[D0.w]. */
#include "pb_auto.h"

int Pb_04A4EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t a0 = r->a[0];
    uint32_t d6;
    uint32_t target;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04A4EA link.w a6, #$fffe */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = 0u;                                        /* 0x04A4EE moveq #$0, d6 */
    d6 = (d6 & 0xFFFFFF00u) | rd8(m, a0 + 1u);      /* 0x04A4F0 move.b $1(a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));         /* 0x04A4F4 addq.w #$1, d6 */
    d6 = (d6 >> 16) | (d6 << 16);                   /* 0x04A4F6 swap d6 */
    d6 = (d6 & 0xFFFFFF00u) | rd8(m, a0);           /* 0x04A4F8 move.b (a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));         /* 0x04A4FA addq.w #$1, d6 */
    d6 = (d6 >> 16) | (d6 << 16);                   /* 0x04A4FC swap d6 */
    r->d[6] = d6;

    target = rd32(m, (uint32_t)(0x0004A50Cu + (int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x04A4FE jsr ([$4a50c, pc, d0.w * 4]) */
    push_long(m, r, 0x0004A504u);                   /* table entries 0..3 (0x12BEAC..0x12BF96) hold ROM data, not code */
    r->pc = target;
    return 0;

    /* 0x04A504 nop */
    r->a[6] = rd32(m, a6_frame);                    /* 0x04A506 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04A508 rts */
    return 0;
}

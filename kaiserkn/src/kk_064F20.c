/* ROM 0x064F20: look up palette-table list A0[D0.w] and iterate 0x40-byte entries starting at palette index D1.w, checking each via Kk_064F60 against skip list A1. */
#include "kk_auto.h"

int Kk_064F20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a0 = r->a[0];

    r->a[7] = sp - 8u;                                             /* 0x064F20 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, a0);
    wr32(m, r->a[7] + 4u, r->a[1]);

    d0w = (uint16_t)(d0w * 4u);                                    /* 0x064F24..0x064F26 add.w d0,d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w);            /* 0x064F28 movea.l (a0,d0.w),a0 */
    r->a[0] = a0;

    if (a0 != 0u) {                                                /* 0x064F2C..0x064F2E tst.l a0 ; beq.b $64f5a */
        d0w = (uint16_t)r->d[1];                                   /* 0x064F30 move.w d1,d0 */
        r->d[0] = set_word(r->d[0], d0w);

        do {
            push_long(m, r, 0x00064F36u);                          /* 0x064F32 jsr $64f60(pc) */
            if (Kk_064F60(m, r) < 0) {
                return -1;
            }
            if ((uint8_t)r->d[7] != 0u) {                          /* 0x064F36..0x064F38 tst.b d7 ; beq.b $64f50 */
                /* 0x064F3A..0x064F4C (no capture reaches it yet, not counted) -> 0x064EEE + 0x000A86 */
                return -1;
            }
            d0w = (uint16_t)((uint16_t)r->d[0] + 2u);              /* 0x064F50 addq.w #$2,d0 */
            r->d[0] = set_word(r->d[0], d0w);
            a0 += 0x40u;                                           /* 0x064F52 adda.w #$40,a0 */
            r->a[0] = a0;
        } while (rd32(m, a0) != 0u);                               /* 0x064F56..0x064F58 tst.l (a0) ; bne.b $64f32 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x064F5A movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x064F5E rts */
    return 0;
}

/* ROM 0x054E02: draw P2 sprite overlay from table 0x054E50 indexed by A5+0x3422, facing A5+0x342C, and A5+0x33D8 via Kk_003E3C. */
#include "kk_auto.h"

int Kk_054E02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t idx;
    uint32_t a0;
    uint16_t d0w, d2w, d3w, d5w;

    r->a[7] = sp - 24u;                                            /* 0x054E02 movem.l d0-d5,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);

    idx = (int16_t)((int16_t)rd16(m, a5 + 0x3422u) * 0x0012);      /* 0x054E06..0x054E0A move.w $3422(a5),d0 ; muls.w #$12,d0 */
    a0 = (uint32_t)(0x00054E50 + (int32_t)idx);                    /* 0x054E0E lea.l $54e50(pc,d0.w),a0 */
    d0w = rd16(m, a0);                                             /* 0x054E12 move.w (a0),d0 */
    if (d0w == 0u) {                                               /* 0x054E14..0x054E16 tst.w d0 ; bne.b $54e1c */
        d0w = rd16(m, a5 + 0x33E4u);                               /* 0x054E18 move.w $33e4(a5),d0 */
    }
    a0 += 4u;                                                      /* 0x054E1C addq.w #$4,a0 */
    if ((int16_t)rd16(m, a5 + 0x342Cu) < 0) {                      /* 0x054E1E..0x054E22 tst.w $342c(a5) ; bpl.b $54e26 */
        a0 += 8u;                                                  /* 0x054E24 addq.w #$8,a0 */
    }
    if ((rd8(m, a5 + 0x33D8u) & 1u) != 0u) {                       /* 0x054E26..0x054E2C btst.b #$0,$33d8(a5) ; beq.b $54e30 */
        a0 += 4u;                                                  /* 0x054E2E addq.w #$4,a0 */
    }

    d2w = (uint16_t)rd8(m, a0);                                    /* 0x054E30..0x054E34 clr.w d2 ; move.b (a0),d2 */
    d3w = (uint16_t)rd8(m, a0 + 1u);                               /* 0x054E32..0x054E36 clr.w d3 ; move.b $1(a0),d3 */
    d5w = (uint16_t)(rd16(m, a5 + 0x33D8u) + 0x0012u);             /* 0x054E3C..0x054E40 move.w $33d8(a5),d5 ; addi.w #$12,d5 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = 1u;                                                  /* 0x054E3A moveq #$1,d4 */
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = a0;

    push_long(m, r, 0x00054E4Au);                                  /* 0x054E44 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x054E4A movem.l (a7)+,d0-d5 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x054E4E rts */
    return 0;
}

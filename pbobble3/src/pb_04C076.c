/* ROM 0x04C076: clear or set bit 13 (0x2000) on line-RAM words [start..end] (SP+6, SP+8) of plane (SP+4) according to flag (SP+10). */
#include "pb_auto.h"

/* ROM 0x04B870: compute pointer A0 into plane (D0 & 7) line RAM at offset D1.w*2 plus A5-0x626. */
static int sub_04B870(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 7u);            /* 0x04B870 andi.w #7,d0 */
    uint32_t a0 = rd32(m, 0x0004B886u + (uint32_t)d0w * 4u); /* 0x04B874 movea.l $4b886(pc,d0.w*4),a0 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B87C adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];          /* 0x04B880 adda.w d1,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];          /* 0x04B882 adda.w d1,a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x04B884 rts */
    return 0;
}

int Pb_04C076(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x04C076 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint16_t d1w, d7w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x04C07A movem.l d0-d1/d6-d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04C07E move.w $8(a6),d0 */
    d1w = rd16(m, a6_frame + 0x0Au);                    /* 0x04C082 move.w $a(a6),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d7w = rd16(m, a6_frame + 0x0Cu);                    /* 0x04C086 move.w $c(a6),d7 */

    push_long(m, r, 0x0004C08Eu);                       /* 0x04C08A bsr.w $4b870 */
    sub_04B870(m, r);
    a0 = r->a[0];
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);          /* 0x04C08E sub.w d1,d7 */

    if (rd16(m, a6_frame + 0x0Eu) == 0u) {              /* 0x04C090..0x04C094 tst.w $e(a6); bne $4c0a6 */
        for (;;) {                                      /* 0x04C096..0x04C0A0 */
            wr16(m, a0, rd16(m, a0) & 0xDFFFu);
            a0 += 2u;
            if (d7w-- == 0u) {
                break;
            }
        }
    } else {
        for (;;) {                                      /* 0x04C0A6..0x04C0B0 */
            wr16(m, a0, rd16(m, a0) | 0x2000u);
            a0 += 2u;
            if (d7w-- == 0u) {
                break;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x04C0B4 movem.l (a7)+,d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x04C0B8 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x04C0BA rts */
    return 0;
}

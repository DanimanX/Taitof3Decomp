/* ROM 0x04BF12: ramp 16-bit line/attribute words in plane arg0 from index arg1 to arg2 using quadratic fixed-point stepping (pos, vel, acc). */
#include "pb_auto.h"

/* ROM 0x04B8A6: select attribute/line plane pointer A0 for plane (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sub_04B8A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x04B8A6 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B8BCu + (d0 & 3u) * 4u); /* 0x04B8AA movea.l $4b8bc(pc, d0.w*4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B8B2 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                   /* 0x04B8B6 adda.w d1, a0 */
    a0 += d1_ext;                                   /* 0x04B8B8 adda.w d1, a0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B8BA rts */
    return 0;
}

int Pb_04BF12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 36u;
    uint16_t d1w, d6w, d7w;
    uint32_t d3, d4, d5, a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04BF12 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x04BF16 movem.l d0-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04BF1A move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 10u);                  /* 0x04BF1E move.w $a(a6), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BF26u);                   /* 0x04BF22 bsr.w $4b8a6 */
    sub_04B8A6(m, r);
    a0 = r->a[0];

    d3 = rd32(m, a6_frame + 14u);                   /* 0x04BF26 move.l $e(a6), d3 */
    d4 = rd32(m, a6_frame + 18u);                   /* 0x04BF2A move.l $12(a6), d4 */
    d5 = rd32(m, a6_frame + 22u);                   /* 0x04BF2E move.l $16(a6), d5 */
    d6w = 2u;                                       /* 0x04BF32 moveq #$2, d6 */
    d7w = rd16(m, a6_frame + 12u);                  /* 0x04BF34 move.w $c(a6), d7 */
    d7w = (uint16_t)(d7w - d1w);                    /* 0x04BF38 sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x04BF3A bpl.b $4bf40 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x04BF3C neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x04BF3E neg.w d7 */
    }

    do {                                            /* 0x04BF40..0x04BF50 */
        uint16_t v = (uint16_t)((d3 >> 16) & 0xFFu); /* 0x04BF42..0x04BF46 move.l d3, d0 ; swap d0 ; move.b d0, d1 */
        wr16(m, a0, v);                             /* 0x04BF48 move.w d1, (a0) */
        d3 += d4;                                   /* 0x04BF4A add.l d4, d3 */
        d4 += d5;                                   /* 0x04BF4C add.l d5, d4 */
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x04BF4E adda.w d6, a0 */
    } while (d7w-- != 0u);                          /* 0x04BF50 dbra d7, $4bf42 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BF54 movem.l (a7)+, d0-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04BF58 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BF5A rts */
    return 0;
}

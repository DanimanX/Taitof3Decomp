/* ROM 0x003020: allocate a palette-fade slot to fade from arg0 to black (ROM 0x31FA) over 2^arg2 steps for arg3 colors at palette index arg1. */
#include "pb_auto.h"

static uint32_t asr32(uint32_t v, uint32_t shift)
{
    uint32_t sh = shift & 63u;
    int32_t s = (int32_t)v;
    if (sh >= 32u) {
        return (s < 0) ? 0xFFFFFFFFu : 0u;
    }
    return (uint32_t)(s >> sh);
}

/* ROM 0x002F36: find a free fade slot in 0x413000[0..31], returning slot ptr in A3 (or -1) and palette buffer offset in D6. */
static int Pb_002F36_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00413000u;                    /* 0x002F36 lea.l $413000.l, a3 */
    uint32_t d7 = 0x1Fu;                          /* 0x002F3C moveq #$1f, d7 */
    uint32_t d6 = 0u;                             /* 0x002F3E moveq #$0, d6 */

    for (;;) {
        uint16_t cnt;
        if (rd16(m, a3) == 0u) {                  /* 0x002F40-0x002F42 tst.w (a3) ; beq.b $2f54 */
            break;
        }
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 0x0180u); /* 0x002F44 addi.w #$180, d6 */
        a3 += 6u;                                 /* 0x002F48 lea.l $6(a3), a3 */
        cnt = (uint16_t)(d7 - 1u);                /* 0x002F4C dbra d7, $2f40 */
        d7 = (d7 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            a3 = 0xFFFFFFFFu;                     /* 0x002F50-0x002F52 suba.l a3, a3 ; subq.l #$1, a3 */
            break;
        }
    }

    r->d[6] = d6;
    r->d[7] = d7;
    r->a[3] = a3;
    r->a[7] += 4u;                                /* 0x002F54 rts */
    return 0;
}

/* ROM 0x002F56: initialize D2 color channels at 0x410000+D6 with start RGB (A0)+ and step deltas to (A1)+ >> D1. */
static int Pb_002F56_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00410000u + r->d[6];          /* 0x002F56-0x002F5C lea.l $410000.l, a2 ; adda.l d6, a2 */
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d6 = (r->d[6] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x002F5E move.w d1, d6 */
    uint32_t d7 = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[2] - 1u); /* 0x002F60-0x002F62 move.w d2, d7 ; subq.w #$1, d7 */
    uint32_t d0, d1, d2, d3, d4, d5;

    for (;;) {
        uint16_t cnt;
        d0 = rd32(m, a0);                         /* 0x002F64 move.l (a0)+, d0 */
        a0 += 4u;
        d1 = d0;                                  /* 0x002F66 move.l d0, d1 */
        d2 = d0;                                  /* 0x002F68 move.l d0, d2 */
        d3 = rd32(m, a1);                         /* 0x002F6A move.l (a1)+, d3 */
        a1 += 4u;
        d4 = d3;                                  /* 0x002F6C move.l d3, d4 */
        d5 = d3;                                  /* 0x002F6E move.l d3, d5 */

        d0 &= 0x00FF0000u;                        /* 0x002F70 andi.l #$ff0000, d0 */
        wr32(m, a2 + 0u, d0);                     /* 0x002F76 move.l d0, (a2) */
        d3 &= 0x00FF0000u;                        /* 0x002F78 andi.l #$ff0000, d3 */
        d3 -= d0;                                 /* 0x002F7E sub.l d0, d3 */
        d3 = asr32(d3, d6);                       /* 0x002F80 asr.l d6, d3 */
        wr32(m, a2 + 0x0Cu, d3);                  /* 0x002F82 move.l d3, $c(a2) */

        d1 = (d1 & 0x0000FF00u) << 8;             /* 0x002F86-0x002F8C andi.l #$ff00, d1 ; lsl.l #$8, d1 */
        wr32(m, a2 + 4u, d1);                     /* 0x002F8E move.l d1, $4(a2) */
        d4 = (d4 & 0x0000FF00u) << 8;             /* 0x002F92-0x002F98 andi.l #$ff00, d4 ; lsl.l #$8, d4 */
        d4 -= d1;                                 /* 0x002F9A sub.l d1, d4 */
        d4 = asr32(d4, d6);                       /* 0x002F9C asr.l d6, d4 */
        wr32(m, a2 + 0x10u, d4);                  /* 0x002F9E move.l d4, $10(a2) */

        d2 = (d2 & 0x000000FFu) << 16;            /* 0x002FA2-0x002FA8 andi.l #$ff, d2 ; swap d2 */
        wr32(m, a2 + 8u, d2);                     /* 0x002FAA move.l d2, $8(a2) */
        d5 = (d5 & 0x000000FFu) << 16;            /* 0x002FAE-0x002FB4 andi.l #$ff, d5 ; swap d5 */
        d5 -= d2;                                 /* 0x002FB6 sub.l d2, d5 */
        d5 = asr32(d5, d6);                       /* 0x002FB8 asr.l d6, d5 */
        wr32(m, a2 + 0x14u, d5);                  /* 0x002FBA move.l d5, $14(a2) */

        a2 += 0x18u;                              /* 0x002FBE lea.l $18(a2), a2 */
        cnt = (uint16_t)(d7 - 1u);                /* 0x002FC2 dbra d7, $2f64 */
        d7 = (d7 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                /* 0x002FC6 rts */
    return 0;
}

/* ROM 0x002F00: allocate a fade slot and initialize its color interpolation table. */
static int Pb_002F00_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t sh, d5w;

    r->sr |= 0x0700u;                             /* 0x002F00 ori.w #$700, sr */

    /* 0x002F04 movem.l d0-d7/a1-a3, -(a7) */
    r->a[7] = sp - 44u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[1]);
    wr32(m, r->a[7] + 36u, r->a[2]);
    wr32(m, r->a[7] + 40u, r->a[3]);

    push_long(m, r, 0x002F0Cu);                   /* 0x002F08 jsr $2f36(pc) */
    Pb_002F36_helper(m, r);

    a3 = r->a[3];
    r->d[7] = a3;                                 /* 0x002F0C move.l a3, d7 */
    if ((int32_t)a3 < 0) {                        /* 0x002F0E bmi.b $2f28 */
        r->a[0] = 0xFFFFFFFFu;                    /* 0x002F28-0x002F2A suba.l a0, a0 ; subq.l #$1, a0 */
    } else {
        wr16(m, a3, d2w);                         /* 0x002F10 move.w d2, (a3) */
        if (d2w == 0u) {                          /* 0x002F12 beq.b $2f28 */
            r->a[0] = 0xFFFFFFFFu;                /* 0x002F28-0x002F2A */
        } else {
            sh = r->d[1] & 63u;                   /* 0x002F14-0x002F16 moveq #$1, d5 ; lsl.w d1, d5 */
            d5w = (sh < 16u) ? (uint16_t)(1u << sh) : 0u;
            r->d[5] = d5w;
            wr16(m, a3 + 2u, (uint16_t)d5w);      /* 0x002F18 move.w d5, $2(a3) */
            wr16(m, a3 + 4u, d0w);                /* 0x002F1C move.w d0, $4(a3) */

            push_long(m, r, 0x002F24u);           /* 0x002F20 jsr $2f56(pc) */
            Pb_002F56_helper(m, r);
            r->a[0] = a3;                         /* 0x002F24 movea.l a3, a0 */
        }
    }

    /* 0x002F2C movem.l (a7)+, d0-d7/a1-a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[2] = rd32(m, r->a[7] + 36u);
    r->a[3] = rd32(m, r->a[7] + 40u);
    r->sr &= 0xF0FFu;                             /* 0x002F30 andi.w #$f0ff, sr */
    r->a[7] = sp + 4u;                            /* 0x002F34 rts */
    return 0;
}

int Pb_003020(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint16_t d0w;

    /* 0x003020 link.w a6, #$0 */
    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;

    /* 0x003024 movem.l d1-d2/a0-a1, -(a7) */
    r->a[7] = a6_frame - 16u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[0] = rd32(m, a6_frame + 8u);             /* 0x003028 movea.l $8(a6), a0 */
    d0w = rd16(m, a6_frame + 12u);                /* 0x00302C move.w $c(a6), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a6_frame + 14u); /* 0x003030 move.w $e(a6), d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a6_frame + 16u); /* 0x003034 move.w $10(a6), d2 */
    r->a[1] = 0x000031FAu;                        /* 0x003038 lea.l $31fa(pc), a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d0w << 6); /* 0x00303C lsl.w #$6, d0 */

    push_long(m, r, 0x003042u);                   /* 0x00303E jsr $2f00(pc) */
    Pb_002F00_helper(m, r);

    r->d[0] = r->a[0];                            /* 0x003042 move.l a0, d0 */

    /* 0x003044 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);

    r->a[6] = rd32(m, a6_frame);                  /* 0x003048 unlk a6 */
    r->a[7] = sp + 4u;                            /* 0x00304A rts */
    return 0;
}

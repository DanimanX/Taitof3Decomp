/* ROM 0x0269AE: stage-4 sound trigger. Bump the command counter at A4+$82,
 * clear A4+$83, point A4+$C0 at 0x000266E8, then issue sound command #9
 * through the 0x0B562A dispatcher (queues the command records in DPRAM at
 * 0xC00000). */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy the length-prefixed message built at A5+$7122 into the
 * sound DPRAM ring at A1+D1 (index wraps at 0x3FF), advancing D1. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t len = rd8(m, a2);
    uint16_t i;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, len);    /* 0x0B55EE..0x0B55F2 */
    a2++;
    d1 = (uint16_t)((d1 + 1u) & 0x03FFu);                /* 0x0B55FE..0x0B5600 */
    for (i = 1u; i < len; ++i) {                         /* 0x0B55FA dbra */
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a2));
        a2++;
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                       /* 0x0B5608 rts */
}

/* ROM 0x0B574E: sound mode 2 handler (three variable-length command records). */
static void s0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];                               /* = record + 1 */
    uint32_t ea;
    uint16_t d0;

    d0 = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);   /* 0x0B574E..0x0B5756 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* 0x0B5758 add.b */
    ea = a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)d0;   /* 0x0B575C pea */
    push_long(m, r, ea);
    d0 = rd8(m, ea);                                     /* 0x0B5762 */
    if (d0 != 0u) {                                      /* 0x0B5768 beq.b $b577e */
        r->a[2] = a5 + 0x7122u;                          /* 0x0B576A */
        wr16(m, a5 + 0x7122u, 0x058Fu);                  /* 0x0B576E */
        wr8(m, a5 + 0x7124u, rd8(m, a0));                /* 0x0B5772 */
        wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));           /* 0x0B5774 */
        wr8(m, a5 + 0x7126u, (uint8_t)d0);               /* 0x0B5778 */
        push_long(m, r, 0x000B577Eu);                    /* 0x0B577A bsr.w $b55ea */
        s0B55EA(m, r);
    }
    r->a[2] = a5 + 0x7122u;                              /* 0x0B577E */
    wr16(m, a5 + 0x7122u, 0x068Du);                      /* 0x0B5782 */
    wr8(m, a5 + 0x7124u, rd8(m, a0));                    /* 0x0B5786 */
    wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));               /* 0x0B5788 */
    wr8(m, a5 + 0x7126u, rd8(m, a0 + 3u));               /* 0x0B578C */
    wr8(m, a5 + 0x7127u, rd8(m, a0 + 4u));               /* 0x0B5790 */
    push_long(m, r, 0x000B5798u);                        /* 0x0B5794 bsr.w $b55ea */
    s0B55EA(m, r);

    r->a[2] = a5 + 0x7122u;                              /* 0x0B5798 */
    wr16(m, a5 + 0x7122u, 0x068Eu);                      /* 0x0B579C */
    wr8(m, a5 + 0x7124u, rd8(m, a0));                    /* 0x0B57A0 */
    wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));               /* 0x0B57A2 */
    wr8(m, a5 + 0x7126u, rd8(m, a0 + 5u));               /* 0x0B57A6 */
    wr8(m, a5 + 0x7127u, rd8(m, a0 + 1u));               /* 0x0B57AA */
    push_long(m, r, 0x000B57B2u);                        /* 0x0B57AE bsr.w $b55ea */
    s0B55EA(m, r);

    r->a[2] = rd32(m, r->a[7]);                          /* 0x0B57B2 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));                    /* 0x0B57B4 */
    r->a[7] += 4u;                                       /* 0x0B57B8 rts */
}

/* ROM 0x0B562A: sound command dispatcher: gate on A5 flags, look the record up
 * in the table at A5+$709C, then call its mode handler with A1 = DPRAM and
 * D1 = current ring index. */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d2, mode, d1w;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)                /* 0x0B562A bmi.b $b563e */
        goto l3e;
    if (rd8(m, a5 - 0x5D50u) == 0u) {                    /* 0x0B5630 beq.b $b563c */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x5CF7u) != 0u)                      /* 0x0B5636 bne.b $b563e */
        goto l3e;
    r->a[7] += 4u;                                       /* 0x0B563C rts */
    return 0;

l3e:
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {              /* 0x0B563E bmi.b $b563c */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, a5 + 0x70A0u) != 0u)                      /* 0x0B5648 bne.b $b5688 */
        goto l688;
    d0 = rd16(m, r->a[7] + 0x1Cu);                       /* 0x0B564E move.w $1c(a7),d0 */
    if ((int16_t)d0 < 0)                                 /* 0x0B5652 bmi.b $b5688 */
        goto l688;
    d2 = rd16(m, 0x0B5EB4u);                             /* 0x0B5654 move.w $b5eb4.l,d2 */
    if ((int16_t)d0 > (int16_t)d2)                       /* 0x0B565A cmp.w d2,d0 ; bgt.b $b5688 */
        goto l688;

    r->a[1] = 0x00C00000u;                               /* 0x0B565E lea.l $c00000.l,a1 */
    d1w = (uint16_t)(rd16(m, r->a[1] + 0x480u) >> 1);    /* 0x0B5664..0x0B5668 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    r->a[0] = rd32(m, a5 + 0x709Cu);                     /* 0x0B566A movea.l $709c(a5),a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0B566E */
    mode = rd8(m, r->a[0]);                              /* 0x0B5674 move.b (a0)+,d0 */
    r->a[0] += 1u;

    /* 0x0B5676 move.w $b568e(pc,d0.w),d0 ; 0x0B567E jsr $b568e(pc,d0.w):
     * table of 16-bit offsets based at 0x0B568E. Mode 2 is the one the
     * captures issue; other modes are not translated yet. */
    (void)rd16(m, 0x0B568Eu + (uint32_t)mode * 2u);
    if (mode != 2u) {
        return -1;                                       /* (no capture reaches it yet, not counted) */
    }
    push_long(m, r, 0x000B5682u);                        /* 0x0B567E jsr $b574e */
    s0B574E(m, r);

    d1w = (uint16_t)r->d[1];
    wr16(m, r->a[1] + 0x480u, (uint16_t)(d1w + d1w));    /* 0x0B5682 add.w d1,d1 ; 0x0B5684 move.w d1,$480(a1) */

l688:
    /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                       /* 0x0B568C rts */
    return 0;
}

int Gl_0269AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x82u, (uint8_t)(rd8(m, a4 + 0x82u) + 1u)); /* 0x0269AE addq.b #$1,$82(a4) */
    wr8(m, a4 + 0x83u, 0u);                              /* 0x0269B2 clr.b $83(a4) */
    wr32(m, a4 + 0xC0u, 0x000266E8u);                    /* 0x0269B6 move.l #$266e8,$c0(a4) */
    r->a[4] = rd32(m, r->a[7]);                          /* 0x0269BE movea.l (a7)+,a4 */
    r->a[7] += 4u;

    push_word(m, r, 0x0009u);                            /* 0x0269C0 move.w #$9,-(a7) */
    push_long(m, r, 0x000269CAu);                        /* 0x0269C4 jsr $b562a.l */
    if (s0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x0269CA addq.l #$2,a7 */
    r->a[7] += 4u;                                       /* 0x0269CC rts */
    return 0;
}

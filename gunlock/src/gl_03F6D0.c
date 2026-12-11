/* ROM 0x03F6D0: arm a debris object: drain the two queued award requests at
 * A4+0x3C (0x0308B8 = lea A4+0x3C ; 0x0308BC), bump A5-0x4732, apply the
 * 0x027CAE palette step, set the frame byte/timer, then tail-jump into the
 * 0x03AF72 breakup start.
 *
 * 0x03AF72 is already translated (gl_03AF72.c) but its 0x0B562A sound gate
 * returns -1 on the exact path every captured call takes (the gate falls
 * through to 0x0B5644, the sound-queue insert), so the tail-jump target is
 * reproduced here with the full 0x0B563E/0x0B574E/0x0B55EA chain copied from
 * gl_003BF6.c. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400). */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;           /* 0x0B55EA lea.l $7122(a5), a2 */
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);                /* 0x0B55EE..0x0B55F0 moveq #0,d0 ; move.b (a2)+, d0 */
    uint16_t d0 = (uint16_t)(cnt - 1u);        /* 0x0B55F6 subq.w #1, d0 */

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);   /* 0x0B55F2 move.b d0, (a1, d1.w) */
    goto step;                                 /* 0x0B55F8 bra.b $b55fe */
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);  /* 0x0B55FE..0x0B5600 addq.w #1, d1 ; andi.w #$3ff, d1 */
        if (d0-- == 0u) break;                 /* 0x0B5604 dbra d0, $b55fa */
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                             /* 0x0B5608 rts */
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet (optional 0x58F volume, 0x68D, 0x68E) into DPRAM via 0x0B55EA. */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);                   /* 0x0B574E..0x0B5750 moveq #0,d0 ; move.b (a0), d0 */
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3); /* 0x0B5752..0x0B5756 subi.w #1,d0 ; asl.w #3,d0 */
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u)); /* 0x0B5758 add.b $2(a0), d0 */
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off; /* 0x0B575C pea $7075(a5, d0.w) */
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);                         /* 0x0B5762 move.b $7075(a5, d0.w), d0 */
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {                           /* 0x0B5768 beq.b $b577e */
        a2 = a5 + 0x7122u;                     /* 0x0B576A lea.l $7122(a5), a2 */
        wr16(m, a2, 0x058Fu); a2 += 2u;        /* 0x0B576E move.w #$58f, (a2)+ */
        wr8(m, a2++, rd8(m, a0));              /* 0x0B5772 move.b (a0), (a2)+ */
        wr8(m, a2++, rd8(m, a0 + 2u));         /* 0x0B5774 move.b $2(a0), (a2)+ */
        wr8(m, a2++, cur);                     /* 0x0B5778 move.b d0, (a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);          /* 0x0B577A bsr.w $b55ea */
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;                         /* 0x0B577E lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Du); a2 += 2u;            /* 0x0B5782 move.w #$68d, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                  /* 0x0B5786 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));             /* 0x0B5788 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 3u));             /* 0x0B578C move.b $3(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 4u));             /* 0x0B5790 move.b $4(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);              /* 0x0B5794 bsr.w $b55ea */
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;                         /* 0x0B5798 lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Eu); a2 += 2u;            /* 0x0B579C move.w #$68e, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                  /* 0x0B57A0 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));             /* 0x0B57A2 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 5u));             /* 0x0B57A6 move.b $5(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 1u));             /* 0x0B57AA move.b $1(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);              /* 0x0B57AE bsr.w $b55ea */
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);                     /* 0x0B57B2 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));               /* 0x0B57B4 move.b $5(a0), (a2) */
    r->a[7] += 4u;                             /* 0x0B57B8 rts */
    return 0;
}

/* ROM 0x0B563E: play sound command index (word at SP+4) if sound boot flag A5-0x7F5C >= 0. */
static int sGl_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) { /* 0x0B563E..0x0B5642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                         /* 0x0B563C rts */
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2); /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) goto out;  /* 0x0B5648..0x0B564C (no capture reaches it yet, not counted) */
    cmd = (int16_t)rd16(m, sp + 4u);           /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0) goto out;                     /* 0x0B5652 (no capture reaches it yet, not counted) */
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);   /* 0x0B5654 move.w $b5eb4.l, d2 */
    if (cmd > max_cmd) goto out;               /* 0x0B565A..0x0B565C (no capture reaches it yet, not counted) */

    a1 = 0x00C00000u;                          /* 0x0B565E lea.l $c00000.l, a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664..0x0B5668 move.w $480(a1), d1 ; lsr.w #1, d1 */
    a0 = rd32(m, a5 + 0x709Cu);                /* 0x0B566A movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4)); /* 0x0B566E movea.l (a0, d0.w * 4), a0 */
    op = rd8(m, a0++);                         /* 0x0B5672..0x0B5674 moveq #0, d0 ; move.b (a0)+, d0 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 move.w $b568e(pc, d0.w*2), d0 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);              /* 0x0B567E jsr $b568e(pc, d0.w) */
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;                             /* 0x0B568E other handlers (no capture reaches yet, not counted) */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                  /* 0x0B5682 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1);                  /* 0x0B5684 move.w d1, $480(a1) */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2; /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                         /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0B562A: sound command gate; when it falls through it enters 0x0B563E
 * (a branch, not a call: the 0x3AF7C return address is already on the stack). */
static int af72_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 ||                    /* 0x0B562A..0x0B562E tst.b ; bmi */
         (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u)) && /* 0x0B5630..0x0B563A */
        (int8_t)rd8(m, a5 - 0x7F5Cu) >= 0) {                    /* 0x0B563E tst.b ; 0x0B5642 bmi */
        return sGl_0B563E(m, r);                                /* 0x0B5644 sound queue insert */
    }
    r->a[7] += 4u;                                              /* 0x0B563C rts */
    return 0;
}

/* ROM 0x03B842: queue the next unscaled debris frame (copy of gl_03AF72.c). */
static int af72_unscaled_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->a[0] = rd32(m, object + 0x60u); /* 0x03B842 */
    int8_t frame = (int8_t)rd8(m, r->a[0]++); /* 0x03B846 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B848 */
    if (frame < 0) { /* 0x03B84A */
        wr16(m, object, 0u); /* 0x03B868 */
        r->a[7] += 4u; /* 0x03B86A */
        return 0;
    }
    wr32(m, object + 0x60u, r->a[0]); /* 0x03B84C */
    r->d[0] = rd32(m, object + 8u); /* 0x03B850 */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u)); /* 0x03B856 */
    r->a[0] = rd32(m, object + 0x64u); /* 0x03B85A */
    uint32_t callback = rd32(m, object + 0x6Cu);
    push_long(m, r, callback); /* 0x03B85E */
    if (Gl_029BD8(m, r) < 0) /* 0x03B862 */
        return -1;
    if (callback == 0x03B86Cu)
        return Gl_03B86C(m, r);
    if (callback == 0x03B886u)
        return Gl_03B886(m, r);
    return -1;
}

/* ROM 0x03AF72: start debris and spawn a child when the cooldown expires
 * (copy of gl_03AF72.c with the 0x0B562A gate above). */
static int af72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u); /* 0x03AF72 */
    push_long(m, r, 0x03AF7Cu); /* 0x03AF76 */
    if (af72_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x03AF7C */
    wr8(m, object + 0x41u, rd8(m, object + 0x47u)); /* 0x03AF7E */
    wr16(m, object + 0x42u, 0u); /* 0x03AF84 */
    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 3u); /* 0x03AF88 */
    wr16(m, a5 + 0x6218u, timer);
    if ((int16_t)timer < 0) { /* 0x03AF8C */
        unsigned rotation = rd16(m, object + 2u) & 31u; /* 0x03AF90 / 0x03AF94 */
        r->d[6] = set_word(r->d[6], rotation);
        uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x03AF98 */
        r->d[7] = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x03AF9C */
        timer = (r->d[7] & 7u) + 4u; /* 0x03AF9E / 0x03AFA0 / 0x03AFA4 */
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, a5 + 0x6218u, timer); /* 0x03AFA6 */
        r->d[4] <<= 24; /* 0x03AFAA / 0x03AFAC */
        push_long(m, r, 0x03AFB6u); /* 0x03AFB2 */
        if (Gl_03AE34(m, r) < 0)
            return -1;
    }

    wr32(m, object + 0x60u, 0x03B9D7u); /* 0x03B640 */
    wr32(m, object + 0x64u, 0x0C4D08u); /* 0x03B648 */
    wr32(m, object + 0x6Cu, 0x03B86Cu);
    r->d[0] = set_word(r->d[0], (rd8(m, object + 0x41u) & 0xC0u) + 10u); /* 0x03B7CE..0x03B7D6 */
    wr16(m, object + 0x46u, (uint16_t)r->d[0]); /* 0x03B7DA */
    r->d[0] = set_word(r->d[0], 0u); /* 0x03B7DE / 0x03B7E2 */
    wr32(m, object + 4u, 0x03B842u); /* 0x03B83A */
    return af72_unscaled_frame(m, r);
}

int Gl_03F6D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = 0x100u;                                    /* 0x03F6D0 move.l #$100,d0 */

    push_long(m, r, 0x03F6DCu);                          /* 0x03F6D6 jsr $308b8 */
    r->a[0] = a4 + 0x3Cu;                                /* 0x0308B8 lea $3c(a4),a0 */
    if (Gl_0308BC(m, r) < 0)
        return -1;

    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u)); /* 0x03F6DC addq.w #$1,-$4732(a5) */

    push_long(m, r, 0x03F6E6u);                          /* 0x03F6E0 jsr $27cae */
    if (Gl_027CAE(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x2Eu);                  /* 0x03F6E6 move.w #$2e,d0 */
    wr8(m, a4 + 0x41u, 0x2Eu);                           /* 0x03F6EA move.b d0,$41(a4) */
    wr16(m, a4 + 0x42u, 0u);                             /* 0x03F6EE clr.w $42(a4) */
    r->d[4] = 0u;                                        /* 0x03F6F2 moveq #$0,d4 */

    return af72(m, r);                                   /* 0x03F6F4 jmp $3af72 */
}

/* ROM 0x14E580: per-frame driver of the three foreground machines: it ticks
 * their animation timers (tables at 0x14E5F8), enqueues one sprite descriptor
 * per machine per frame onto queues A5+0x1CF0/1CF2/1CF4, cycles the lit
 * windows (0x14ED04) and raises A5+0x3732 from the coin/service inputs.
 *
 * The 0x14E5EE trap #5 is the kernel task yield (Kern_001F78), so the loop
 * spans frames. The capture (elvactr/work/recipes/14E580.env) pokes the
 * A5+0x3732 coin flag so the bne at 0x14E5EA returns on every injected call,
 * and a second run forces the third timer to reload table[9] = 0xFFFF for the
 * bmi exit at 0x14E5D2. Both exits are covered; only the trap/bra-back path
 * (next frame) is not, and it returns -1 as "not decompiled". */
#include "ea_auto.h"

/* word/long table entry of a PC-relative indexed operand: the ROM uses
 * (bd,PC,Xn); the PC is the address of the extension word. */
static uint16_t ptbl_w(const f3mem_t *m, uint32_t base, uint16_t idx)
{
    return rd16(m, base + (uint32_t)(int32_t)(int16_t)idx * 2u);
}

static uint32_t ptbl_l(const f3mem_t *m, uint32_t base, uint16_t idx)
{
    return rd32(m, base + (uint32_t)(int32_t)(int16_t)idx * 4u);
}

/* append one 18-byte descriptor to the queue whose head lives at A5+queue:
 *   {ptr.l, 0, 0, y, x, frame, 0, 0}.  slot counts down A5+slots. */
static void enqueue(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                    uint16_t slots_off, uint32_t queue_off, uint16_t x,
                    uint16_t y, uint16_t frame, uint32_t ptr)
{
    uint32_t a0 = rd32(m, a5 + queue_off);
    uint16_t slots = rd16(m, a5 + slots_off);

    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, frame);
    a0 -= 2u;
    wr16(m, a0, y);
    a0 -= 2u;
    wr16(m, a0, x);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 4u;
    wr32(m, a0, ptr);
    wr16(m, a5 + slots_off, (uint16_t)(slots - 1u));
    wr32(m, a5 + queue_off, a0);
    /* the ROM leaves A0 on the descriptor it just wrote */
    r->a[0] = a0;
}

/* ---- callee 0x14E60C: one descriptor per lit window (queue 0x1D08) ----- */
static void h_14E60C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    static const struct { uint16_t ctr, x; } w[3] = {
        { 0x3752u, 0x0058u }, { 0x3758u, 0x00B8u }, { 0x375Eu, 0x0118u }
    };
    int i;

    for (i = 0; i < 3; i++) {
        uint16_t d0 = rd16(m, a5 + w[i].ctr);       /* 14E60C/14E648/14E684 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0u)                                /* 14E610 beq */
            continue;
        if (d0 >= 9u)                                /* 14E614 cmpi.w #9,bcc */
            continue;
        if (rd16(m, a5 + 0x1CF4u) == 0u)             /* 14E61C tst/beq */
            continue;
        r->a[0] = rd32(m, a5 + 0x1D08u);             /* 14E622 */
        enqueue(m, r, a5, 0x1CF4u, 0x1D08u, w[i].x, 0x0018u, 0x0014u,
                0x0003AD0Au);  /* 14E62A #$14 frame, 14E632 x */
    }
    r->a[7] += 4u;                                   /* rts */
}

/* ---- callee 0x14EA80: descriptors for the "hit" overlay (queue 0x1D04) - */
static void h_14EA80(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, r->a[0]);                        /* 14EA80 movem.l a0,-(a7) */

    d0 = rd16(m, a5 + 0x3750u);                      /* 14EA84 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, a5 + 0x1CF2u) != 0u) {               /* 14EA88 tst/beq */
        r->a[0] = rd32(m, a5 + 0x1D04u);             /* 14EA8E */
        enqueue(m, r, a5, 0x1CF2u, 0x1D04u, 0x0010u, 0x0034u,
                ptbl_w(m, 0x14EB26u, d0), 0x00050A32u);  /* 14EA96 */
    }

    d0 = rd16(m, a5 + 0x3756u);                      /* 14EAB8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, a5 + 0x1CF2u) != 0u) {               /* 14EABC */
        r->a[0] = rd32(m, a5 + 0x1D04u);             /* 14EAC2 */
        enqueue(m, r, a5, 0x1CF2u, 0x1D04u, 0x0070u, 0x0034u,
                ptbl_w(m, 0x14EB2Au, d0), 0x0004C89Au);  /* 14EACA */
    }

    d0 = rd16(m, a5 + 0x375Cu);                      /* 14EAEC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, a5 + 0x1CF2u) != 0u) {               /* 14EAF0 */
        r->a[0] = rd32(m, a5 + 0x1D04u);             /* 14EAF6 */
        enqueue(m, r, a5, 0x1CF2u, 0x1D04u, 0x00D0u, 0x0034u,
                ptbl_w(m, 0x14EB2Eu, d0), 0x00048FD2u);  /* 14EAFE */
    }

    r->a[0] = rd32(m, r->a[7]);                       /* 14EB20 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                    /* 14EB24 rts */
}

/* ---- callee 0x14EB32: animated parts, pointer from 0x14EBEE/EC2E/EC6E --- */
static void h_14EB32(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    struct { uint16_t ctr, part, x; uint32_t ptr_tbl; } b[3] = {
        { 0x3752u, 0x3750u, 0x0010u, 0x14EBEEu },
        { 0x3758u, 0x3756u, 0x0070u, 0x14EC2Eu },
        { 0x375Eu, 0x375Cu, 0x00D0u, 0x14EC6Eu }
    };
    int i;

    push_long(m, r, r->a[0]);                        /* 14EB32 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);

    for (i = 0; i < 3; i++) {
        uint16_t d0 = rd16(m, a5 + b[i].ctr);
        uint16_t d1 = rd16(m, a5 + b[i].part);

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (rd16(m, a5 + 0x1CF4u) == 0u)             /* 14EB3E tst/beq */
            continue;
        r->a[0] = rd32(m, a5 + 0x1D08u);             /* 14EB44 */
        enqueue(m, r, a5, 0x1CF4u, 0x1D08u, b[i].x, 0x0020u,
                ptbl_w(m, 0x14EBEAu, d1), ptbl_l(m, b[i].ptr_tbl, d0));
    }

    r->d[0] = rd32(m, r->a[7]);                      /* 14EBE4 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                   /* 14EBE8 rts */
}

/* ---- callee 0x14ECAE: cycle the 14 lit-floor cells (queue 0x1D00) ------ */
static void h_14ECAE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a5 + 0x3762u) - 1u);     /* 14ECAE subq.w #1 */
    wr16(m, a5 + 0x3762u, d0);
    if ((int16_t)d0 > 0)                             /* 14ECB2 bgt */
        goto pick;
    wr16(m, a5 + 0x3762u, 4u);                       /* 14ECB6 */
    d0 = (uint16_t)(rd16(m, a5 + 0x3764u) + 1u);     /* 14ECBC addq.w #1 */
    wr16(m, a5 + 0x3764u, d0);
    if (d0 > 0x000Du) {                              /* 14ECC0 cmpi.w #$d,bls */
        wr16(m, a5 + 0x3764u, 0u);                   /* 14ECCA */
    }

pick:                                                /* 14ECD0 */
    d0 = rd16(m, a5 + 0x3764u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, a5 + 0x1CF0u) != 0u) {               /* 14ECD4 tst/beq */
        r->a[0] = rd32(m, a5 + 0x1D00u);             /* 14ECDA */
        enqueue(m, r, a5, 0x1CF0u, 0x1D00u, 0x0008u, 0x0000u, 0x0016u,
                ptbl_l(m, 0x14ED04u, d0));           /* 14ECF2 */
    }
    r->a[7] += 4u;                                   /* 14ED02 rts */
}

/* ---- callee 0x14EE18: coin/service inputs raise A5+0x3732 -------------
 * Leaves the TST of 0x3732 in the condition codes, so it returns the flags. */
static int h_14EE18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {      /* 14EE18 btst.b #0 */
        uint16_t d1 = (uint16_t)((r->d[1] & 0xFF00u) | rd8(m, a5 - 0x7F47u));
        d1 &= 0x30u;                                 /* 14EE26 andi.w #$30 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 != 0u)                                /* 14EE2A beq */
            wr16(m, a5 + 0x3732u, 1u);               /* 14EE2E */
    }
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {      /* 14EE34 btst.b #1 */
        uint16_t d1 = (uint16_t)((r->d[1] & 0xFF00u) | rd8(m, a5 - 0x7F43u));
        d1 &= 0x30u;                                 /* 14EE42 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 != 0u)                                /* 14EE46 beq */
            wr16(m, a5 + 0x3732u, 1u);               /* 14EE4A */
    }
    r->a[7] += 4u;                                   /* 14EE54 rts */
    return rd16(m, a5 + 0x3732u) != 0u;              /* 14EE50 tst.w */
}

int Ea_14E580(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, t;

    push_long(m, r, r->d[0]);                        /* 14E580 movem.l d0,-(a7) */

    for (;;) {
        /* 14E584: three independent frame timers counted down from 0x14E5F8 */
        t = (uint16_t)(rd16(m, a5 + 0x3754u) - 1u);
        wr16(m, a5 + 0x3754u, t);
        if (t == 0u) {                               /* 14E588 bne */
            d0 = (uint16_t)(rd16(m, a5 + 0x3752u) + 1u);
            wr16(m, a5 + 0x3752u, d0);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, a5 + 0x3754u, ptbl_w(m, 0x14E5F8u, d0)); /* 14E594 */
        }

        t = (uint16_t)(rd16(m, a5 + 0x375Au) - 1u);  /* 14E59E */
        wr16(m, a5 + 0x375Au, t);
        if (t == 0u) {                               /* 14E5A2 bne */
            d0 = (uint16_t)(rd16(m, a5 + 0x3758u) + 1u);
            wr16(m, a5 + 0x3758u, d0);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, a5 + 0x375Au, ptbl_w(m, 0x14E5F8u, d0)); /* 14E5AE */
        }

        t = (uint16_t)(rd16(m, a5 + 0x3760u) - 1u);  /* 14E5B8 */
        wr16(m, a5 + 0x3760u, t);
        if (t == 0u) {                               /* 14E5BC bne */
            d0 = (uint16_t)(rd16(m, a5 + 0x375Eu) + 1u);
            wr16(m, a5 + 0x375Eu, d0);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            t = ptbl_w(m, 0x14E5F8u, d0);            /* 14E5C8 */
            wr16(m, a5 + 0x3760u, t);
            if ((int16_t)t < 0)                      /* 14E5D2 bmi */
                break;
        }

        push_long(m, r, 0x14E5DAu);                  /* 14E5D6 bsr $14e60c */
        h_14E60C(m, r);
        push_long(m, r, 0x14E5DEu);                  /* 14E5DA bsr $14ea80 */
        h_14EA80(m, r);
        push_long(m, r, 0x14E5E2u);                  /* 14E5DE bsr $14eb32 */
        h_14EB32(m, r);
        push_long(m, r, 0x14E5E6u);                  /* 14E5E2 bsr $14ecae */
        h_14ECAE(m, r);
        push_long(m, r, 0x14E5EAu);                  /* 14E5E6 bsr $14ee18 */
        if (h_14EE18(m, r))                          /* 14E5EA bne */
            break;
        /* 14E5EE trap #5 = the kernel task yield (Kern_001F78), then 14E5F0
         * bra back to 14E584 on the next frame. A frame yield ends the call
         * here: the continuation belongs to the kernel, so report the pass as
         * "not decompiled" rather than spin (no capture reaches it). */
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                      /* 14E5F2 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 14E5F6 rts */
    return 0;
}

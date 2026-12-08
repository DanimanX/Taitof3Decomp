/* ROM 0x045524: handler of the A4+0x260 sub-block (installed at A4+0x268 by
 * 0x454D0). The word counter A4+0x262 counts down; while it is non-negative the
 * block just re-derives its A4+0x26C/+0x270 position from the owner position
 * (fragment 0x454D6, +0x1800/-0x3200). When it expires the handler is set to
 * 0x45542, the counter is cleared, sound 0x31 is requested through 0xB562A and
 * the code falls straight into the 0x45542 body.
 */
#include "gl_auto.h"

/* ROM 0xB562A: sound-request gate (sound-FIFO part not decompiled -> -1). */
static int snd_b562a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int go = 0;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {        /* 0x0B562A tst.b -$5d1c(a5) ; bmi $b563e */
        go = 1;
    } else if (rd8(m, a5 - 0x5D50u) == 0u) {       /* 0x0B5630 tst.b -$5d50(a5) ; beq rts */
        return 0;
    } else if (rd8(m, a5 - 0x5CF7u) != 0u) {       /* 0x0B5636 tst.b -$5cf7(a5) ; bne $b563e */
        go = 1;
    } else {
        return 0;                                  /* 0x0B563C rts */
    }
    if (go && (int8_t)rd8(m, a5 - 0x7F5Cu) < 0)    /* 0x0B5642 bmi rts */
        return 0;
    return -1;                                     /* 0x0B5644.. sound FIFO, not decompiled */
}

/* ROM 0x045542 body (see gl_045542.c). */
static int tick45542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t p, d5;
    int32_t s0, s1;
    uint8_t b;

    p = rd32(m, a4 + 0x264u);                      /* 0x045542 cmpi.l #$fffe1400,([$264,a4],$c) */
    if ((int32_t)rd32(m, p + 0x0Cu) < (int32_t)0xFFFE1400u) {
        wr16(m, p, 0u);                            /* 0x0455DE clr.w ([$264,a4]) */
        wr16(m, a4 + 0x260u, 0u);                  /* 0x0455E4 clr.w $260(a4) */
        r->a[7] += 4u;                             /* 0x0455E8 rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x278u);                /* 0x045552 */
    r->d[1] = rd32(m, a4 + 0x27Cu);                /* 0x045556 */
    s0 = (int32_t)r->d[0] >> 5;                    /* 0x04555A asr.l #5,d0 */
    s1 = (int32_t)r->d[1] >> 5;                    /* 0x04555C asr.l #5,d1 */
    r->d[0] = (uint32_t)s0;
    r->d[1] = (uint32_t)s1;
    if ((uint32_t)s0 > 1u || (uint32_t)s1 > 1u) {  /* 0x04555E..0x04556C */
        wr32(m, a4 + 0x278u, rd32(m, a4 + 0x278u) - (uint32_t)s0); /* 0x045578 */
        r->d[0] = rd32(m, a4 + 0x278u);            /* 0x04557C */
        wr32(m, a4 + 0x26Cu, rd32(m, a4 + 0x26Cu) + r->d[0]);     /* 0x045580 */
        wr32(m, a4 + 0x27Cu, rd32(m, a4 + 0x27Cu) - (uint32_t)s1); /* 0x045584 */
        r->d[1] = rd32(m, a4 + 0x27Cu);            /* 0x045588 */
        r->d[1] += rd32(m, a5 - 0x294Cu);          /* 0x04558C */
        wr32(m, a4 + 0x270u, rd32(m, a4 + 0x270u) + r->d[1]);     /* 0x045590 */
    } else {
        r->d[0] = rd32(m, a5 - 0x294Cu);           /* 0x04556E */
        wr32(m, a4 + 0x270u, rd32(m, a4 + 0x270u) + r->d[0]);     /* 0x045572 */
    }
    d5 = rd16(m, a4 + 0x262u);                     /* 0x045594 move.w $262(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    b = rd8(m, 0x0455CCu + (uint32_t)(int32_t)(int16_t)d5); /* 0x045598 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    if ((b & 0x80u) != 0u) {                       /* 0x04559E bmi.b $455ca */
        r->a[7] += 4u;                             /* 0x0455CA rts */
        return 0;
    }
    wr16(m, a4 + 0x262u, (uint16_t)(d5 + 1u));     /* 0x0455A0 addq.w #1,$262(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x0455A4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x2800u;                            /* 0x0455AA */
    r->d[1] -= 0x3800u;                            /* 0x0455B0 */
    r->d[2] += 0x100u;                             /* 0x0455B6 */
    r->d[3] = 0x0Au;                               /* 0x0455BC moveq #$a,d3 */
    r->a[0] = 0x000C5200u;                         /* 0x0455BE lea.l $c5200.l,a0 */
    return Gl_029BD8(m, r);                        /* 0x0455C4 jmp $29bd8.l */
}

int Gl_045524(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    int rc;

    w = (uint16_t)(rd16(m, a4 + 0x262u) - 1u);     /* 0x045524 subq.w #1,$262(a4) */
    wr16(m, a4 + 0x262u, w);
    if ((int16_t)w >= 0) {                         /* 0x045528 bpl.b $454d6 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x0454D6 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] += 0x1800u;                        /* 0x0454DC addi.l #$1800,d0 */
        r->d[1] -= 0x3200u;                        /* 0x0454E2 subi.l #$3200,d1 */
        wr32(m, a4 + 0x26Cu, r->d[0]);             /* 0x0454E8 movem.l d0-d1,$26c(a4) */
        wr32(m, a4 + 0x270u, r->d[1]);
        r->a[7] += 4u;                             /* 0x0454EE rts */
        return 0;
    }
    wr32(m, a4 + 0x268u, 0x00045542u);             /* 0x04552A move.l #$45542,$268(a4) */
    wr16(m, a4 + 0x262u, 0u);                      /* 0x045532 clr.w $262(a4) */
    push_word(m, r, 0x0031u);                      /* 0x045536 move.w #$31,-(a7) */
    push_long(m, r, 0x045540u);                    /* 0x04553A jsr $b562a.l */
    rc = snd_b562a(m, r);
    r->a[7] += 2u;                                 /* 0x045540 addq.l #2,a7 */
    if (rc < 0)
        return -1;
    return tick45542(m, r);                        /* falls into 0x45542 */
}

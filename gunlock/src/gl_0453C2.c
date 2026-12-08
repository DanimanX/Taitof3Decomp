/* ROM 0x0453C2: handler of the A4+0x240 sub-block (installed at A4+0x248 by
 * 0x4536E). The word counter A4+0x242 counts down; while it is non-negative the
 * block just re-derives its A4+0x24C/+0x250 position from the owner position
 * (fragment 0x45374). When it expires the handler is set to the 0x453E0 tick,
 * the counter is cleared, sound 0x31 is requested through 0xB562A and the code
 * falls straight into the 0x453E0 body.
 */
#include "gl_auto.h"

/* ROM 0xB562A: sound-request gate. The sound-FIFO part (0x0B5644: push of
 * D0-D2/A0-A2, the 0xB5EB4 id limit, the 0x40F09C command-pointer table and the
 * 0xB568E jump table into the sound engine) is not decompiled: return -1 when it
 * would be entered. */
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

/* ROM 0x0453E0 body (shared: reached from 0x453C2 / 0x4536E and entered
 * directly as Gl_0453E0). See gl_0453E0.c for the full comment. */
static int tick453e0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t p, d5;
    int32_t s0, s1;
    uint8_t b;

    p = rd32(m, a4 + 0x244u);                      /* 0x0453E0 cmpi.l #$fffe1400,([$244,a4],$c) */
    if ((int32_t)rd32(m, p + 0x0Cu) < (int32_t)0xFFFE1400u) {
        wr16(m, p, 0u);                            /* 0x04547C clr.w ([$244,a4]) */
        wr16(m, a4 + 0x240u, 0u);                  /* 0x045482 clr.w $240(a4) */
        r->a[7] += 4u;                             /* 0x045486 rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x258u);                /* 0x0453F0 */
    r->d[1] = rd32(m, a4 + 0x25Cu);                /* 0x0453F4 */
    s0 = (int32_t)r->d[0] >> 5;                    /* 0x0453F8 asr.l #5,d0 */
    s1 = (int32_t)r->d[1] >> 5;                    /* 0x0453FA asr.l #5,d1 */
    r->d[0] = (uint32_t)s0;
    r->d[1] = (uint32_t)s1;
    if (s0 >= -1 && (uint32_t)s1 <= 1u) {          /* 0x0453FC..0x04540A */
        r->d[0] = rd32(m, a5 - 0x294Cu);           /* 0x04540C */
        wr32(m, a4 + 0x250u, rd32(m, a4 + 0x250u) + r->d[0]); /* 0x045410 */
    } else {
        wr32(m, a4 + 0x258u, rd32(m, a4 + 0x258u) - (uint32_t)s0); /* 0x045416 */
        r->d[0] = rd32(m, a4 + 0x258u);            /* 0x04541A */
        wr32(m, a4 + 0x24Cu, rd32(m, a4 + 0x24Cu) + r->d[0]);     /* 0x04541E */
        wr32(m, a4 + 0x25Cu, rd32(m, a4 + 0x25Cu) - (uint32_t)s1); /* 0x045422 */
        r->d[1] = rd32(m, a4 + 0x25Cu);            /* 0x045426 */
        r->d[1] += rd32(m, a5 - 0x294Cu);          /* 0x04542A */
        wr32(m, a4 + 0x250u, rd32(m, a4 + 0x250u) + r->d[1]);     /* 0x04542E */
    }
    d5 = rd16(m, a4 + 0x242u);                     /* 0x045432 move.w $242(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    b = rd8(m, 0x04546Au + (uint32_t)(int32_t)(int16_t)d5); /* 0x045436 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    if ((b & 0x80u) != 0u) {                       /* 0x04543C bmi.b $45468 */
        r->a[7] += 4u;                             /* 0x045468 rts */
        return 0;
    }
    wr16(m, a4 + 0x242u, (uint16_t)(d5 + 1u));     /* 0x04543E addq.w #1,$242(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x045442 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x2800u;                            /* 0x045448 */
    r->d[1] -= 0x3800u;                            /* 0x04544E */
    r->d[2] += 0x100u;                             /* 0x045454 */
    r->d[3] = 0x0Au;                               /* 0x04545A moveq #$a,d3 */
    r->a[0] = 0x000C50E0u;                         /* 0x04545C lea.l $c50e0.l,a0 */
    return Gl_029BD8(m, r);                        /* 0x045462 jmp $29bd8.l */
}

int Gl_0453C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    int rc;

    w = (uint16_t)(rd16(m, a4 + 0x242u) - 1u);     /* 0x0453C2 subq.w #1,$242(a4) */
    wr16(m, a4 + 0x242u, w);
    if ((int16_t)w >= 0) {                         /* 0x0453C6 bpl.b $45374 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x045374 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] -= 0x1800u;                        /* 0x04537A subi.l #$1800,d0 */
        r->d[1] -= 0x3200u;                        /* 0x045380 subi.l #$3200,d1 */
        wr32(m, a4 + 0x24Cu, r->d[0]);             /* 0x045386 movem.l d0-d1,$24c(a4) */
        wr32(m, a4 + 0x250u, r->d[1]);
        r->a[7] += 4u;                             /* 0x04538C rts */
        return 0;
    }
    wr32(m, a4 + 0x248u, 0x000453E0u);             /* 0x0453C8 move.l #$453e0,$248(a4) */
    wr16(m, a4 + 0x242u, 0u);                      /* 0x0453D0 clr.w $242(a4) */
    push_word(m, r, 0x0031u);                      /* 0x0453D4 move.w #$31,-(a7) */
    push_long(m, r, 0x0453DEu);                    /* 0x0453D8 jsr $b562a.l */
    rc = snd_b562a(m, r);
    r->a[7] += 2u;                                 /* 0x0453DE addq.l #2,a7 */
    if (rc < 0)
        return -1;
    return tick453e0(m, r);                        /* falls into 0x453E0 */
}

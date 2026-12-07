/* ROM 0x002B32: Drain and execute queued palette commands from 0x40159C up to A5-0x5DA4 */
#include "gl_auto.h"

/* ROM 0x002B6C: Fade palette entries down by step toward black */
static void pal_fade_down(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d7 = rd16(m, a0);                   /* 0x002B6C move.w (a0)+, d7 */
    uint32_t a1;
    uint32_t d2, d3, d4, d0, d1, d6;

    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x002B6E..0x002B74 */
    a0 += 2u;
    d2 = rd16(m, a0);                            /* 0x002B76..0x002B78 moveq #0,d2; move.w (a0)+,d2 */
    a0 += 2u;
    d3 = d2;                                     /* 0x002B7A move.l d2, d3 */
    d4 = d2;                                     /* 0x002B7C move.l d2, d4 */
    d2 = (d2 >> 16) | (d2 << 16);                /* 0x002B7E swap d2 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 << 8) & 0xFFFFu); /* 0x002B80 lsl.w #$8, d3 */

    do {                                         /* 0x002B82..0x002BAE */
        d6 = rd32(m, a1);                        /* 0x002B82 move.l (a1), d6 */
        d1 = d6 & 0x00FF0000u;                   /* 0x002B84..0x002B86 */
        d1 -= d2;                                /* 0x002B8C sub.l d2, d1 */
        if ((int32_t)d1 < 0) {                   /* 0x002B8E bpl.b $2b92 */
            d1 = 0u;                             /* 0x002B90 moveq #0, d1 */
        }
        d0 = (d6 & 0x0000FF00u) - d3;            /* 0x002B92..0x002B9A */
        if ((int32_t)d0 >= 0) {                  /* 0x002B9C bmi.b $2ba0 */
            d1 += d0;                            /* 0x002B9E add.l d0, d1 */
        }
        d6 = (d6 & 0x000000FFu) - d4;            /* 0x002BA0..0x002BA6 */
        if ((int32_t)d6 >= 0) {                  /* 0x002BA8 bmi.b $2bac */
            d1 += d6;                            /* 0x002BAA add.l d6, d1 */
        }
        wr32(m, a1, d1);                         /* 0x002BAC move.l d1, (a1)+ */
        a1 += 4u;
    } while (d7-- != 0u);                        /* 0x002BAE dbra d7, $2b82 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
}

/* 0x002BB4 (no capture reaches it yet, not counted) */
static void pal_fade_to(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3, d4, d5, d6, d7;

    push_word(m, r, rd16(m, a0));                /* 0x002BB4 move.w (a0)+, -(a7) */
    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x002BB6..0x002BBC */
    a0 += 2u;
    d4 = rd16(m, a0);                            /* 0x002BBE..0x002BC0 */
    a0 += 2u;
    d5 = d4;                                     /* 0x002BC2 move.l d4, d5 */
    d6 = d4;                                     /* 0x002BC4 move.l d4, d6 */
    d4 = (d4 >> 16) | (d4 << 16);                /* 0x002BC6 swap d4 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 << 8) & 0xFFFFu); /* 0x002BC8 lsl.w #$8, d5 */

    for (;;) {                                   /* 0x002BCA..0x002C48 */
        uint16_t rem;

        d2 = rd32(m, a0);                        /* 0x002BCA move.l (a0)+, d2 */
        a0 += 4u;
        d3 = rd32(m, a1);                        /* 0x002BCC move.l (a1), d3 */

        d0 = d2 & 0x00FF0000u;                   /* 0x002BCE..0x002BD2 */
        d7 = d3 & 0x00FF0000u;                   /* 0x002BD0..0x002BD8 */
        if (d0 >= d7) {                          /* 0x002BDE..0x002BE0 bcs.b $2bec */
            d7 += d4;                            /* 0x002BE2 add.l d4, d7 */
            if (d7 > d0) {                       /* 0x002BE4..0x002BE6 bls.b $2bf4 */
                d7 = d0;                         /* 0x002BE8 move.l d0, d7 */
            }
        } else {
            d7 -= d4;                            /* 0x002BEC sub.l d4, d7 */
            if ((int32_t)d7 < (int32_t)d0) {     /* 0x002BEE..0x002BF0 bge.b $2bf4 */
                d7 = d0;                         /* 0x002BF2 move.l d0, d7 */
            }
        }

        d0 = d2 & 0x0000FF00u;                   /* 0x002BF4..0x002BF8 */
        d1 = d3 & 0x0000FF00u;                   /* 0x002BF6..0x002BFE */
        if (d0 >= d1) {                          /* 0x002C04..0x002C06 bcs.b $2c12 */
            d1 += d5;                            /* 0x002C08 add.l d5, d1 */
            if (d1 > d0) {                       /* 0x002C0A..0x002C0C bls.b $2c1c */
                d7 += d0;                        /* 0x002C0E add.l d0, d7 */
            } else {
                d7 += d1;                        /* 0x002C1C add.l d1, d7 */
            }
        } else {
            d1 -= d5;                            /* 0x002C12 sub.l d5, d1 */
            if ((int32_t)d1 < (int32_t)d0) {     /* 0x002C14..0x002C16 bge.b $2c1c */
                d7 += d0;                        /* 0x002C18 add.l d0, d7 */
            } else {
                d7 += d1;                        /* 0x002C1C add.l d1, d7 */
            }
        }

        d2 &= 0x000000FFu;                       /* 0x002C1E andi.l #$ff, d2 */
        d3 &= 0x000000FFu;                       /* 0x002C24 andi.l #$ff, d3 */
        if (d2 >= d3) {                          /* 0x002C2A..0x002C2C bcs.b $2c38 */
            d3 += d6;                            /* 0x002C2E add.l d6, d3 */
            if (d3 > d2) {                       /* 0x002C30..0x002C32 bls.b $2c42 */
                d7 += d2;                        /* 0x002C34 add.l d2, d7 */
            } else {
                d7 += d3;                        /* 0x002C42 add.l d3, d7 */
            }
        } else {
            d3 -= d6;                            /* 0x002C38 sub.l d6, d3 */
            if ((int32_t)d3 < (int32_t)d2) {     /* 0x002C3A..0x002C3C bge.b $2c42 */
                d7 += d2;                        /* 0x002C3E add.l d2, d7 */
            } else {
                d7 += d3;                        /* 0x002C42 add.l d3, d7 */
            }
        }

        wr32(m, a1, d7);                         /* 0x002C44 move.l d7, (a1)+ */
        a1 += 4u;
        rem = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x002C46 subq.w #1, (a7) */
        wr16(m, r->a[7], rem);
        if ((int16_t)rem < 0) {                  /* 0x002C48 bpl.b $2bca */
            break;
        }
    }

    r->a[7] += 2u;                               /* 0x002C4A addq.l #2, a7 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
}

static void drain_pal_queue(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    while (r->a[0] < rd32(m, a5 - 0x5DA4u)) {    /* 0x002B3E..0x002B42 cmpa.l -$5da4(a5),a0; bcc $2b28 */
        uint16_t cmd = rd16(m, r->a[0]);         /* 0x002B44 move.w (a0)+, d0 */

        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if (cmd == 0u) {                         /* 0x002B46..0x002B58 cmd 0: raw copy */
            uint16_t d7 = rd16(m, r->a[0]);      /* 0x002B58 move.w (a0)+, d7 */
            uint32_t a1;

            r->a[0] += 2u;
            a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x002B5A..0x002B60 */
            r->a[0] += 4u;                       /* 0x002B62 addq.l #2, a0 */
            do {                                 /* 0x002B64..0x002B66 */
                wr32(m, a1, rd32(m, r->a[0]));
                r->a[0] += 4u;
                a1 += 4u;
            } while (d7-- != 0u);
            r->a[1] = a1;
            r->d[7] = set_word(r->d[7], 0xFFFFu);
        } else if (cmd == 1u) {                  /* 0x002BB4 */
            pal_fade_to(m, r);
        } else if (cmd == 2u) {                  /* 0x002B6C */
            pal_fade_down(m, r);
        } else {
            return;
        }
    }

    wr32(m, a5 - 0x5DA4u, 0x0040159Cu);          /* 0x002B28 move.l #$40159c, -$5da4(a5) */
}

int Gl_002B32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x6A68u) != 0u) {            /* 0x002B32..0x002B36 tst.b -$6a68(a5); beq.b $2b3a */
        r->a[7] += 4u;                           /* 0x002B38 rts */
        return 0;
    }

    r->a[0] = a5 - 0x6A64u;                      /* 0x002B3A lea -$6a64(a5), a0 */
    drain_pal_queue(m, r);                       /* 0x002B3E..0x002B30 */
    r->a[7] += 4u;                               /* 0x002B30 rts */
    return 0;
}

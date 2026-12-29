/* ROM 0x0022C4: send a 10-char name record (tag at A6+8, string at A6+0xA) to the serial ring buffer. */
#include "pb_auto.h"

/* ROM 0x002488: enqueue one byte from SP+4 into the 128-byte ring at A5-0x24B0. */
static int s002488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x24B0u;                 /* 0x002488 lea -$24b0(a5),a0 */
    uint16_t d0 = rd16(m, a5 - 0x2430u);        /* 0x00248C move.w -$2430(a5),d0 */

    wr8(m, a0 + (uint32_t)(int16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x002490 */
    d0 = (uint16_t)(d0 + 1u);                   /* 0x002496 addq.w #1,d0 */
    if (d0 == 0x0080u) {                        /* 0x002498 */
        r->d[0] = 0u;                           /* 0x00249E (no capture reaches it yet, not counted) */
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }
    if ((uint16_t)r->d[0] == rd16(m, a5 - 0x242Eu)) { /* 0x0024A0 cmp.w -$242e(a5),d0 */
        r->d[0] = 0u;                           /* 0x0024A6 (no capture reaches it yet, not counted) */
    } else {
        wr16(m, a5 - 0x2430u, (uint16_t)r->d[0]); /* 0x0024AA */
        r->d[0] = 1u;                           /* 0x0024AE moveq #1,d0 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0024B0 rts */
    return 0;
}

/* ROM 0x0024B2: convert 32-bit unsigned value (A6+8) to ASCII digits in buf (A6+0xC), pad (A6+0x10), width (A6+0x12). */
static int s0024B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, a0, d4, d5, d7, q;
    uint16_t d1, d2, d3;

    push_long(m, r, r->a[6]);                   /* 0x0024B2 link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 28u;                             /* 0x0024B6 movem.l d1-d5/d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                      /* 0x0024BA */
    a0 = rd32(m, a6 + 12u);                     /* 0x0024BE */
    d1 = rd16(m, a6 + 16u);                     /* 0x0024C2 */
    d2 = rd16(m, a6 + 18u);                     /* 0x0024C6 */
    q = d7 / 0x2710u;                           /* 0x0024CA divu.w #$2710,d7 */
    if (q <= 0xFFFFu) {
        d7 = ((d7 % 0x2710u) << 16) | q;
    }
    d5 = (uint16_t)d7;                          /* 0x0024CE-0x0024D0 */
    d7 >>= 16;                                  /* 0x0024D2-0x0024D4 */
    d3 = 8u;                                    /* 0x0024D6 */
    d4 = 0x3E8u;                                /* 0x0024D8 */

    for (;;) {                                  /* 0x0024DE-0x00250C */
        uint16_t div = (uint16_t)d4;
        if (div != 0u) {
            uint32_t qq = d5 / div;
            if (qq <= 0xFFFFu) {
                d5 = ((d5 % div) << 16) | qq;
            }
        }
        if ((uint16_t)d5 > 0u || (int16_t)d3 <= 1) {
            break;
        }
        d3 = (uint16_t)(d3 - 1u);
        if (d3 == 4u) {
            d4 = 0x3E8u;
            d5 = d7;
        } else {
            uint32_t dq = d4 / 10u;
            if (dq <= 0xFFFFu) {
                d4 = ((d4 % 10u) << 16) | dq;
            }
            d4 &= 0xFFFFu;
            d5 >>= 16;
        }
    }

    d2 = (uint16_t)(d2 - d3);                   /* 0x00250E */
    while ((int16_t)d2 > 0) {                   /* 0x002510-0x00251A */
        wr8(m, a0++, (uint8_t)d1);
        d2 = (uint16_t)(d2 - 1u);
    }

    for (;;) {                                  /* 0x00251C-0x00254A */
        d5 |= 0x0030u;
        wr8(m, a0++, (uint8_t)d5);
        if ((int16_t)d3 <= 1) {
            break;
        }
        d3 = (uint16_t)(d3 - 1u);
        if (d3 == 4u) {
            d4 = 0x3E8u;
            d5 = d7;
        } else {
            uint32_t dq = d4 / 10u;
            if (dq <= 0xFFFFu) {
                d4 = ((d4 % 10u) << 16) | dq;
            }
            d4 &= 0xFFFFu;
            d5 >>= 16;
        }
        {
            uint16_t div = (uint16_t)d4;
            if (div != 0u) {
                uint32_t qq = d5 / div;
                if (qq <= 0xFFFFu) {
                    d5 = ((d5 % div) << 16) | qq;
                }
            }
        }
    }

    wr8(m, a0++, 0u);                           /* 0x00254C */
    r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x002550 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] = a6;                               /* 0x002554 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x002556 rts */
    return 0;
}

/* ROM 0x00242E: format value (A6+8) as 2*count digits and enqueue count packed BCD bytes. */
static int s00242E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6, a0;
    uint16_t d0, d2;
    uint8_t b0, b1;

    push_long(m, r, r->a[6]);                   /* 0x00242E link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 4u;                              /* 0x002432 movem.l d2,-(a7) */
    wr32(m, r->a[7], r->d[2]);

    d0 = (uint16_t)(rd16(m, a6 + 12u) << 1);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d0);
    push_word(m, r, 0x0030u);
    push_long(m, r, a5 - 0x242Cu);
    push_long(m, r, rd32(m, a6 + 8u));
    push_long(m, r, 0x00244Eu);
    if (s0024B2(m, r) < 0) return -1;
    r->a[7] += 12u;

    a0 = a5 - 0x242Cu;
    d2 = (uint16_t)(rd16(m, a6 + 12u) - 1u);
    do {
        b0 = (uint8_t)((uint8_t)(rd8(m, a0++) - 0x30u) << 4);
        b1 = (uint8_t)(rd8(m, a0++) - 0x30u);
        b0 |= b1;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b1;
        r->a[0] = a0;
        push_long(m, r, a0);
        r->a[7] -= 2u;
        wr8(m, r->a[7], b0);
        push_long(m, r, 0x002476u);
        if (s002488(m, r) < 0) return -1;
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[0] = a0;
    } while (d2-- != 0u);

    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] = a6;
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0022C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, a0;
    uint16_t d1;
    uint8_t d0;

    push_long(m, r, r->a[6]);                   /* 0x0022C4 link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;
    d0 = (uint8_t)(rd8(m, a6 + 8u) | 0xD0u);    /* 0x0022C8-0x0022CC */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->a[7] -= 2u;                              /* 0x0022D0 move.b d0,-(a7) */
    wr8(m, r->a[7], d0);
    push_long(m, r, 0x0022D6u);                 /* 0x0022D2 bsr.w $2488 */
    if (s002488(m, r) < 0) return -1;
    r->a[7] += 2u;                              /* 0x0022D6 addq.l #2,a7 */

    d1 = 9u;                                    /* 0x0022D8 moveq #9,d1 */
    r->d[1] = 9u;
    a0 = rd32(m, a6 + 10u);                     /* 0x0022DA movea.l $a(a6),a0 */
    for (;;) {                                  /* 0x0022DE-0x0022FA emit non-zero chars */
        uint8_t ch = rd8(m, a0++);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        r->a[0] = a0;
        if (ch == 0u) {                         /* 0x0022E0 beq.w $2302 */
            for (;;) {                          /* 0x002302-0x00231C pad rest with 0x20 */
                int32_t ext = (int8_t)0x20;
                r->d[0] = (uint32_t)ext;
                push_long(m, r, r->d[1]);       /* 0x002308 movem.l d1,-(a7) */
                push_word(m, r, 1u);            /* 0x00230C */
                push_long(m, r, (uint32_t)ext); /* 0x002310 */
                push_long(m, r, 0x002316u);     /* 0x002312 bsr.w $242e */
                if (s00242E(m, r) < 0) return -1;
                r->a[7] += 6u;                  /* 0x002316 addq.l #6,a7 */
                r->d[1] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                d1 = (uint16_t)r->d[1];
                d1--;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                if (d1 == 0xFFFFu) break;       /* 0x00231C dbra d1,$2302 */
            }
            break;
        }
        r->d[0] = (uint32_t)(int32_t)(int8_t)ch; /* 0x0022E4 ext.l d0 */
        r->a[7] -= 8u;                          /* 0x0022E6 movem.l d1/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        push_word(m, r, 1u);                    /* 0x0022EA */
        push_long(m, r, r->d[0]);               /* 0x0022EE */
        push_long(m, r, 0x0022F4u);             /* 0x0022F0 bsr.w $242e */
        if (s00242E(m, r) < 0) return -1;
        r->a[7] += 6u;                          /* 0x0022F4 addq.l #6,a7 */
        r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0022F6 movem.l (a7)+,d1/a0 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 = r->a[0];
        d1 = (uint16_t)r->d[1];
        if (d1-- == 0u) {                       /* 0x0022FA dbra d1,$22de (exit without NUL: no capture reaches it yet, not counted) */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    r->a[7] -= 2u;                              /* 0x002320 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x002328u);                 /* 0x002324 bsr.w $2488 */
    if (s002488(m, r) < 0) return -1;
    r->a[7] += 2u;                              /* 0x002328 addq.l #2,a7 */

    r->a[7] = a6;                               /* 0x00232A unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x00232C rts */
    return 0;
}

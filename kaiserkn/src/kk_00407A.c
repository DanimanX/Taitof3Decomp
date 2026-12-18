/* ROM 0x00407A: enqueue tilemap unpack (A0, A1) to A5+0xF86 queue, or unpack immediately at 0x004098 if A5+0x13A8 != 0. */
#include "kk_auto.h"

/* 0x004098 tail target when A5+0x13A8 != 0 (not in kk_auto.h yet). */
static int Kk_004098_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint16_t w;

    /* 0x004098 movem.l d2-d7/a2, -(a7) */
    r->a[7] = sp - 28u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);

    d6 = 0xFFFFFFFCu;                              /* 0x00409C moveq #$fc, d6 */
    d7 = 0xFFFFFF80u;                              /* 0x00409E moveq #$80, d7 */
    d1 = 0u;                                       /* 0x0040A0 moveq #$0, d1 */
    d3 = 0u;                                       /* 0x0040A2 moveq #$0, d3 */
    a0 = r->a[1];                                  /* 0x0040A4 exg.l a0, a1 */
    a1 = r->a[0];
    d0 = a0;                                       /* 0x0040A6 move.l a0, d0 */
    d4 = r->d[4];
    d5 = r->d[5];
    d2 = r->d[2];

    if ((int32_t)d0 >= 0) {                        /* 0x0040A8 bmi.b $40b8 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);      /* 0x0040AA move.b (a0)+, d1 */
        a0 += 1u;
        d3 = (d3 & 0xFFFFFF00u) | rd8(m, a0);      /* 0x0040AC move.b (a0)+, d3 */
        a0 += 1u;
        d4 = (d4 & 0xFFFF0000u) | rd16(m, a0);     /* 0x0040AE move.w (a0)+, d4 */
        a0 += 2u;
        d4 = (d4 << 16) | (d4 >> 16);              /* 0x0040B0 swap d4 */
        d0 = 0x00000010u;                          /* 0x0040B2 moveq #$10, d0 */
    } else {
        d0 = (uint32_t)(-(int32_t)d0);             /* 0x0040B8 neg.l d0 */
        a0 = d0;                                   /* 0x0040BA movea.l d0, a0 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);      /* 0x0040BC move.b (a0)+, d1 */
        a0 += 1u;
        d3 = (d3 & 0xFFFFFF00u) | rd8(m, a0);      /* 0x0040BE move.b (a0)+, d3 */
        a0 += 1u;
        d4 = (d4 & 0xFFFF0000u) | rd16(m, a0);     /* 0x0040C0 move.w (a0)+, d4 */
        a0 += 2u;
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d6); /* 0x0040C2 neg.w d6 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d1); /* 0x0040C4 neg.w d1 */
        a1 = a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4) - 8u; /* 0x0040C6 lea -$8(a1, d1.w*4), a1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d1); /* 0x0040CA neg.w d1 */
        d4 ^= 0x00004000u;                         /* 0x0040CC eori.w #$4000, d4 */
        d4 = (d4 << 16) | (d4 >> 16);              /* 0x0040D0 swap d4 */
        d0 = 0x00000010u;                          /* 0x0040D2 moveq #$10, d0 */
    }

L_3FE0:
    a2 = a1;                                       /* 0x003FE0 movea.l a1, a2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d1;        /* 0x003FE2 move.w d1, d2 */
L_3FE4:
    {
        uint8_t b = rd8(m, a0);                    /* 0x003FE4 move.b (a0), d5 */
        uint16_t s1 = (uint16_t)b + (uint16_t)(uint8_t)d0;
        uint8_t b1 = (uint8_t)s1;
        d5 = (d5 & 0xFFFFFF00u) | b1;              /* 0x003FE6 add.b d0, d5 */
        if (s1 > 0xFFu) {                          /* 0x003FE8 bcs.b $4022 */
            d0 = (d0 & 0xFFFF0000u) | (rd16(m, a0) & 0x0FFFu); /* 0x004022..0x004024 */
            a0 += 2u;
            d4 = (d4 & 0xFFFF0000u) | rd16(m, a0); /* 0x004028 move.w (a0)+, d4 */
            a0 += 2u;
            d5 = 1u;                               /* 0x00402A moveq #$1, d5 */
            goto L_4032;
        }
        {
            uint16_t s2 = (uint16_t)b1 + (uint16_t)(uint8_t)d0;
            d5 = (d5 & 0xFFFFFF00u) | (uint8_t)s2; /* 0x003FEA add.b d0, d5 */
            if (s2 > 0xFFu) {                      /* 0x003FEC bcs.b $4016 */
                d0 = (d0 & 0xFFFF0000u) | (rd16(m, a0) & 0x0FFFu); /* 0x004016..0x004018 */
                a0 += 2u;
                d4 = (d4 & 0xFFFF0000u) | rd16(m, a0); /* 0x00401C move.w (a0)+, d4 */
                a0 += 2u;
                d5 = 0u;                           /* 0x00401E moveq #$0, d5 */
                goto L_4032;
            }
        }
    }
    d4 = (d4 & 0xFFFF0000u) | rd16(m, a0);         /* 0x003FEE move.w (a0)+, d4 */
    a0 += 2u;
    a2 += (uint32_t)(int32_t)(int16_t)d6;          /* 0x003FF0 adda.w d6, a2 */
    wr32(m, a2, d4);                               /* 0x003FF2 move.l d4, (a2) */
    w = (uint16_t)((uint16_t)d2 - 1u);             /* 0x003FF4 dbra d2, $3fe4 */
    d2 = (d2 & 0xFFFF0000u) | w;
    if (w != 0xFFFFu)
        goto L_3FE4;
    a1 += (uint32_t)(int32_t)(int16_t)d7;          /* 0x003FF8 adda.w d7, a1 */
    w = (uint16_t)((uint16_t)d3 - 1u);             /* 0x003FFA dbra d3, $3fe0 */
    d3 = (d3 & 0xFFFF0000u) | w;
    if (w != 0xFFFFu)
        goto L_3FE0;
    goto L_done;

L_402E:
    a2 = a1;                                       /* 0x00402E movea.l a1, a2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d1;        /* 0x004030 move.w d1, d2 */
L_4032:
    a2 += (uint32_t)(int32_t)(int16_t)d6;          /* 0x004032 adda.w d6, a2 */
    wr32(m, a2, d4);                               /* 0x004034 move.l d4, (a2) */
    w = (uint16_t)((uint16_t)d0 - 1u);             /* 0x004036 subq.w #$1, d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    if (w & 0x8000u) {                             /* 0x004038 bmi.b $4004 */
        d0 = 0x00000010u;                          /* 0x004004 moveq #$10, d0 */
        w = (uint16_t)((uint16_t)d2 - 1u);         /* 0x004006 dbra d2, $3fe4 */
        d2 = (d2 & 0xFFFF0000u) | w;
        if (w != 0xFFFFu)
            goto L_3FE4;
        a1 += (uint32_t)(int32_t)(int16_t)d7;      /* 0x00400A adda.w d7, a1 */
        w = (uint16_t)((uint16_t)d3 - 1u);         /* 0x00400C dbra d3, $3fe0 */
        d3 = (d3 & 0xFFFF0000u) | w;
        if (w != 0xFFFFu)
            goto L_3FE0;
        goto L_done;
    }
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + (uint16_t)d5); /* 0x00403A add.w d5, d4 */
    w = (uint16_t)((uint16_t)d2 - 1u);             /* 0x00403C dbra d2, $4032 */
    d2 = (d2 & 0xFFFF0000u) | w;
    if (w != 0xFFFFu)
        goto L_4032;
    a1 += (uint32_t)(int32_t)(int16_t)d7;          /* 0x004040 adda.w d7, a1 */
    w = (uint16_t)((uint16_t)d3 - 1u);             /* 0x004042 dbra d3, $402e */
    d3 = (d3 & 0xFFFF0000u) | w;
    if (w != 0xFFFFu)
        goto L_402E;

L_done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    /* 0x003FFE / 0x004010 / 0x004046 movem.l (a7)+, d2-d7/a2 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                              /* rts */
    return 0;
}

int Kk_00407A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t q;

    if (rd16(m, a5 + 0x13A8u) != 0u)               /* 0x00407A tst.w $13a8(a5) ; 0x00407E bne.b $4098 */
        return Kk_004098_tail(m, r);

    q = rd32(m, a5 + 0x0F86u);
    wr32(m, q, r->a[0]);                           /* 0x004080 move.l a0, ([$f86, a5]) */
    wr32(m, q + 4u, r->a[1]);                      /* 0x004086 move.l a1, ([$f86, a5], $4) */
    wr32(m, a5 + 0x0F86u, q + 8u);                 /* 0x00408E addq.l #$8, $f86(a5) */
    wr16(m, a5 + 0x0F84u, (uint16_t)(rd16(m, a5 + 0x0F84u) + 1u)); /* 0x004092 addq.w #$1, $f84(a5) */
    r->a[7] += 4u;                                 /* 0x004096 rts */
    return 0;
}

/* ROM 0x0AEF0C: refresh the world probe under object A4 (via 0x4466, which
 * fills +0xBE with the found key and +0xC0..+0xC6 with the record's box) and
 * then decide with the object's own X whether that box is still clear:
 *
 *   0AEF0C  jsr $4466.w
 *   0AEF10  d0 = w[+0x46] ; if w[+0xAC] == 0:
 *             d0 -= 0xC ; d1 = w[+0xC4] ; d0 -= w[+0xC0] ; bgt -> "clear"
 *           else:
 *             d0 += 0xC ; d1 = w[+0xC6] ; d0 -= w[+0xC2] ; blt -> "clear"
 *   0AEF38  d0.w = 0xFFFF (blocked) / 0AEF3E d0.w = 0 ("clear"), rts
 */
#include "ea_auto.h"

/* ROM 0x0456E: probe the record box under (w[+0x46], w[+0x4A]-0x28 .. -2) with
 * 0xBDB38 and leave its key in D0.w and its record pointer in A0. */
static int s_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, sp;

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x0456E */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x04572 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0002u); /* 0x04576/0x0457C */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0028u); /* 0x04578 subi.w #$28 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                        /* 0x0457E */
    push_word(m, r, (uint16_t)d1);                        /* 0x04580 */
    push_word(m, r, (uint16_t)d0);                        /* 0x04582 */
    push_long(m, r, 0x0458Au);                            /* 0x04584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);

    /* 0x0458A move.w (a7)+,d0 ; 0x0458C movea.l (a7)+,a0: 0xBDB38 replaced the
     * two pushed words with the key (word) and the record (long). */
    sp = r->a[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, sp);
    r->a[0] = rd32(m, sp + 2u);
    r->a[7] = sp + 6u;
    r->a[7] += 4u;                                        /* 0x0458E rts */
    return 0;
}

/* ROM 0x04590: same as 0x456E with the other probe routine, 0xBDD0E. */
static int s_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, sp;

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x04590 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x04594 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0002u); /* 0x04598/0x0459E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0028u); /* 0x0459A */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                        /* 0x045A0 */
    push_word(m, r, (uint16_t)d1);                        /* 0x045A2 */
    push_word(m, r, (uint16_t)d0);                        /* 0x045A4 */
    push_long(m, r, 0x045ACu);                            /* 0x045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);

    /* 0x045AC move.w (a7)+,d0 ; 0x045AE movea.l (a7)+,a0 */
    sp = r->a[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, sp);
    r->a[0] = rd32(m, sp + 2u);
    r->a[7] = sp + 6u;
    r->a[7] += 4u;                                        /* 0x045B0 rts */
    return 0;
}

/* ROM 0x04466: re-probe the terrain under the object, store the found key at
 * +0xBE and the box at +0xC0..+0xC6, nudge the long Y at +0x4A one step
 * towards that key, then widen the box with the two probes of 0x456E/0x4590
 * and clamp +0xC0 (max) / +0xC2 (min) to what they return. */
static int s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0;
    int16_t c;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x04466 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x0446A */
    /* 0x0446E addi.w #$0,d0 is a no-op ; 0x04472 addi.w #$fff8,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0008u);
    push_long(m, r, 0x0447Cu);                            /* 0x04476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);

    d0 = r->d[0];
    wr16(m, a4 + 0xBEu, (uint16_t)d0);                    /* 0x0447C */
    a0 = r->a[0];
    wr16(m, a4 + 0xC0u, rd16(m, a0));                     /* 0x04480 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 2u));                /* 0x04484 */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 4u));                /* 0x0448A */
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 6u));                /* 0x04490 */

    c = (int16_t)((uint16_t)d0 - rd16(m, a4 + 0x4Au));    /* 0x04496 cmp.w */
    if (c > 0)                                            /* 0x0449C blt */
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x18000u);  /* 0x0449E */
    else if (c < 0)
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x10000u);  /* 0x044A8 */

    push_long(m, r, d0);                                  /* 0x044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x044B8u);                            /* 0x044B4 bsr.w $456e */
    (void)s_456e(m, r);
    if ((int16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))  /* 0x044B8 cmp.w ; 0x044BC ble */
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);           /* 0x044BE */

    push_long(m, r, 0x044C6u);                            /* 0x044C2 bsr.w $4590 */
    (void)s_4590(m, r);
    if ((int16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))  /* 0x044C6 cmp.w ; 0x044CA bge */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);           /* 0x044CC */

    r->d[0] = rd32(m, r->a[7]);                           /* 0x044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 0x044D4 rts */
    return 0;
}

int Ea_0AEF0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x0AEF10u);                           /* 0x0AEF0C jsr $4466.w */
    (void)s_4466(m, r);

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x0AEF10 */
    if (rd16(m, a4 + 0xACu) == 0u) {                      /* 0x0AEF14 tst.w ; 0x0AEF18 bne */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x000Cu); /* 0x0AEF1A */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0xC4u); /* 0x0AEF1E */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0xC0u));
        if ((int16_t)d0 > 0)                              /* 0x0AEF26 bgt */
            goto clear;
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x000Cu); /* 0x0AEF2A */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0xC6u); /* 0x0AEF2E */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0xC2u));
        if ((int16_t)d0 < 0)                              /* 0x0AEF36 blt */
            goto clear;
    }

    r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;               /* 0x0AEF38 move.w #$ffff */
    r->a[7] += 4u;
    return 0;

clear:
    r->d[0] = d0 & 0xFFFF0000u;                           /* 0x0AEF3E clr.w d0 */
    r->a[7] += 4u;
    return 0;
}

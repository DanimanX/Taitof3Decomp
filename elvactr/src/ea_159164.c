/* ROM 0x159164: claim one of the three 0x5B2-byte "special" slots at
 * A5+0x37B4, hook it to A4+0xDE, seed it with the slot initialiser 0x1591B2
 * and arm A4+0x4E = 3. With all three slots taken it falls back to the plain
 * script 0x1590BC (A4+0xDE = 0). */
#include "ea_auto.h"

/* 0x1591B2: clear the 11 0x24-byte sub-records of the claimed slot, probe the
 * floor under (A4+0x46, A4+0x4A) with 0x0BD9F2 and either keep the upper
 * script 0x1594FA or snap A4+0x4A one step down and use 0x159424; then prime
 * the slot's first 0x24-byte record from the chosen script. */
static void s_1591b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    uint32_t d1 = set_word(r->d[1], 0x000Au);
    uint32_t d0, a1, a3;

    a1 = a2 + 0x0002u;                              /* 0x1591B6 lea.l $2(a2),a1 */
    for (;;) {                                      /* 0x1591BA..0x1591D0 */
        wr16(m, a1, 0u);
        wr16(m, a1 + 0x0002u, 0u);
        wr16(m, a1 + 0x0006u, 0u);
        a1 += 0x0024u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    a3 = 0x001594FAu;                               /* 0x1591D4 lea.l $1594fa(pc),a3 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));       /* 0x1591D8 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x1591DC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    push_long(m, r, 0x001591E6u);                   /* 0x1591E0 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 4u)); /* 0x1591E6 */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x004Au)) { /* 0x1591E8 bgt */
        r->d[0] = d0;
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 4u)); /* 0x1591F0 */
        wr16(m, a4 + 0x004Au, (uint16_t)d0);        /* 0x1591F2 move.w d0,$4a(a4) */
        a3 = 0x00159424u;                           /* 0x1591F6 lea.l $159424(pc),a3 */
        r->d[0] = d0;
    }
    r->a[3] = a3;

    a1 = 0x001595E8u;                               /* 0x1591FA lea.l $1595e8(pc),a1 */
    wr16(m, a2 + 0x05B0u, rd16(m, a1));             /* 0x1591FE */
    wr16(m, a2 + 0x05A6u, 0u);                      /* 0x159202 */
    wr16(m, a2 + 0x05A8u, 0u);                      /* 0x159208 */
    wr16(m, a2 + 0x05AEu, 0u);                      /* 0x15920E */

    a1 = a2 + 0x0002u;                              /* 0x159214 lea.l $2(a2),a1 */
    wr32(m, a2 + 0x05AAu, a1);                      /* 0x159218 */
    wr16(m, a1 + 0x0002u, 0u);                      /* 0x15921C */
    wr16(m, a1 + 0x0006u, 0u);                      /* 0x159222 */
    wr16(m, a1, 0xFFFFu);                           /* 0x159228 move.w #$ffff,(a1) */
    wr16(m, a1 + 0x0012u, 0u);                      /* 0x15922C */
    wr16(m, a1 + 0x0016u, rd16(m, a3));             /* 0x159232 move.w (a3),$16(a1) */
    wr32(m, a1 + 0x000Eu, rd32(m, a3 + 0x0002u));   /* 0x159236 move.l $2(a3),$e(a1) */
    wr16(m, a1 + 0x000Au, rd16(m, a3 + 0x0006u));   /* 0x15923C move.w $6(a3),$a(a1) */
    wr16(m, a1 + 0x000Cu, rd16(m, a3 + 0x0008u));   /* 0x159242 move.w $8(a3),$c(a1) */
    a3 += 0x0010u;                                  /* 0x159248 lea.l $10(a3),a3 */
    wr32(m, a2 + 0x05A2u, a3);                      /* 0x15924C */
    wr32(m, a2 + 0x05AAu, rd32(m, a2 + 0x05AAu) + 0x24u); /* 0x159250 */
    wr16(m, a2 + 0x05AEu, (uint16_t)(rd16(m, a2 + 0x05AEu) + 1u)); /* 0x159258 */

    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x15925C rts */
}

int Ea_159164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a2, d1, a0;

    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu)); /* 0x159164 bclr.b #0 */

    a2 = a5 + 0x37B4u;                              /* 0x15916A lea.l $37b4(a5),a2 */
    d1 = set_word(r->d[1], 2u);                     /* 0x15916E move.w #$2,d1 */
    for (;;) {
        if (rd16(m, a2) == 0u) {                    /* 0x159172 tst.w (a2) */
            wr16(m, a2, 0xFFFFu);                   /* 0x159178 move.w #$ffff,(a2) */
            wr32(m, a4 + 0x00DEu, a2);              /* 0x15917C move.l a2,$de(a4) */
            r->a[2] = a2;
            r->d[1] = d1;
            push_long(m, r, 0x00159184u);           /* 0x159180 bsr.w $1591b2 */
            s_1591b2(m, r);
            wr16(m, a4 + 0x004Eu, 3u);              /* 0x159184 move.w #$3,$4e(a4) */
            r->a[7] += 4u;                          /* 0x1591B0 rts */
            return 0;
        }
        a2 += 0x05B2u;                              /* 0x15918C lea.l $5b2(a2),a2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x159190 dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    wr32(m, a4 + 0x00DEu, 0u);                      /* 0x159194 */
    wr32(m, a4 + 0x001Cu, 0x001590BCu);             /* 0x15919C */
    a0 = a4 + 0x0034u;                              /* 0x1591A4 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                      /* 0x1591A8 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x1591AC clr.w $44(a4) */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x1591B0 rts */
    return 0;
}

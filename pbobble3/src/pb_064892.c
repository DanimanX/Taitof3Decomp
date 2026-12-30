/* ROM 0x064892: search table at *(A5-0x762) for entry near (A4+0x46, A4+0x4A) and copy its fields. */
#include "pb_auto.h"

int Pb_064892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w, d4w;
    int found = 0;

    r->a[7] = sp - 12u;                             /* 0x064892 movem.l d2-d4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);

    d0w = rd16(m, a4 + 0x46u);                      /* 0x064896 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x4Au);                      /* 0x06489A move.w $4a(a4), d1 */
    d2w = d1w & 7u;                                 /* 0x06489E..0x0648A0 */
    if (d2w != 0u) {                                /* 0x0648A4 bne.w $6493e */
        goto not_found;
    }

    d1w &= 0xFFF0u;                                 /* 0x0648A8 andi.w #$fff0, d1 */
    d2w = 0u;                                       /* 0x0648AC clr.w d2 */
    a0 = rd32(m, a5 - 0x0762u);                     /* 0x0648AE movea.l -$762(a5), a0 */

    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {             /* 0x0648B2..0x0648B4 tst.w (a0) ; blt.b $648d4 */
            if ((int16_t)d2w > 0) {                 /* 0x0648D4..0x0648D6 tst.w d2 ; bgt.w $6493e */
                goto not_found;
            }
            d2w = 0xFFFFu;                          /* 0x0648DA move.w #$ffff, d2 */
            a0 -= 0x10u;                            /* 0x0648DE lea.l -$10(a0), a0 */
            continue;
        }
        d3w = rd16(m, a0 + 4u) & 0xFFF0u;           /* 0x0648B6..0x0648BA */
        if (d1w == d3w) {                           /* 0x0648BE..0x0648C0 cmp.w d3, d1 ; beq.b $648e4 */
            break;
        }
        if ((int16_t)d1w < (int16_t)d3w) {          /* 0x0648C2 blt.b $648d4 */
            if ((int16_t)d2w > 0) {
                goto not_found;
            }
            d2w = 0xFFFFu;
            a0 -= 0x10u;
            continue;
        }
        if ((int16_t)d2w < 0) {                     /* 0x0648C4..0x0648C6 tst.w d2 ; blt.w $6493e */
            goto not_found;
        }
        d2w = 1u;                                   /* 0x0648CA move.w #$1, d2 */
        a0 += 0x10u;                                /* 0x0648CE lea.l $10(a0), a0 */
    }

    d2w = 1u;                                       /* 0x0648E4 move.w #$1, d2 */
    for (;;) {
        uint16_t lo = rd16(m, 0x00064950u);
        uint16_t hi = rd16(m, 0x00064952u);
        d3w = (uint16_t)(d0w - rd16(m, a0 + 2u));   /* 0x0648E8..0x0648EA */
        if ((uint16_t)(d3w - lo) <= (uint16_t)(hi - lo)) { /* 0x0648EE..0x0648F6 cmp2.w $64950(pc), d3 ; bcc.b $6491c */
            break;
        }
        d3w = 0x0010u;                              /* 0x0648F8 move.w #$10, d3 */
        if ((int16_t)d2w <= 0) {                    /* 0x0648FC..0x064900 tst.w d2 ; bgt.b $64902 ; neg.w d3 */
            d3w = (uint16_t)(-(int16_t)d3w);
        }
        a0 += (uint32_t)(int32_t)(int16_t)d3w;      /* 0x064902 adda.w d3, a0 */
        if ((int16_t)rd16(m, a0) < 0) {             /* 0x064904..0x064906 tst.w (a0) ; blt.b $6491a */
            a0 -= (uint32_t)(int32_t)(int16_t)d3w;  /* 0x06491A suba.w d3, a0 */
            break;
        }
        d4w = d1w & 0xFFF0u;                        /* 0x064908..0x06490A */
        d3w = rd16(m, a0 + 4u) & 0xFFF0u;           /* 0x06490E..0x064912 */
        d4w = (uint16_t)(d4w - d3w);                /* 0x064916 sub.w d3, d4 */
        if (d4w != 0u) {                            /* 0x064918 beq.b $648e8 */
            a0 -= (uint32_t)(int32_t)(int16_t)d3w;  /* 0x06491A suba.w d3, a0 */
            break;
        }
    }

    r->d[0] = (uint32_t)rd16(m, a0 + 0x0Eu);        /* 0x06491C..0x06491E moveq #0, d0 ; move.w $e(a0), d0 */
    {
        uint32_t bit = r->d[0];
        uint8_t byte_val = rd8(m, a5 - 0x074Au + (bit >> 3)); /* 0x064922 bftst -$74a(a5){d0:1} */
        if ((byte_val & (0x80u >> (bit & 7u))) != 0u) { /* 0x064928 beq.b $6493e */
            found = 1;
        }
    }

    if (found) {
        d0w = rd16(m, a0 + 2u);                     /* 0x06492A move.w $2(a0), d0 */
        d1w = rd16(m, a0 + 4u);                     /* 0x06492E move.w $4(a0), d1 */
        wr16(m, a4 + 0x5Cu, rd16(m, a0 + 0x0Au));   /* 0x064932 move.w $a(a0), $5c(a4) */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x064938 movem.l (a7)+, d2-d4 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->d[4] = rd32(m, r->a[7] + 8u);
        r->a[7] = sp + 4u;                          /* 0x06493C rts */
        return 0;
    }

not_found:
    d0w = rd16(m, a4 + 0x46u);                      /* 0x06493E move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x4Au);                      /* 0x064942 move.w $4a(a4), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = 0u;                                   /* 0x064946 movea.w #$0, a0 */
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x06494A movem.l (a7)+, d2-d4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x06494E rts */
    return 0;
}

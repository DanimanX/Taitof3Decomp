/* ROM 0x065910: dead/leftover routine (never called by the game; calls 0x0044B0, 0x005A32, 0x002FF8 and mid-instruction targets 0x004DAE, 0x004B4E, 0x005A46). */
#include "pb_auto.h"

int Pb_065910(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w, d1w, d2w, d3w, v56;
    uint8_t flg;
    int rc;

    /* Dead-code mid-routine resume points (game never reaches 0x065910). */
    switch (r->pc) {
    case 0x000659A4u: goto L_0659A4;
    case 0x000659C4u: goto L_0659C4;
    case 0x000659E2u: goto L_0659E2;
    case 0x00065A00u: goto L_065A00;
    default: break;
    }

    a0 = rd32(m, a4 + 4u);                          /* 0x065910 movea.l $4(a4), a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x10u) == 0u) {                /* 0x065914..0x065918 tst.w $10(a0) ; beq.w $65a10 */
        goto L_065A10;
    }

    flg = rd8(m, a0 + 0x10u);                       /* 0x06591C..0x065922 btst.b #$6, $10(a0) ; bne.b $65940 */
    if ((flg & 0x40u) == 0u) {
        if ((flg & 0x10u) == 0u) {                  /* 0x065924..0x06592A btst.b #$4, $10(a0) ; bne.b $65940 */
            d0w = rd16(m, a0 + 0x14u);              /* 0x06592C move.w $14(a0), d0 */
            d1w = rd16(m, a0 + 0x16u);              /* 0x065930 move.w $16(a0), d1 */
            d1w = (uint16_t)(d1w - 6u);             /* 0x065934 subq.w #$6, d1 */
            d2w = rd16(m, a0 + 0x10u);              /* 0x065936 move.w $10(a0), d2 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            push_long(m, r, 0x00065940u);           /* 0x06593A jsr $44b0.l */
            if ((rc = Pb_0044B0(m, r)) < 0) {
                return rc;
            }
            a0 = r->a[0];
            a4 = r->a[4];
            a5 = r->a[5];
        }
    }

    if ((rd8(m, a0 + 0x10u) & 0x01u) == 0u) {       /* 0x065940..0x065946 btst.b #$0, $10(a0) ; bne.b $6594c */
        r->d[3] = 0u;                               /* 0x065948..0x06594A moveq #$0, d3 ; bra.b $6594e */
    } else {
        r->d[3] = 8u;                               /* 0x06594C moveq #$8, d3 */
    }

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + 0x10u); /* 0x06594E move.b $10(a0), d1 */
    d1w = (uint16_t)(((uint16_t)r->d[1] >> 1) & 1u); /* 0x065952..0x065954 lsr.w #$1, d1 ; andi.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = rd16(m, a4 + 0xACu);                      /* 0x065958 move.w $ac(a4), d2 */
    d2w = (uint16_t)(d2w ^ d1w);                    /* 0x06595C eor.w d1, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if (d2w != 0u) {                                /* 0x06595E beq.b $65972 */
        a1 = rd32(m, a5 + 0x4F3Cu);                 /* 0x065960 movea.l $4f3c(a5), a1 */
        r->a[1] = a1;
        r->d[0] = rd32(m, a1);                      /* 0x065964 move.l (a1), d0 */
        if (r->d[0] == rd32(m, a1 + 4u)) {          /* 0x065966..0x06596A cmp.l $4(a1), d0 ; bne.b $65970 */
            push_long(m, r, 0x00065970u);           /* 0x06596C jsr $5a32.w */
            if ((rc = Pb_005A32(m, r)) < 0) {
                return rc;
            }
            a0 = r->a[0];
        }
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] + 4u); /* 0x065970 addq.w #$4, d3 */
    }

    if ((rd8(m, a0 + 0x10u) & 0x40u) != 0u) {       /* 0x065972..0x065978 btst.b #$6, $10(a0) ; bne.b $659a6 */
        if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u) {   /* 0x0659A6..0x0659AC bftst $5e(a4){14:1} ; bne.b $659ce */
            goto L_0659CE;
        }
        if ((rd8(m, a4 + 0x5Fu) & 0x20u) != 0u) {   /* 0x0659AE..0x0659B4 bftst $5e(a4){10:1} ; bne.b $659ce */
            goto L_0659CE;
        }
        wr32(m, a4 + 0x1Cu, 0x000ABC16u);           /* 0x0659B6 move.l #$abc16, $1c(a4) */
        push_long(m, r, 0x000659C4u);               /* 0x0659BE jsr $4b4e.l (mid-insn at $4b4e) */
        r->pc = 0x00004B4Eu;
        return 0;

    L_0659C4:
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0659C4 moveq #$ff, d0 */
        wr16(m, a4 + 0x56u, 0xFFFFu);               /* 0x0659C6 move.w #$ffff, $56(a4) */
        goto L_0659F4;                              /* 0x0659CC bra.b $659f4 */
    }

    if ((rd8(m, a4 + 0x5Fu) & 0x02u) == 0u) {       /* 0x06597A..0x065980 bftst $5e(a4){14:1} ; bne.b $6598a */
        if ((rd8(m, a0 + 0x10u) & 0x10u) != 0u) {   /* 0x065982..0x065988 btst.b #$4, $10(a0) ; bne.b $659dc */
            goto L_0659DC;
        }
    }

    if ((rd8(m, a0 + 0x11u) & 0x01u) == 0u) {       /* 0x06598A..0x065990 btst.b #$0, $11(a0) ; bne.b $659a0 */
        push_word(m, r, 0x0056u);                   /* 0x065992 move.w #$56, -(a7) */
        push_long(m, r, 0x0006599Cu);               /* 0x065996 jsr $2ff8.l */
        if ((rc = Pb_002FF8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 2u;                              /* 0x06599C..0x06599E addq.l #$2, a7 ; bra.b $659ce */
        goto L_0659CE;
    }

    push_long(m, r, 0x000659A4u);                   /* 0x0659A0 jsr $4dae.w (mid-insn at $4dae) */
    r->pc = 0x00004DAEu;
    return 0;

L_0659A4:
    goto L_0659CE;                                  /* 0x0659A4 bra.b $659ce */

L_0659CE:
    v56 = rd16(m, a4 + 0x56u);                      /* 0x0659CE subq.w #$1, $56(a4) */
    wr16(m, a4 + 0x56u, (uint16_t)(v56 - 1u));
    if ((int16_t)v56 <= 1) {                        /* 0x0659D2 ble.b $659dc */
    L_0659DC:
        push_long(m, r, 0x000659E2u);               /* 0x0659DC jsr $4b4e.l (mid-insn at $4b4e) */
        r->pc = 0x00004B4Eu;
        return 0;

    L_0659E2:
        wr16(m, a4 + 0x56u, 0xFFFFu);               /* 0x0659E2 move.w #$ffff, $56(a4) */
        a1 = rd32(m, a5 + 0x4F40u);                 /* 0x0659E8 movea.l $4f40(a5), a1 */
        r->a[1] = a1;
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0659EC moveq #$ff, d0 */
    } else {
        a1 = rd32(m, a5 + 0x4F3Cu);                 /* 0x0659D4 movea.l $4f3c(a5), a1 */
        r->a[1] = a1;
        r->d[0] = 1u;                               /* 0x0659D8..0x0659DA moveq #$1, d0 ; bra.b $659ee */
    }

    d3w = (uint16_t)r->d[3];                        /* 0x0659EE move.l (a1, d3.w), $1c(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d3w));

L_0659F4:
    r->a[0] = a4 + 0x34u;                           /* 0x0659F4 lea.l $34(a4), a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x0659F8 move.l a0, $20(a4) */
    push_long(m, r, 0x00065A00u);                   /* 0x0659FC jsr $5a46.w (mid-insn at $5a46) */
    r->pc = 0x00005A46u;
    return 0;

L_065A00:
    wr16(m, a4 + 0x44u, 0u);                        /* 0x065A00 clr.w $44(a4) */
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x065A04..0x065A06 tst.w d0 ; beq.b $65a12 */
        wr8(m, a4 + 0x5Fu, rd8(m, a4 + 0x5Fu) | 0x80u); /* 0x065A08..0x065A0E bfset $5e(a4){8:1} ; bra.b $65a12 */
    }
    goto L_065A12;

L_065A10:
    r->d[0] = 0u;                                   /* 0x065A10 moveq #$0, d0 */

L_065A12:
    r->pc = rd32(m, r->a[7]);                       /* 0x065A12 rts */
    r->a[7] += 4u;
    return 0;
}

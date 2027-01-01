/* ROM 0x0662B8: copy 5 12-byte structs from 0x400270..0x4002AB to 0x400210..0x40024B and call 0x0064A4 (which yields via 0x0063EE trap #5 when bit 4 of A5-0x6AB is clear). */
#include "pb_auto.h"

/* partial 0x0064A4: entry mid-way into Pb_0063EE; yields at 0x0063EE trap #$5 when bit 4 of A5-0x6AB is clear. */
static int sub_0064A4(const f3mem_t *m, f3regs_t *r, uint8_t z_in)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint16_t d1w;
    int rc;

    if (!z_in) {                                    /* 0x0064A4 bne.w $64be (no capture reaches it yet, not counted) */
        goto L_0064BE;
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x0064A8..0x0064AE btst.b #$4, -$6ab(a5) ; bne.w $64b6 */
        /* 0x0064B6..0x0064BC (no capture reaches it yet, not counted) */
        d1w = (uint16_t)r->d[1];                    /* 0x0064B6 add.w d1, d1 */
        d1w = (uint16_t)(0u - (uint16_t)(d1w + d1w)); /* 0x0064B8 neg.w d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a5 - 0x058Eu, d1w);                 /* 0x0064BA move.w d1, -$58e(a5) */
        goto L_0064BE;
    }

    /* 0x0064B2 bra.w $63ee -> 0x0063EE trap #$5 (Z=1 from btst, X=N=V=C=0 from prior subq.l #5,d0) */
    sp = r->a[7];
    r->sr = (r->sr & ~0x001Fu) | 0x0004u;
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x000063F0u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;

L_0064BE:
    /* 0x0064BE..0x0064D6 (no capture reaches it yet, not counted) */
    push_long(m, r, r->a[0]);                       /* 0x0064BE move.l a0, -(a7) */
    push_word(m, r, 0x0004u);                       /* 0x0064C0 move.w #$4, -(a7) */
    push_word(m, r, 0x000Cu);                       /* 0x0064C4 move.w #$c, -(a7) */
    push_long(m, r, 0x000064CEu);                   /* 0x0064C8 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x0064CE lea.l $8(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0064D2 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0064D6 rts */
    return 0;
}

int Pb_0662B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = 0u;
    uint32_t d1, d0, a0, a1;
    int rc;

    switch (r->pc) {
    case 0x000662B8u: goto L_0662B8;
    default: return -1;
    }

L_0662B8:
    push_long(m, r, r->d[2]);                       /* 0x0662B8 move.l d2, -(a7) */
    d2 = 0u;                                        /* 0x0662BA moveq #$0, d2 */

    do {
        d1 = d2;                                    /* 0x0662BC move.l d2, d1 */
        d1 += d1;                                   /* 0x0662BE add.l d1, d1 */
        d1 += d2;                                   /* 0x0662C0 add.l d2, d1 */
        d1 <<= 2;                                   /* 0x0662C2 lsl.l #$2, d1 */
        a0 = d1 + 0x00400210u;                      /* 0x0662C4..0x0662C6 movea.l d1, a0 ; adda.l #$400210, a0 */
        d0 = d1 + 0x00400270u;                      /* 0x0662CC..0x0662CE move.l d1, d0 ; addi.l #$400270, d0 */
        a1 = d0;                                    /* 0x0662D4 movea.l d0, a1 */

        wr32(m, a0, rd32(m, a1));                   /* 0x0662D6 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));         /* 0x0662D8 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));         /* 0x0662DA move.l (a1)+, (a0)+ */
        a0 += 12u;
        a1 += 12u;

        d2 += 1u;                                   /* 0x0662DC addq.l #$1, d2 */
        d0 = d2 - 5u;                               /* 0x0662DE..0x0662E0 move.l d2, d0 ; subq.l #$5, d0 */
    } while ((int32_t)d0 < 0);                      /* 0x0662E2 blt.b $662bc */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000662EAu);                   /* 0x0662E4 jsr $64a4.l */
    if ((rc = sub_0064A4(m, r, d0 == 0u)) < 0) {
        return rc;
    }
    if (r->pc == 0x00001108u) {
        return 0;
    }

    /* 0x0662EA..0x0662EC (no capture reaches it yet, not counted) */
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0662EA move.l (a7)+, d2 */
    r->a[7] += 4u;
    r->pc = 0x000662ECu;                            /* 0x0662EC rts */
    return 0;
}

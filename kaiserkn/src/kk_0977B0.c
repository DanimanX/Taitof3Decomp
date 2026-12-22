/* ROM 0x0977B0: (value.l, dest.l, pad.w, width.w) on the stack: write value in decimal, padded on the left, and a zero byte. */
#include "kk_auto.h"

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* divu.w: 32/16 -> remainder.16 : quotient.16; unchanged on overflow */
static uint32_t divu_w(uint32_t num, uint16_t den)
{
    const uint32_t q = num / den;
    return (q > 0xFFFFu) ? num : ((num % den) << 16) | q;
}

int Kk_0977B0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]); r->a[6] = r->a[7];                    /* 0x0977B0 link.w a6, #$0 */
    push_long(m, r, r->a[0]);                                       /* 0x0977B4 movem.l d1-d5/d7/a0, -(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    r->d[7] = rd32(m, r->a[6] + 0x0008u);                           /* 0x0977B8 move.l $8(a6), d7 */
    r->a[0] = rd32(m, r->a[6] + 0x000Cu);                           /* 0x0977BC movea.l $c(a6), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x0010u));        /* 0x0977C0 move.w $10(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x0012u));        /* 0x0977C4 move.w $12(a6), d2 */
    r->d[7] = divu_w(r->d[7], 0x2710u);                             /* 0x0977C8 divu.w #$2710, d7 */
    r->d[5] = 0u;                                                   /* 0x0977CC clr.l d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);                 /* 0x0977CE move.w d7, d5 */
    r->d[7] = set_word(r->d[7], 0u);                                /* 0x0977D0 clr.w d7 */
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                    /* 0x0977D2 swap d7 */
    r->d[3] = 0x00000008u;                                          /* 0x0977D4 moveq #$8, d3 */
    r->d[4] = 0x000003E8u;                                          /* 0x0977D6 move.l #$3e8, d4 */
L_0977DC:
    r->d[5] = divu_w(r->d[5], (uint16_t)r->d[4]);                   /* 0x0977DC divu.w d4, d5 */
    if ((uint16_t)r->d[5] > 0x0000u) goto L_09780C;                 /* 0x0977DE..0x0977E2 cmpi.w #$0, d5 ; bhi.b $9780c */
    if ((int16_t)(uint16_t)r->d[3] <= (int16_t)0x0001u) goto L_09780C; /* 0x0977E4..0x0977E8 cmpi.w #$1, d3 ; ble.b $9780c */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x0977EA subq.w #$1, d3 */
    if ((uint16_t)r->d[3] != 0x0004u) goto L_0977FC;                /* 0x0977EC..0x0977F0 cmpi.w #$4, d3 ; bne.b $977fc */
    r->d[4] = 0x000003E8u;                                          /* 0x0977F2 move.l #$3e8, d4 */
    r->d[5] = r->d[7]; goto L_0977DC;                               /* 0x0977F8 move.l d7, d5 ; 0x0977FA bra.b $977dc */
L_0977FC:
    r->d[4] = divu_w(r->d[4], 0x000Au);                             /* 0x0977FC divu.w #$a, d4 */
    r->d[4] = r->d[4] & 0x0000FFFFu;                                /* 0x097800 andi.l #$ffff, d4 */
    r->d[5] = set_word(r->d[5], 0u);                                /* 0x097806 clr.w d5 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16); goto L_0977DC;     /* 0x097808 swap d5 ; 0x09780A bra.b $977dc */
L_09780C:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[3])); /* 0x09780C sub.w d3, d2 */
L_09780E:
    if ((int16_t)(uint16_t)r->d[2] <= (int16_t)0x0000u) goto L_09781A; /* 0x09780E..0x097812 cmpi.w #$0, d2 ; ble.b $9781a */
    wr8(m, r->a[0], (uint8_t)r->d[1]);                              /* 0x097814 move.b d1, (a0)+ */
    r->a[0] += 1u;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); goto L_09780E; /* 0x097816 subq.w #$1, d2 ; 0x097818 bra.b $9780e */
L_09781A:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | 0x0030u)); /* 0x09781A ori.w #$30, d5 */
    wr8(m, r->a[0], (uint8_t)r->d[5]);                              /* 0x09781E move.b d5, (a0)+ */
    r->a[0] += 1u;
    if ((int16_t)(uint16_t)r->d[3] <= (int16_t)0x0001u) goto L_09784A; /* 0x097820..0x097824 cmpi.w #$1, d3 ; ble.b $9784a */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x097826 subq.w #$1, d3 */
    if ((uint16_t)r->d[3] != 0x0004u) goto L_097838;                /* 0x097828..0x09782C cmpi.w #$4, d3 ; bne.b $97838 */
    r->d[4] = 0x000003E8u;                                          /* 0x09782E move.l #$3e8, d4 */
    r->d[5] = r->d[7]; goto L_097846;                               /* 0x097834 move.l d7, d5 ; 0x097836 bra.b $97846 */
L_097838:
    r->d[4] = divu_w(r->d[4], 0x000Au);                             /* 0x097838 divu.w #$a, d4 */
    r->d[4] = r->d[4] & 0x0000FFFFu;                                /* 0x09783C andi.l #$ffff, d4 */
    r->d[5] = set_word(r->d[5], 0u);                                /* 0x097842 clr.w d5 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);                    /* 0x097844 swap d5 */
L_097846:
    r->d[5] = divu_w(r->d[5], (uint16_t)r->d[4]); goto L_09781A;    /* 0x097846 divu.w d4, d5 ; 0x097848 bra.b $9781a */
L_09784A:
    wr8(m, r->a[0], 0x00u);                                         /* 0x09784A move.b #$0, (a0)+ */
    r->a[0] += 1u;
    pop_long(m, r, &r->d[1]);                                       /* 0x09784E movem.l (a7)+, d1-d5/d7/a0 */
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    pop_long(m, r, &r->d[5]);
    pop_long(m, r, &r->d[7]);
    pop_long(m, r, &r->a[0]);
    r->a[7] = r->a[6]; pop_long(m, r, &r->a[6]);                    /* 0x097852 unlk a6 */
    r->a[7] += 4u; return 0;                                        /* 0x097854 rts */
}

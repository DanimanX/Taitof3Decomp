/* ROM 0x02BDEC: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02BDEC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002BE52u: goto L_02BE52;   /* other entry of this span */
    case 0x0002BE8Au: goto L_02BE8A;   /* other entry of this span */
    case 0x0002BE1Au: goto L_02BE1A;
    case 0x0002BE26u: goto L_02BE26;
    case 0x0002BE4Eu: goto L_02BE4E;
    case 0x0002BE62u: goto L_02BE62;
    case 0x0002BE86u: goto L_02BE86;
    case 0x0002BE9Au: goto L_02BE9A;
    case 0x0002BEBEu: goto L_02BEBE;
    default: goto L_02BDEC;
    }

L_02BDEC:
    push_long(m, r, 0x0002BDF2u);                                        /* 0x02BDEC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BDF2 beq.w $2c01a */
L_02BDF6:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) goto L_02BE2A;                 /* 0x02BDF6 tst.w $5c(a3); 0x02BDFA beq.w $2be2a */
    if ((uint16_t)r->d[2] <= 0x5Eu) {                                  /* 0x02BDFE cmpi.w #$5e, d2; 0x02BE02 bhi.b $2be0a */
        if ((int16_t)r->d[3] <= 0x54) goto L_02BE1C;                   /* 0x02BE04 cmpi.w #$54, d3; 0x02BE08 ble.b $2be1c */
    }
    push_long(m, r, 0x0002BE10u);                                        /* 0x02BE0A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BE10 clr.w $58(a2) */
    push_long(m, r, 0x0002BE1Au);                                        /* 0x02BE14 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BE1A:
    goto L_02BDF6;                                                     /* 0x02BE1A bra.b $2bdf6 */
L_02BE1C:
    r->d[0] = set_word(r->d[0], 0x40u);                                /* 0x02BE1C move.w #$40, d0 */
    push_long(m, r, 0x0002BE26u);                                        /* 0x02BE20 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BE26:
    return leave(r, 0x0002AE64u);                                        /* 0x02BE26 bra.w $2ae64 */
L_02BE2A:
    if ((int16_t)r->d[4] > 0x44) return leave(r, 0x0002AE64u);           /* 0x02BE2A cmpi.w #$44, d4; 0x02BE2E bgt.w $2ae64 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02BE32 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02BE36 btst.b #$0, $c(a2); 0x02BE3C beq.b $2be42 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02BE3E move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02BE42 swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x02BE44 move.w #$8, d0 */
    push_long(m, r, 0x0002BE4Eu);                                        /* 0x02BE48 jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02BE4E:
    return leave(r, 0x0002AE64u);                                        /* 0x02BE4E bra.w $2ae64 */
L_02BE52:
    push_long(m, r, 0x0002BE58u);                                        /* 0x02BE52 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BE58 beq.w $2c01a */
L_02BE5C:
    push_long(m, r, 0x0002BE62u);                                        /* 0x02BE5C jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BE62:
    push_long(m, r, 0x0002BE66u);                                        /* 0x02BE62 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002C01Au);              /* 0x02BE66 bmi.w $2c01a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_02BE5C;       /* 0x02BE6A cmpi.w #$a, $62(a3); 0x02BE70 ble.b $2be5c */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x0002AE64u); /* 0x02BE72 cmpi.w #$18, $62(a3); 0x02BE78 bgt.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x02BE7C move.w #$3d, d0 */
    push_long(m, r, 0x0002BE86u);                                        /* 0x02BE80 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BE86:
    return leave(r, 0x0002AE64u);                                        /* 0x02BE86 bra.w $2ae64 */
L_02BE8A:
    push_long(m, r, 0x0002BE90u);                                        /* 0x02BE8A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BE90 beq.w $2c01a */
L_02BE94:
    push_long(m, r, 0x0002BE9Au);                                        /* 0x02BE94 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BE9A:
    push_long(m, r, 0x0002BE9Eu);                                        /* 0x02BE9A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002C01Au);              /* 0x02BE9E bmi.w $2c01a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_02BE94;         /* 0x02BEA2 cmpi.w #$5, $62(a3); 0x02BEA8 ble.b $2be94 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x0002AE64u); /* 0x02BEAA cmpi.w #$f, $62(a3); 0x02BEB0 bgt.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x02BEB4 move.w #$3d, d0 */
    push_long(m, r, 0x0002BEBEu);                                        /* 0x02BEB8 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BEBE:
    return leave(r, 0x0002AE64u);                                        /* 0x02BEBE bra.w $2ae64 */
}

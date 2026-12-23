/* ROM 0x0220B6: animate and move projectile task, yielding each frame via 0x000A86 */
#include "kk_auto.h"

int Kk_0220B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t w0, w1;
    uint32_t v;

    switch (r->pc) {
    case 0x022142u:
        goto L_022142;
    case 0x02214Cu:
        goto L_02214C;
    case 0x0220B6u:
    default:
        goto L_0220B6;
    }

L_0220B6:
    w0 = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);          /* 0x0220B6 addq.w #1,$62(a2) */
    wr16(m, a2 + 0x62u, w0);
    w0 = rd16(m, a2 + 0x62u);                           /* 0x0220BA move.w $62(a2),d0 */
    d0 = (d0 & 0xFFFF0000u) | w0;

L_0220BE:
    w1 = rd16(m, a4);                                   /* 0x0220BE move.w (a4),d1 */
    d1 = (d1 & 0xFFFF0000u) | w1;
    if ((int16_t)w1 < 0) {                              /* 0x0220C0 bpl.b 0x220d8 */
        a4 = rd32(m, a4 + 2u);                          /* 0x0220C2 movea.l 2(a4),a4 */
        wr16(m, a2 + 0x62u, 0u);                        /* 0x0220C6 clr.w $62(a2) */
        if ((rd8(m, a4 + 0x10u) & 0x04u) != 0u) {       /* 0x0220CA..0x0220D0 btst #2,$10(a4); beq.b 0x220b6 */
            wr16(m, a2 + 0x54u, 0u);                    /* 0x0220D2 clr.w $54(a2) */
        }
        goto L_0220B6;                                  /* 0x0220D6 bra.b 0x220b6 */
    }
    if ((int16_t)w0 > (int16_t)w1) {                    /* 0x0220D8..0x0220DA cmp.w d1,d0; ble.b 0x220f2 */
        a4 += 0x1Au;                                    /* 0x0220DC lea $1a(a4),a4 */
        if ((int16_t)rd16(m, a4) >= 0) {                /* 0x0220E0 tst.w (a4); bmi.b 0x220be */
            if ((rd8(m, a4 + 0x10u) & 0x04u) != 0u) {   /* 0x0220E4 btst #2,$10(a4); beq */
                wr16(m, a2 + 0x54u, 0u);                /* 0x0220EC clr.w $54(a2) */
            }
        }
        goto L_0220BE;                                  /* 0x0220E2/0x0220EA/0x0220F0 bra.b 0x220be */
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, a2 + 0x34u);                      /* 0x0220F2 move.l $34(a2),d1 */
    r->a[4] = a4;
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);       /* 0x0220F6 add.l d1,4(a2) */
    r->d[1] = 0xFFA00000u;                              /* 0x0220FA move.l #$ffa00000,d1 */
    push_long(m, r, 0x022104u);                         /* 0x022100 jsr $7a12.w */
    if (Kk_007A12(m, r) != 0) return -1;
    if ((r->sr & 0x04u) == 0u) {                        /* 0x022104 bne.w 0x2214e (no capture reaches it yet) */
        push_long(m, r, 0x022152u);                     /* 0x02214E jsr $2218a(pc) */
        if (Kk_02218A(m, r) != 0) return -1;
        push_long(m, r, 0x022156u);                     /* 0x022152 jsr $cfe.w */
        r->pc = 0x000CFEu;
        return 0;
    }

    r->d[1] = rd32(m, a2 + 0x38u);                      /* 0x022108 move.l $38(a2),d1 */
    r->d[1] = rd32(m, a2 + 0x3Cu);                      /* 0x02210C move.l $3c(a2),d1 */
    v = rd32(m, a2 + 8u) + r->d[1];                     /* 0x022110 add.l d1,8(a2) */
    wr32(m, a2 + 8u, v);
    if ((int32_t)v < 0) {                               /* 0x022114 bpl.b 0x2211a */
        wr32(m, a2 + 8u, 0u);                           /* 0x022116 clr.l 8(a2) */
    }
    r->d[1] = rd32(m, a2 + 0x40u);                      /* 0x02211A move.l $40(a2),d1 */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + r->d[1]); /* 0x02211E add.l d1,$3c(a2) */

L_022122:
    r->d[2] = 0u;                                       /* 0x022122 moveq #0,d2 */
    r->d[3] = 0u;                                       /* 0x022124 moveq #0,d3 */
    push_long(m, r, 0x02212Au);                         /* 0x022126 jsr $22156(pc) */
    if (Kk_022156(m, r) != 0) return -1;
    r->a[0] = r->a[4];                                  /* 0x02212A movea.l a4,a0 */
    push_long(m, r, 0x022132u);                         /* 0x02212C jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) != 0) return -1;
    r->a[0] = r->a[4];                                  /* 0x022132 movea.l a4,a0 */
    push_long(m, r, 0x02213Au);                         /* 0x022134 jsr $3c546.l */
    if (Kk_03C546(m, r) != 0) return -1;
    push_word(m, r, 1u);                                /* 0x02213A move.w #1,-(a7) */
    push_long(m, r, 0x022142u);                         /* 0x02213E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_022142:
    r->a[7] += 2u;                                      /* 0x022142 addq.l #2,a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) {    /* 0x022144 btst #0,$13a9(a5); bne */
        goto L_022122;                                  /* 0x02214A */
    }
    r->pc = 0x02214Cu;                                  /* the segment stops here; its rts is the next entry */
    return 0;

L_02214C:
    r->pc = rd32(m, r->a[7]);                           /* 0x02214C rts */
    r->a[7] += 4u;
    return 0;
}

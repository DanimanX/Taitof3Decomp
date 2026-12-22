/* ROM 0x03C5CC: enqueue an object A2/A0 entry (type 10 or 5) into the frame buffer at A5+0x42FC, priority-inserting from A5+0x42F4+0xC when bit 6 of A0+0x12 is set. */
#include "kk_auto.h"

int Kk_03C5CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = 10u;                                            /* 0x03C5CC move.w #$a,d0 */
    uint32_t d1;
    uint16_t d1w;
    uint32_t a1;

    if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {                         /* 0x03C5D0..0x03C5D6 btst.b #$6,$1(a2) ; beq.b $3c5ee */
        d0w = 5u;                                                  /* 0x03C5D8 move.w #$5,d0 ; 0x03C5DC bra.b $3c5ee */
    }
    d1w = rd16(m, a2 + 0x54u);                                     /* 0x03C5EE move.w $54(a2),d1 */
    d0w ^= d1w;                                                    /* 0x03C5F2 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == 0u) {                                               /* 0x03C5F4 beq.b $3c652 */
        r->a[7] += 4u;                                             /* 0x03C652 rts */
        return 0;
    }

    d1 = rd32(m, a0 + 0x0Cu);                                      /* 0x03C5F6 move.l $c(a0),d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C5FA beq.b $3c652 */
        r->a[7] += 4u;                                             /* 0x03C652 rts */
        return 0;
    }

    d1 = 0u;                                                       /* 0x03C5FC moveq #$0,d1 */
    a1 = rd32(m, a5 + 0x42FCu);                                    /* 0x03C5FE movea.l $42fc(a5),a1 */
    push_long(m, r, a1);                                           /* 0x03C602 move.l a1,-(a7) */

    if ((rd8(m, a0 + 0x12u) & 0x40u) != 0u) {                      /* 0x03C604..0x03C60A btst.b #$e,$12(a0) ; beq.b $3c638 */
        uint32_t a3;
        push_long(m, r, r->a[3]);                                  /* 0x03C60C move.l a3,-(a7) */
        a3 = a5 + 0x42F4u;                                         /* 0x03C60E lea.l $42f4(a5),a3 */
        d1 = 0xFFFFFFFFu;                                          /* 0x03C612 moveq #-1,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFFFu - rd16(m, a2 + 0x62u)); /* 0x03C614 sub.w $62(a2),d1 */
        for (;;) {
            a3 += 0x0Cu;                                           /* 0x03C618 lea.l $c(a3),a3 */
            if (a1 == a3) {                                        /* 0x03C61C..0x03C61E cmpa.l a3,a1 ; beq.b $3c636 */
                break;
            }
            if ((uint16_t)d1 > rd16(m, a3 + 2u)) {                 /* 0x03C620..0x03C624 cmp.w $2(a3),d1 ; bls.b $3c618 */
                do {
                    a1 -= 4u;                                      /* 0x03C626 move.l -(a1),$c(a1) */
                    wr32(m, a1 + 0x0Cu, rd32(m, a1));
                    a1 -= 4u;                                      /* 0x03C62A move.l -(a1),$c(a1) */
                    wr32(m, a1 + 0x0Cu, rd32(m, a1));
                    a1 -= 4u;                                      /* 0x03C62E move.l -(a1),$c(a1) */
                    wr32(m, a1 + 0x0Cu, rd32(m, a1));
                } while (a1 != a3);                                /* 0x03C632..0x03C634 cmpa.l a3,a1 ; bne.b $3c626 */
                break;
            }
        }
        r->a[3] = rd32(m, r->a[7]);                                /* 0x03C636 movea.l (a7)+,a3 */
        r->a[7] += 4u;
    }

    wr16(m, a1, d0w);                                              /* 0x03C638 move.w d0,(a1) */
    wr16(m, a1 + 2u, (uint16_t)d1);                                /* 0x03C63A move.w d1,$2(a1) */
    wr32(m, a1 + 4u, a2);                                          /* 0x03C63E move.l a2,$4(a1) */
    wr32(m, a1 + 8u, a0);                                          /* 0x03C642 move.l a0,$8(a1) */
    a1 = rd32(m, r->a[7]);                                         /* 0x03C646 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    a1 += 0x0Cu;                                                   /* 0x03C648 lea.l $c(a1),a1 */
    wr32(m, a5 + 0x42FCu, a1);                                     /* 0x03C64C move.l a1,$42fc(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C650 st.b (a1) */

    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03C652 rts */
    return 0;
}

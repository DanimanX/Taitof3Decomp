/* ROM 0x002F8E: queue the two sound-DPRAM records that select the voice for
 * the object byte at (A0): a 0x381 record built from (A0) and the pitch word,
 * then a 0x486 record re-sent with the same byte. A byte with bit 7 set is
 * handled like one with bit 7 cleared (index = byte & 0x7F) but is emitted a
 * third time from the saved copy in D2. */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. The ROM saves D0 (movem.l d0,-(a7)); the word at A5-0x7E1C
 * selects the sign of the correction. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);
    int16_t m16 = (int16_t)rd16(m, a5 - 0x7E1Au);
    uint16_t sub = (uint16_t)(d0 - 0x20u);             /* 0x003716/0x003728 subi.w #$20 */
    int32_t s = (int32_t)(int16_t)d0 - 0x20;
    int n = (int)(sub >> 15) & 1;                      /* N of the subi.w result */
    int v = (s < -32768 || s > 32767);                 /* V of the subi.w result */
    int16_t res;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                 /* 0x003710 tst.w ; bne */
        if (n == v) {                                  /* 0x00371A bge -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00371C muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003720 asr.w #8 */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003722 */
        }
    } else {
        if (sub == 0u || n != v) {                     /* 0x00372C ble -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00372E muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003732 asr.w #8 */
            lo = (int16_t)(uint16_t)(0u - (uint16_t)lo); /* 0x003734 neg.w */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003736 */
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)res & 0x7Fu));
    r->a[7] += 4u;                                     /* 0x00374C rts */
}

int Ea_002F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t b, idx;

    r->d[0] = 0u;                                      /* 0x002F8E moveq #$0,d0 */
    b = rd8(m, a0);                                    /* 0x002F90 move.b (a0),d0 */
    r->d[0] = b;
    idx = (uint8_t)(b & 0x7Fu);

    /* 0x002F92 bmi.b $2fd0 */
    if ((b & 0x80u) != 0u) {
        /* ---- path 0x002FD0 ---- */
        r->d[0] = idx;                                 /* 0x002FD0 andi.b #$7f,d0 */
        wr8(m, a5 - 0x7EACu + idx, b);                 /* 0x002FD8 move.b (a0),(a2,d0.w) */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | idx;       /* 0x002FDC move.b d0,d2 */

        wr16(m, a5 - 0x7E2Cu, 0x0381u);                /* 0x002FE2 move.w #$381,(a2)+ */
        wr8(m, a5 - 0x7E2Au, b);                       /* 0x002FE6 move.b (a0),(a2)+ */
        push_long(m, r, 0x002FECu);                    /* 0x002FE8 bsr.w $2e8c */
        Ea_002E8C(m, r);

        wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x002FEC clr.w */
        wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x002FF0 clr.w */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x002FF4 move.b $1(a0),-$7e19(a5) */

        push_long(m, r, 0x002FFEu);                    /* 0x002FFA bsr.w $3706 */
        s_3706(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);                /* 0x003002 move.w #$486,(a2)+ */
        wr8(m, a5 - 0x7E2Au, b);                       /* 0x003006 move.b (a0),(a2)+ */
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));    /* 0x003008 move.b -$7e18(a5),(a2)+ */
        push_long(m, r, 0x003010u);                    /* 0x00300C bsr.w $2e8c */
        Ea_002E8C(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);                /* 0x003014 move.w #$486,(a2)+ */
        wr8(m, a5 - 0x7E2Au, (uint8_t)r->d[2]);        /* 0x003018 move.b d2,(a2)+ */
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));    /* 0x00301A move.b -$7e18(a5),(a2)+ */
        push_long(m, r, 0x003022u);                    /* 0x00301E bsr.w $2e8c */
        Ea_002E8C(m, r);
    } else {
        /* ---- path 0x002F94 ---- */
        wr8(m, a5 - 0x7EACu + idx, b);                 /* 0x002F98 move.b (a0),(a2,d0.w) */

        wr16(m, a5 - 0x7E2Cu, 0x0381u);                /* 0x002FA0 move.w #$381,(a2)+ */
        wr8(m, a5 - 0x7E2Au, b);                       /* 0x002FA4 move.b (a0),(a2)+ */
        push_long(m, r, 0x002FAAu);                    /* 0x002FA6 bsr.w $2e8c */
        Ea_002E8C(m, r);

        wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x002FAA clr.w */
        wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x002FAE clr.w */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x002FB2 move.b $1(a0),-$7e19(a5) */

        push_long(m, r, 0x002FBCu);                    /* 0x002FB8 bsr.w $3706 */
        s_3706(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);                /* 0x002FC0 move.w #$486,(a2)+ */
        wr8(m, a5 - 0x7E2Au, b);                       /* 0x002FC4 move.b (a0),(a2)+ */
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));    /* 0x002FC6 move.b -$7e18(a5),(a2)+ */
        push_long(m, r, 0x002FCEu);                    /* 0x002FCA bsr.w $2e8c */
        Ea_002E8C(m, r);
    }
    r->a[7] += 4u;                                     /* 0x002FCE/0x003022 rts */
    return 0;
}

/* ROM 0x00342E: if the object id selected by arg1 has a live entry in the
 * A5+0x9E8F byte table, queue a 0x58A sound-DPRAM record for it:
 *
 *   00342E  movem.l d0-d1/a0-a2,-(sp)
 *   003432  d0 = arg1 ; a0 = long[A5-0x7EB4] ; a0 = long[a0 + d0.w*4] + 1
 *   003442  d0 = (byte[a0] - 1) * 8 + byte[a0+2]      (low byte add)
 *   003450  d0 = byte[A5 + 0x9E8F + d0.w]             (sign-extended index)
 *   003456  skip unless d0 != 0 and d0 == byte[a0+5]
 *   00345E  d1 = w[0xC00480] >> 1 ; seed the two A5-0x7E1C/0x7E1A words and
 *           the A5-0x7E19 byte from arg2 ; bsr 0x3706 (pitch) ;
 *           build the 5-byte record at A5-0x7E2C ; bsr 0x2E8C (emit) ;
 *           w[0xC00480] = d1 * 2
 *   00349A  movem.l (sp)+,d0-d1/a0-a2 ; rts
 */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. D0 is preserved by the ROM (movem.l d0,-(a7)); the branch on
 * A5-0x7E1C picks the sign of the correction. */
static int s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    /* 0x003710 tst.w -$7e1c(a5) ; 0x003714 beq.b $3728 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if (v >= 0) {                                     /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003722 */
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if (v > 0) {                                      /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);    /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003736 */
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));
    r->a[7] += 4u;
    return 0;
}

int Ea_00342E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0, a1, d0;

    /* 0x00342E movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u, sv_d0);
    wr32(m, sp - 16u, sv_d1);
    wr32(m, sp - 12u, sv_a0);
    wr32(m, sp - 8u, sv_a1);
    wr32(m, sp - 4u, sv_a2);

    /* 0x003432 move.w $18(a7),d0 ; 0x003436 movea.l -$7eb4(a5),a0 ;
     * 0x00343A movea.l (a0,d0.w*4),a0 ; 0x00343E adda.w #$1,a0 */
    d0 = (uint32_t)rd16(m, sp + 0x04u);
    r->a[0] = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, r->a[0] + (uint32_t)((int16_t)(uint16_t)d0 * 4)) + 1u;
    r->a[0] = a0;

    /* 0x003442 moveq #$0,d0 ; 0x003444 move.b (a0),d0 ; 0x003446 subi.w #$1,d0 ;
     * 0x00344A asl.w #$3,d0 ; 0x00344C add.b $2(a0),d0 */
    d0 = (uint32_t)rd8(m, a0);
    d0 = (d0 - 1u) & 0xFFFFu;
    d0 = (d0 << 3) & 0xFFFFu;
    d0 = (d0 & 0xFF00u) | (((d0 & 0xFFu) + rd8(m, a0 + 2u)) & 0xFFu);
    r->d[0] = (sv_d0 & 0xFFFF0000u) | d0;

    /* 0x003450 move.b $9e8f(a5,d0.w),d0: full-format EA, d16 sign-extended
     * (A5 + 0x9E8F == A5 - 0x6171 = 0x401E8F) plus the sign-extended D0.w */
    d0 = rd8(m, a5 - 0x6171u + (uint32_t)(int16_t)(uint16_t)d0);
    r->d[0] = (sv_d0 & 0xFFFF0000u) | d0;

    /* 0x003456 beq.b $349a ; 0x003458 cmp.b $5(a0),d0 ; 0x00345C bne.b $349a */
    if (d0 != 0u && (uint8_t)d0 == rd8(m, a0 + 5u)) {
        /* 0x00345E lea $c00000.l,a1 ; 0x003464 move.w $480(a1),d1 ;
         * 0x003468 lsr.w #$1,d1 */
        a1 = 0x00C00000u;
        r->a[1] = a1;
        uint32_t d1 = (uint32_t)(rd16(m, a1 + 0x480u) >> 1);
        r->d[1] = (sv_d1 & 0xFFFF0000u) | d1;

        /* 0x00346A move.w #$ffff,-$7e1c(a5) ; 0x003470 clr.w -$7e1a(a5) ;
         * 0x003474 move.b $1b(a7),-$7e19(a5) */
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, sp + 0x07u));

        /* 0x00347A bsr.w $3706 */
        push_long(m, r, 0x00347Eu);
        s_3706(m, r);

        /* 0x00347E lea -$7e2c(a5),a2 ; 0x003482..0x00348C build the record */
        r->a[2] = a5 - 0x7E2Cu;
        wr16(m, a5 - 0x7E2Cu, 0x058Au);
        wr8(m, a5 - 0x7E2Au, rd8(m, a0));
        wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
        wr8(m, a5 - 0x7E28u, rd8(m, a5 - 0x7E18u));

        /* 0x003490 bsr.w $2e8c */
        push_long(m, r, 0x003494u);
        Ea_002E8C(m, r);

        /* 0x003494 add.w d1,d1 ; 0x003496 move.w d1,$480(a1) */
        d1 = (r->d[1] & 0xFFFFu) * 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);
        wr16(m, 0x00C00480u, (uint16_t)d1);
    }

    /* 0x00349A movem.l (a7)+,d0-d1/a0-a2 ; 0x00349E rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;
    return 0;
}

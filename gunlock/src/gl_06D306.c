/* ROM 0x06D306: render $80(A4)+1 angled sprite parts from A4+0xA0 into the
 * sprite buffer below A0 down to A5+0x6204 and track off-screen count in $7E(A4). */
#include "gl_auto.h"

int Gl_06D306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u);            /* 0x06D306 movea.l $6204(a5),a1 */
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d7w = (uint16_t)r->d[7];

    r->a[1] = a1;
    if ((int32_t)a0 <= (int32_t)a1) {               /* 0x06D30A cmpa.l a1,a0 ; ble.w $6d39c */
        r->a[7] += 4u;
        return 0;
    }

    a3 = a4 + 0x00A0u;                              /* 0x06D310 lea.l $a0(a4),a3 */
    d7w = rd16(m, a4 + 0x0080u);                    /* 0x06D314 move.w $80(a4),d7 */
    wr16(m, a4 + 0x007Eu, d7w);                     /* 0x06D318 move.w d7,$7e(a4) */

    for (;;) {
        uint8_t ang;
        uint16_t idx, w, sx, sy;
        int32_t x, y;

        a0 -= 8u;                                   /* 0x06D31C subq.w #$8,a0 */
        a2 = 0x0006D3DEu;                           /* 0x06D31E lea.l $6d3de(pc),a2 */
        ang = rd8(m, a3 + 8u);                      /* 0x06D324 move.b $8(a3),d0 */
        idx = (uint16_t)((uint8_t)(ang + 4u) & 0xF8u); /* 0x06D328..0x06D32A */
        idx >>= 3;                                  /* 0x06D32E lsr.w #$3,d0 */
        wr16(m, a0, rd16(m, a2 + (uint32_t)idx * 2u)); /* 0x06D330 move.w (a2,d0.w*2),(a0) */

        x = (int32_t)(rd32(m, a3) - rd32(m, a5 - 0x2968u)); /* 0x06D334..0x06D33A */
        y = (int32_t)rd32(m, a3 + 4u);              /* 0x06D336 move.l $4(a3),d1 */
        d0 = (uint32_t)(x >> 8) - 8u;               /* 0x06D33E..0x06D342 */
        d1 = (uint32_t)(y >> 8) - 8u;               /* 0x06D340..06D344 */
        sx = (uint16_t)d0;                          /* 0x06D346 move.w d0,d2 */
        sy = (uint16_t)d1;                          /* 0x06D348 move.w d1,d3 */
        d2 = set_word(d2, sx);
        d3 = set_word(d3, sy);
        d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);  /* 0x06D34A andi.w #$fff,d0 */
        d1 = set_word(d1, (uint16_t)d1 & 0x0FFFu);  /* 0x06D34E andi.w #$fff,d1 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);        /* 0x06D352 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);        /* 0x06D354 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x06D356 clr.w -(a0) */

        a2 = 0x0006D39Eu;                           /* 0x06D358 lea.l $6d39e(pc),a2 */
        ang = rd8(m, a3 + 8u);                      /* 0x06D35E move.b $8(a3),d0 */
        idx = (uint16_t)((uint8_t)(ang + 4u) & 0xF8u); /* 0x06D362..0x06D364 */
        idx >>= 2;                                  /* 0x06D368 lsr.w #$2,d0 */
        w = rd16(m, a2 + (uint32_t)idx);            /* 0x06D36A move.w (a2,d0.w),d0 (scale=1) */
        d0 = set_word(d0, w);
        a2 = 0x000CD35Cu;                           /* 0x06D36E lea.l $cd35c.l,a2 */
        a0 -= 2u;
        wr16(m, a0, rd16(m, a2 + 2u + (uint32_t)(int32_t)(int16_t)w)); /* 0x06D374 move.w $2(a2,d0.w),-(a0) */

        sx = (uint16_t)(sx + 0x0078u);              /* 0x06D378 addi.w #$78,d2 */
        d2 = set_word(d2, sx);
        if (sx > 0x00F0u) {                         /* 0x06D37C cmpi.w #$f0,d2 ; bhi */
            wr16(m, a4 + 0x007Eu, (uint16_t)(rd16(m, a4 + 0x007Eu) - 1u)); /* 0x06D38C */
        } else {
            sy = (uint16_t)(sy + 0x00A8u);          /* 0x06D382 addi.w #$a8,d3 */
            d3 = set_word(d3, sy);
            if (sy > 0x0150u)                       /* 0x06D386 cmpi.w #$150,d3 ; bls */
                wr16(m, a4 + 0x007Eu, (uint16_t)(rd16(m, a4 + 0x007Eu) - 1u));
        }

        if ((int32_t)a0 <= (int32_t)a1)             /* 0x06D390 cmpa.l a1,a0 ; ble.b $6d39c */
            break;
        a3 += 0x000Cu;                              /* 0x06D394 adda.w #$c,a3 */
        d7w = (uint16_t)(d7w - 1u);                 /* 0x06D398 dbra d7,$6d31c */
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x06D39C rts */
    return 0;
}

/* ROM 0x042974: update and draw a sliding/flashing HUD element sprite */
#include "kk_auto.h"

int Kk_042974(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint16_t w;

    d5 = 0xFFF80000u;                                   /* 0x042974 move.l #$fff80000,d5 */
    d4 = rd32(m, a6 - 0x38u);                           /* 0x04297A move.l -$38(a6),d4 */
    d5 = d5 - d4;                                       /* 0x04297E sub.l d4,d5 */
    d5 = (uint32_t)((int32_t)d5 >> 2);                  /* 0x042980 asr.l #2,d5 */
    d4 = d4 + d5;                                       /* 0x042982 add.l d5,d4 */
    if ((int32_t)d4 < 0) {                              /* 0x042984 bpl.b 0x42990 */
        d4 = 0u;                                        /* 0x042986 moveq #0,d4 */
        wr32(m, a6 - 0x38u, d4);                        /* 0x042988 move.l d4,-$38(a6) */
        d2 = 0u;                                        /* 0x04298C moveq #0,d2 */
    } else {                                            /* 0x042990 */
        d4 &= 0x00F00000u;                              /* 0x042990 andi.l #$f00000,d4 */
        d4 += 0x00010000u;                              /* 0x042996 addi.l #$10000,d4 */
        d2 = 0xFFFFFFFFu;                               /* 0x04299C moveq #$ff,d2 */
    }
    wr32(m, a6 - 0x38u, d4);                            /* 0x04299E move.l d4,-$38(a6) */
    d5 = d4;                                            /* 0x0429A2 move.l d4,d5 */
    d4 = d4 << 8;                                       /* 0x0429A4 lsl.l #8,d4 */
    d4 = d4 + d5;                                       /* 0x0429A6 add.l d5,d4 */
    d4 = (d4 & 0xFFFF0000u) | 0x0080u;                  /* 0x0429A8 move.w #$80,d4 */

    if (rd8(m, a6 - 0x34u) != 0u) {                     /* 0x0429AC tst.b -$34(a6); beq.b 0x429b8 */
        d0 = (d0 & 0xFFFF0000u) | 0x1216u;              /* 0x0429B2 move.w #$1216,d0 */
    } else {                                            /* 0x0429B8 */
        w = (uint16_t)(0x1214u + rd16(m, a6 - 0x40u));  /* 0x0429B8..0x0429BC */
        d0 = (d0 & 0xFFFF0000u) | w;
    }

    d5 = (d5 & 0xFFFF0000u) | 0x0328u;                  /* 0x0429C0 move.w #$328,d5 */
    if ((int16_t)rd16(m, a6 - 0x2Au) < 0x12C) {         /* 0x0429C4..0x0429CA cmpi.w #$12c,-$2a(a6); bge */
        uint16_t tw = rd16(m, a6 - 0x2Au);
        w = (uint16_t)(rd16(m, a6 - 0x28u) & 7u);       /* 0x0429CC..0x0429D0 */
        if ((int16_t)tw < 0xB4) {                       /* 0x0429D4..0x0429DA cmpi.w #$b4,-$2a(a6); bge */
            w &= 3u;                                    /* 0x0429DC andi.w #3,d1 */
            if ((int16_t)tw < 0x3C) {                   /* 0x0429E0..0x0429E6 cmpi.w #$3c,-$2a(a6); bge */
                w &= 1u;                                /* 0x0429E8 andi.w #1,d1 */
            }
        }
        d1 = (d1 & 0xFFFF0000u) | w;                    /* 0x0429EC tst.w d1 */
        if (w == 0u) {                                  /* 0x0429EE bne.b 0x429f4 */
            d5 = (d5 & 0xFFFF0000u) | 0x0330u;          /* 0x0429F0 move.w #$330,d5 */
        }
    }

    w = (uint16_t)((d2 & 0xFFFFu) + 0x81u);             /* 0x0429F4..0x0429F6 */
    d3 = (d3 & 0xFFFF0000u) | w;
    if (rd16(m, a6 - 0x40u) == 0u) {                    /* 0x0429FA tst.w -$40(a6); bne.b 0x42a08 */
        w = (uint16_t)((d2 & 0xFFFFu) + 0xCFu);         /* 0x042A00 addi.w #$cf,d2 */
    } else {
        w = (uint16_t)((d2 & 0xFFFFu) + 0x73u);         /* 0x042A08 addi.w #$73,d2 */
    }
    d2 = (d2 & 0xFFFF0000u) | w;

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    return Kk_003E3C(m, r);                             /* 0x042A04/0x042A0C jmp $3e3c.w */
}

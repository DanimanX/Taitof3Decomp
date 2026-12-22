/* ROM 0x0505AE: break the floor from D4 / D5 outwards, 32 pixels per step (0x04D7E2), a task body */
#include "kk_auto.h"

int Kk_0505AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000505AEu: goto L_0505AE;
    case 0x000505C8u: goto L_0505C8;
    case 0x0005061Cu: goto L_05061C;
    case 0x00050670u: goto L_050670;
    case 0x00050614u: goto L_050614;
    case 0x00050668u: goto L_050668;
    case 0x000505CAu: goto L_0505CA;
    case 0x0005060Cu: goto L_05060C;
    case 0x00050660u: goto L_050660;
    default: goto L_0505AE;
    }

L_0505AE:
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x616Au));                /* 0x0505AE move.w $616a(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x0505B2 addi.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);                    /* 0x0505B6 move.w d2, d3 */
L_0505B8:
    if (rd16(m, a5 + 0x45ACu) != 0x0005u) goto L_0505CA;               /* 0x0505B8..0x0505BE cmpi.w #$5, $45ac(a5) ; bne.b $505ca */
    push_word(m, r, 0x0002u);                                          /* 0x0505C0 move.w #$2, -(a7) */
    push_long(m, r, 0x000505C8u);                                      /* 0x0505C4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0505C8:
    r->a[7] += 2u;                                                     /* 0x0505C8 addq.l #$2, a7 */
L_0505CA:
    if ((int16_t)r->d[2] < (int16_t)r->d[4]) goto L_050614;            /* 0x0505CA..0x0505CC cmp.w d4, d2 ; blt.b $50614 */
    r->d[0] = 3u;                                                      /* 0x0505CE moveq #$3, d0 */
    if (rd16(m, a5 + 0x45ACu) != 0x0005u) goto L_0505DA;               /* 0x0505D0..0x0505D6 cmpi.w #$5, $45ac(a5) ; bne.b $505da */
    r->d[0] = 2u;                                                      /* 0x0505D8 moveq #$2, d0 */
L_0505DA:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x0505DA move.w d2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x616Au))); /* 0x0505DC sub.w $616a(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0020u)); /* 0x0505E0 addi.w #$20, d1 */
    {                                                                  /* 0x0505E4..0x0505E8 subi.w #$180, d1 ; bcs.b $505ec */
        const uint16_t s = 0x0180u, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d < s) goto L_0505EC;
    }
    r->d[0] = 4u;                                                      /* 0x0505EA moveq #$4, d0 */
L_0505EC:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x0505EC move.w d2, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x0505EE swap d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0020u)); /* 0x0505F0 subi.w #$20, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x0505F4 move.w d2, d1 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6156u));                /* 0x0505F6 move.w $6156(a5), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, a5 + 0x6158u));                /* 0x0505FA move.w $6158(a5), d7 */
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[4]);                          /* 0x0505FE move.w d4, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[5]);                          /* 0x050602 move.w d5, $6158(a5) */
    push_long(m, r, 0x0005060Cu);                                      /* 0x050606 jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05060C:
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[6]);                          /* 0x05060C move.w d6, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[7]);                          /* 0x050610 move.w d7, $6158(a5) */
L_050614:
    push_word(m, r, 0x0001u);                                          /* 0x050614 move.w #$1, -(a7) */
    push_long(m, r, 0x0005061Cu);                                      /* 0x050618 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05061C:
    r->a[7] += 2u;                                                     /* 0x05061C addq.l #$2, a7 */
    if ((int16_t)r->d[3] > (int16_t)r->d[5]) goto L_050668;            /* 0x05061E..0x050620 cmp.w d5, d3 ; bgt.b $50668 */
    r->d[0] = 3u;                                                      /* 0x050622 moveq #$3, d0 */
    if (rd16(m, a5 + 0x45ACu) != 0x0005u) goto L_05062E;               /* 0x050624..0x05062A cmpi.w #$5, $45ac(a5) ; bne.b $5062e */
    r->d[0] = 2u;                                                      /* 0x05062C moveq #$2, d0 */
L_05062E:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x05062E move.w d3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x616Au))); /* 0x050630 sub.w $616a(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0020u)); /* 0x050634 addi.w #$20, d1 */
    {                                                                  /* 0x050638..0x05063C subi.w #$180, d1 ; bcs.b $50640 */
        const uint16_t s = 0x0180u, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d < s) goto L_050640;
    }
    r->d[0] = 4u;                                                      /* 0x05063E moveq #$4, d0 */
L_050640:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x050640 move.w d3, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x050642 swap d1 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0020u)); /* 0x050644 addi.w #$20, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x050648 move.w d3, d1 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6156u));                /* 0x05064A move.w $6156(a5), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, a5 + 0x6158u));                /* 0x05064E move.w $6158(a5), d7 */
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[4]);                          /* 0x050652 move.w d4, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[5]);                          /* 0x050656 move.w d5, $6158(a5) */
    push_long(m, r, 0x00050660u);                                      /* 0x05065A jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_050660:
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[6]);                          /* 0x050660 move.w d6, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[7]);                          /* 0x050664 move.w d7, $6158(a5) */
L_050668:
    push_word(m, r, 0x0001u);                                          /* 0x050668 move.w #$1, -(a7) */
    push_long(m, r, 0x00050670u);                                      /* 0x05066C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050670:
    r->a[7] += 2u;                                                     /* 0x050670 addq.l #$2, a7 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)r->d[2] < (int16_t)r->d[4]) ? 0xFFu : 0u); /* 0x050672..0x050674 cmp.w d4, d2 ; slt.b d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (((int16_t)r->d[3] > (int16_t)r->d[5]) ? 0xFFu : 0u); /* 0x050676..0x050678 cmp.w d5, d3 ; sgt.b d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & (uint8_t)r->d[1]); /* 0x05067A..0x05067C and.b d1, d0 ; beq.w $505b8 */
    if ((uint8_t)r->d[0] == 0u) goto L_0505B8;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x050680 rts  */
    return 0;
}

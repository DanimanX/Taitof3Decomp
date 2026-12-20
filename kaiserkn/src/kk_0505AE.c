/* ROM 0x0505AE: wipe columns outward from screen center (A5+0x616A+0xA0) between D4 and D5 by spawning tiles via Kk_04D7E2, yielding per frame via 0x000A86. */
#include "kk_auto.h"

int Kk_0505AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w, d7w;

    switch (r->pc) {
    case 0x000505AEu: goto L_0505AE;
    case 0x000505C8u: goto L_0505C8;
    case 0x0005061Cu: goto L_05061C;
    case 0x00050670u: goto L_050670;
    default: return -1;
    }

L_0505AE:
    d2w = rd16(m, a5 + 0x616Au);                                   /* 0x0505AE move.w $616a(a5), d2 */
    d2w = (uint16_t)(d2w + 0x00A0u);                               /* 0x0505B2 addi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = d2w;                                                     /* 0x0505B6 move.w d2, d3 */
    r->d[3] = set_word(r->d[3], d3w);

L_0505B8:
    if (rd16(m, a5 + 0x45ACu) == 5u) {                             /* 0x0505B8..0x0505BE cmpi.w #5, $45ac(a5) ; bne $505ca */
        /* 0x0505C0 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0002u);                                  /* 0x0505C0 move.w #$2, -(a7) */
        push_long(m, r, 0x000505C8u);                              /* 0x0505C4 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    goto L_0505CA;

L_0505C8:
    /* 0x0505C8 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x0505C8 addq.l #$2, a7 */

L_0505CA:
    d2w = (uint16_t)r->d[2];
    d4w = (uint16_t)r->d[4];
    d5w = (uint16_t)r->d[5];
    if ((int16_t)d2w < (int16_t)d4w) {                             /* 0x0505CA..0x0505CC cmp.w d4, d2 ; blt $50614 */
        goto L_050614;
    }
    r->d[0] = 3u;                                                  /* 0x0505CE moveq #$3, d0 */
    if (rd16(m, a5 + 0x45ACu) == 5u) {                             /* 0x0505D0..0x0505D6 cmpi.w #5, $45ac(a5) ; bne $505da */
        r->d[0] = 2u;                                              /* 0x0505D8 moveq #$2, d0 */
    }
    d1w = (uint16_t)(d2w - rd16(m, a5 + 0x616Au));                 /* 0x0505DA..0x0505DC */
    d1w = (uint16_t)(d1w + 0x0020u);                               /* 0x0505E0 addi.w #$20, d1 */
    if (d1w >= 0x0180u) {                                          /* 0x0505E4..0x0505E8 subi.w #$180, d1 ; bcs $505ec */
        r->d[0] = 4u;                                              /* 0x0505EA moveq #$4, d0 */
    }
    d1w = (uint16_t)(d1w - 0x0180u);
    r->d[1] = ((uint32_t)d2w << 16);                               /* 0x0505EC..0x0505EE move.w d2, d1 ; swap d1 */
    d2w = (uint16_t)(d2w - 0x0020u);                               /* 0x0505F0 subi.w #$20, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[1] = set_word(r->d[1], d2w);                              /* 0x0505F4 move.w d2, d1 */
    d6w = rd16(m, a5 + 0x6156u);                                   /* 0x0505F6 move.w $6156(a5), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = rd16(m, a5 + 0x6158u);                                   /* 0x0505FA move.w $6158(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);
    wr16(m, a5 + 0x6156u, d4w);                                    /* 0x0505FE move.w d4, $6156(a5) */
    wr16(m, a5 + 0x6158u, d5w);                                    /* 0x050602 move.w d5, $6158(a5) */
    push_long(m, r, 0x0005060Cu);                                  /* 0x050606 jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[6]);                      /* 0x05060C move.w d6, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[7]);                      /* 0x050610 move.w d7, $6158(a5) */

L_050614:
    push_word(m, r, 0x0001u);                                      /* 0x050614 move.w #$1, -(a7) */
    push_long(m, r, 0x0005061Cu);                                  /* 0x050618 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_05061C:
    r->a[7] += 2u;                                                 /* 0x05061C addq.l #$2, a7 */
    d3w = (uint16_t)r->d[3];
    d4w = (uint16_t)r->d[4];
    d5w = (uint16_t)r->d[5];
    if ((int16_t)d3w > (int16_t)d5w) {                             /* 0x05061E..0x050620 cmp.w d5, d3 ; bgt $50668 */
        goto L_050668;
    }
    r->d[0] = 3u;                                                  /* 0x050622 moveq #$3, d0 */
    if (rd16(m, a5 + 0x45ACu) == 5u) {                             /* 0x050624..0x05062A cmpi.w #5, $45ac(a5) ; bne $5062e */
        r->d[0] = 2u;                                              /* 0x05062C moveq #$2, d0 */
    }
    d1w = (uint16_t)(d3w - rd16(m, a5 + 0x616Au));                 /* 0x05062E..0x050630 */
    d1w = (uint16_t)(d1w + 0x0020u);                               /* 0x050634 addi.w #$20, d1 */
    if (d1w >= 0x0180u) {                                          /* 0x050638..0x05063C subi.w #$180, d1 ; bcs $50640 */
        r->d[0] = 4u;                                              /* 0x05063E moveq #$4, d0 */
    }
    r->d[1] = ((uint32_t)d3w << 16);                               /* 0x050640..0x050642 move.w d3, d1 ; swap d1 */
    d3w = (uint16_t)(d3w + 0x0020u);                               /* 0x050644 addi.w #$20, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], d3w);                              /* 0x050648 move.w d3, d1 */
    d6w = rd16(m, a5 + 0x6156u);                                   /* 0x05064A move.w $6156(a5), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = rd16(m, a5 + 0x6158u);                                   /* 0x05064E move.w $6158(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);
    wr16(m, a5 + 0x6156u, d4w);                                    /* 0x050652 move.w d4, $6156(a5) */
    wr16(m, a5 + 0x6158u, d5w);                                    /* 0x050656 move.w d5, $6158(a5) */
    push_long(m, r, 0x00050660u);                                  /* 0x05065A jsr $4d7e2.l */
    if (Kk_04D7E2(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[6]);                      /* 0x050660 move.w d6, $6156(a5) */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[7]);                      /* 0x050664 move.w d7, $6158(a5) */

L_050668:
    push_word(m, r, 0x0001u);                                      /* 0x050668 move.w #$1, -(a7) */
    push_long(m, r, 0x00050670u);                                  /* 0x05066C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_050670:
    r->a[7] += 2u;                                                 /* 0x050670 addq.l #$2, a7 */
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];
    d4w = (uint16_t)r->d[4];
    d5w = (uint16_t)r->d[5];
    d0w = ((int16_t)d2w < (int16_t)d4w) ? 0x00FFu : 0x0000u;       /* 0x050672..0x050674 cmp.w d4, d2 ; slt.b d0 */
    d1w = ((int16_t)d3w > (int16_t)d5w) ? 0x00FFu : 0x0000u;       /* 0x050676..0x050678 cmp.w d5, d3 ; sgt.b d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0w & d1w);               /* 0x05067A and.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1w;
    if ((d0w & d1w) == 0u) {                                       /* 0x05067C beq.w $505b8 */
        goto L_0505B8;
    }
    /* 0x050680 (no capture reaches it yet, not counted) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x050680 rts */
    r->a[7] += 4u;
    return 0;
}

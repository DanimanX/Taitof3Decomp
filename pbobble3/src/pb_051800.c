/* ROM 0x051800: clamp/bounce X against bounds, compute sprite params, emit via mid-entry 0x002AE0, and store state to (A4)/(A6). */
#include "pb_auto.h"

/* partial 0x002ACA (entry 0x002AE0): mid-instruction entry into 0x002ACA; OR 0x48 into D3.b, combine (A1)+/D0 into *(A0), advance A0 by 8, increment A5-0x2362. */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                              /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                                 /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)(d0 & 0xFFFFu);                /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (d0 & 0x00FFu)); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                               /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                       /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x002AF8 rts */
    return 0;
}

int Pb_051800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7;
    uint16_t d5w;
    uint16_t d6w;
    uint16_t d7w;

    if ((int32_t)d0 <= (int32_t)d6) {               /* 0x051800..0x051802 cmp.l d6, d0 ; bgt.w $5180a */
        d0 = d6;                                    /* 0x051806 move.l d6, d0 */
        d2 = (uint32_t)(-(int32_t)d2);              /* 0x051808 neg.l d2 */
    }

    d6 = (uint32_t)(uint16_t)(0x0130u + (uint16_t)d5); /* 0x05180A..0x051810 moveq #$0, d6 ; move.w #$130, d6 ; add.w d5, d6 */
    d6 = (d6 >> 16) | (d6 << 16);                   /* 0x051812 swap d6 */
    if ((int32_t)d0 >= (int32_t)d6) {               /* 0x051814..0x051816 cmp.l d6, d0 ; blt.w $5181e */
        d0 = d6;                                    /* 0x05181A move.l d6, d0 */
        d2 = (uint32_t)(-(int32_t)d2);              /* 0x05181C neg.l d2 */
    }

    d6 = (d0 >> 16) | (d0 << 16);                   /* 0x05181E..0x051822 move.l d0, d6 ; swap d6 */
    d7 = (d1 >> 16) | (d1 << 16);                   /* 0x051820..0x051824 move.l d1, d7 ; swap d7 */
    d5w = (uint16_t)(((uint16_t)d4) >> 5);          /* 0x051826..0x051828 move.w d4, d5 ; lsr.w #$5, d5 */
    d6w = (uint16_t)((uint16_t)d6 + d5w);           /* 0x05182A add.w d5, d6 */
    d7w = (uint16_t)((uint16_t)d7 + d5w);           /* 0x05182C add.w d5, d7 */
    d6 = set_word(d6, d6w);
    d7 = set_word(d7, d7w);

    d5w = (uint16_t)((((uint16_t)d4) << 8) | (uint8_t)d4); /* 0x05182E..0x051832 move.w d4, d5 ; lsl.w #$8, d5 ; move.b d4, d5 */
    d5 = set_word(d5, d5w);

    push_word(m, r, 0u);                            /* 0x051834 move.w #$0, -(a7) */
    push_word(m, r, 0x01AAu);                       /* 0x051838 move.w #$1aa, -(a7) */
    push_word(m, r, d7w);                           /* 0x05183C move.w d7, -(a7) */
    push_word(m, r, d6w);                           /* 0x05183E move.w d6, -(a7) */
    push_word(m, r, d5w);                           /* 0x051840 move.w d5, -(a7) */
    push_long(m, r, 0x00160CD0u);                   /* 0x051842 move.l #$160cd0, -(a7) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    push_long(m, r, 0x0005184Eu);                   /* 0x051848 jsr $2ae0.l */
    if (sub_002AE0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                 /* 0x05184E lea.l $e(a7), a7 */

    if (rd8(m, a5 + 0x2FA2u) != 0u) {               /* 0x051852..0x051856 tst.b $2fa2(a5) ; bne.w $518e6 */
        wr32(m, r->a[6], 0u);                       /* 0x0518E6 clr.l (a6) */
        r->a[7] += 4u;                              /* 0x0518E8 rts */
        return 0;
    }

    if ((int16_t)d4 > 0) {                          /* 0x05185A..0x05185C tst.w d4 ; bgt.w $517d2 */
        wr32(m, r->a[4] + 0u, r->d[0]);             /* 0x0517D2 movem.l d0-d5, (a4) */
        wr32(m, r->a[4] + 4u, r->d[1]);
        wr32(m, r->a[4] + 8u, r->d[2]);
        wr32(m, r->a[4] + 12u, r->d[3]);
        wr32(m, r->a[4] + 16u, r->d[4]);
        wr32(m, r->a[4] + 20u, r->d[5]);
        wr32(m, r->a[6], 0x0013316Eu);              /* 0x0517D6 move.l #$13316e, (a6) */
        r->a[7] += 4u;                              /* 0x0517DC rts */
        return 0;
    }

    r->d[4] = 0u;                                   /* 0x051860 moveq #$0, d4 */
    wr32(m, r->a[4] + 0u, r->d[0]);                 /* 0x051862 movem.l d0-d4, (a4) */
    wr32(m, r->a[4] + 4u, r->d[1]);
    wr32(m, r->a[4] + 8u, r->d[2]);
    wr32(m, r->a[4] + 12u, r->d[3]);
    wr32(m, r->a[4] + 16u, r->d[4]);
    wr32(m, r->a[6], 0x001331FEu);                  /* 0x051866 move.l #$1331fe, (a6) */
    r->a[7] += 4u;                                  /* 0x05186C rts */
    return 0;
}

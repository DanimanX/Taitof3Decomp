/* ROM 0x02573A: draw player win/combo badge at tilemap A0 (9 blank tiles if Z=1 on entry, else 5 label tiles + 3-digit decimal via 0x0022F8). */
#include "kk_auto.h"

/* ROM 0x00233C/0x002344: emit one decimal digit (or space if leading zero) from D4 / D7.w to -(A0). */
static void sKk_00233C(const f3mem_t *m, f3regs_t *r, int force_digit)
{
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t d4 = r->d[4];
    uint16_t quot, rem;

    if (!force_digit) {
        quot = (uint16_t)(d4 / d7w);                               /* 0x00233C divu.w d7,d4 */
        rem = (uint16_t)(d4 % d7w);
        d4 = ((uint32_t)rem << 16) | quot;
        if (quot == 0u) {                                          /* 0x00233E bne.b $2344 */
            d6w = (d6w & 0xFF00u) | (d5w & 0x00FFu);               /* 0x002340 move.b d5,d6 */
            goto emit;                                             /* 0x002342 bra.b $234c */
        }
    }
    d5w = 0x0030u;                                                 /* 0x002344 move.w #$30,d5 */
    d6w = (d6w & 0xFF00u) | (uint16_t)(d4 & 0x00FFu);              /* 0x002348 move.b d4,d6 */
    d6w = (uint16_t)(d6w + d5w);                                   /* 0x00234A add.w d5,d6 */
emit:
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6,-(a0) */
    wr16(m, r->a[0], d6w);
    rem = (uint16_t)(d4 >> 16);                                    /* 0x00234E..0x002350 swap d4 ; ext.l d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)rem;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

/* ROM 0x0022F8: format unsigned byte D0&0xFF as 3 space-padded tile words into -(A0). */
static void sKk_0022F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 16u;                                            /* 0x0022F8 movem.l d4-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    r->d[4] = r->d[0] & 0x000000FFu;                               /* 0x0022FC..0x0022FE move.l d0,d4 ; andi.l #$ff,d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);                          /* 0x002304 move.w #$20,d5 */

    r->d[7] = 0x00000064u;                                         /* 0x00232C moveq #$64,d7 */
    push_long(m, r, 0x00002330u);                                  /* 0x00232E bsr.b $233c */
    sKk_00233C(m, r, 0);

    r->d[7] = 0x0000000Au;                                         /* 0x002330 moveq #$a,d7 */
    push_long(m, r, 0x00002334u);                                  /* 0x002332 bsr.b $233c */
    sKk_00233C(m, r, 0);

    push_long(m, r, 0x00002336u);                                  /* 0x002334 bsr.b $2344 */
    sKk_00233C(m, r, 1);

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x00233A rts */
}

int Kk_02573A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int i;

    if ((r->sr & 0x04u) == 0u) {                                   /* 0x02573A beq.b $25768 */
        for (i = 0; i < 5; i++) {                                  /* 0x02573C..0x025752 */
            wr16(m, a0 - (uint32_t)(i * 2), (uint16_t)(0x91E0u + (uint16_t)i));
        }
        r->a[0] = a0 - 0x0Au;                                      /* 0x025758 suba.l #$a,a0 */
        r->d[6] = set_word(r->d[6], 0x8300u);                      /* 0x02575E move.w #$8300,d6 */
        push_long(m, r, 0x00025766u);                              /* 0x025762 jsr $22f8.w */
        sKk_0022F8(m, r);
        r->a[7] += 4u;                                             /* 0x025766 rts */
        return 0;
    }

    for (i = 0; i < 9; i++) {                                      /* 0x025768..0x025796 */
        wr16(m, a0 - (uint32_t)(i * 2), (uint16_t)(0x91F0u + (uint16_t)i));
    }
    r->a[7] += 4u;                                                 /* 0x02579C rts */
    return 0;
}

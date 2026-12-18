/* ROM 0x047A7C: write tilemap name and dimensions (W:H) for entry D7.w to 0x61C122 / 0x61C1A2 via 0x0022F8. */
#include "kk_auto.h"

/* ROM 0x00233C: emit one decimal digit (or leading pad D5.b) from D4 / D7.w to -(A0) and keep remainder in D4. */
static void sKk_00233C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint8_t from_2344)
{
    uint32_t d4 = r->d[4];
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t quot = 0u;
    uint16_t rem = 0u;

    push_long(m, r, ret_pc);

    if (!from_2344) {
        quot = (uint16_t)(d4 / d7w);                               /* 0x00233C divu.w d7,d4 */
        rem = (uint16_t)(d4 % d7w);
        d4 = ((uint32_t)rem << 16) | quot;
        r->d[4] = d4;
        if (quot == 0u) {                                          /* 0x00233E bne.b $2344 */
            d6w = (uint16_t)((d6w & 0xFF00u) | (d5w & 0x00FFu));   /* 0x002340 move.b d5,d6 */
            r->d[6] = set_word(r->d[6], d6w);
            goto emit;                                             /* 0x002342 bra.b $234c */
        }
    }

    d5w = 0x0030u;                                                 /* 0x002344 move.w #$30,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d6w = (uint16_t)((d6w & 0xFF00u) | (d4 & 0x00FFu));            /* 0x002348 move.b d4,d6 */
    d6w = (uint16_t)(d6w + d5w);                                   /* 0x00234A add.w d5,d6 */
    r->d[6] = set_word(r->d[6], d6w);

emit:
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6,-(a0) */
    wr16(m, r->a[0], d6w);
    d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)(d4 >> 16);         /* 0x00234E..0x002350 swap d4 ; ext.l d4 */
    r->d[4] = d4;
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

/* ROM 0x0022F8: format unsigned byte D0.b as 3-char space-padded decimal to -(A0). */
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

    r->d[7] = 100u;                                                /* 0x00232C moveq #$64,d7 */
    sKk_00233C(m, r, 0x00002330u, 0u);                             /* 0x00232E bsr.b $233c */
    r->d[7] = 10u;                                                 /* 0x002330 moveq #$a,d7 */
    sKk_00233C(m, r, 0x00002334u, 0u);                             /* 0x002332 bsr.b $233c */
    sKk_00233C(m, r, 0x00002336u, 1u);                             /* 0x002334 bsr.b $2344 */

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x00233A rts */
}

int Kk_047A7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tmp;
    uint32_t a1;
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t d0w;
    uint8_t ch;

    tmp = r->d[6];                                                 /* 0x047A7C exg.l d6,d1 */
    r->d[6] = r->d[1];
    r->d[1] = tmp;

    r->a[0] = 0x0061C1A2u;                                         /* 0x047A7E lea.l $61c1a2.l,a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x047A84 move.w #$8500,d6 */
    a1 = rd32(m, 0x000472B0u + (uint32_t)((int32_t)(int16_t)d7w * 4)); /* 0x047A88 movea.l $472b0(pc,d7.w*4),a1 */

    d0w = (uint16_t)rd8(m, a1) + 1u;                               /* 0x047A8E..0x047A92 clr.w d0 ; move.b (a1)+,d0 ; addq.w #$1,d0 */
    a1 += 1u;
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00047A98u);                                  /* 0x047A94 jsr $22f8.w */
    sKk_0022F8(m, r);

    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Au;                     /* 0x047A98 move.b #$3a,d6 */
    r->a[0] -= 2u;                                                 /* 0x047A9C move.w d6,-(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);

    d0w = (uint16_t)rd8(m, a1) + 1u;                               /* 0x047A9E..0x047AA2 clr.w d0 ; move.b (a1)+,d0 ; addq.w #$1,d0 */
    a1 += 1u;
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00047AA8u);                                  /* 0x047AA4 jsr $22f8.w */
    sKk_0022F8(m, r);

    r->a[0] = 0x0061C122u;                                         /* 0x047AA8 lea.l $61c122.l,a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x047AAE move.w #$8500,d6 */
    d0w = (uint16_t)(d7w + d7w);                                   /* 0x047AB2..0x047AB4 move.w d7,d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = 0x00045A50u + (uint32_t)((int32_t)(int16_t)d0w * 8);      /* 0x047AB6 lea.l $45a50(pc,d0.w*8),a1 */

    for (;;) {                                                     /* 0x047ABC..0x047AC2 bra.b $47ac0 */
        ch = rd8(m, a1);                                           /* 0x047AC0 move.b (a1)+,d6 */
        a1 += 1u;
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x047AC2 bne.b $47abe */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x047ABE move.w d6,-(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->a[1] = a1;

    tmp = r->d[6];                                                 /* 0x047AC4 exg.l d6,d1 */
    r->d[6] = r->d[1];
    r->d[1] = tmp;

    r->a[7] += 4u;                                                 /* 0x047AC6 rts */
    return 0;
}

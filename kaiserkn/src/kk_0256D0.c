/* ROM 0x0256D0: draw both fighters' name strings at 0x61CCBE/0x61CCA2 and (when enabled) win counts via 0x02573A. */
#include "kk_auto.h"

/* ROM 0x0022CA: write null-terminated ASCII string from A1 backwards as 16-bit tiles (attr in D6 high byte) to -(A0). */
static void sKk_0022CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t ch = rd8(m, a1++);                                 /* 0x0022CA move.b (a1)+, d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022CC beq.b $22d2 */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022CE move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    r->a[1] = a1;
    r->a[0] = a0;
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022D2 rts */
}

/* 0x00233C (no capture reaches it yet, not counted): divide D4 by D7.w, emit digit/space to -(A0), leave remainder in D4. */
static int sKk_00233C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t quot = (uint16_t)(d4 / d7w);
    uint16_t rem = (uint16_t)(d4 % d7w);

    d4 = ((uint32_t)rem << 16) | quot;                             /* 0x00233C divu.w d7, d4 */
    r->d[4] = d4;
    if (quot != 0u) {                                              /* 0x00233E bne.b $2344 */
        return Kk_002344(m, r);
    }

    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[5];          /* 0x002340 move.b d5, d6 */
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->d[4] = (uint32_t)(int32_t)(int16_t)rem;                     /* 0x00234E..0x002350 swap d4 ; ext.l d4 */
    r->a[7] += 4u;                                                 /* 0x002352 rts */
    return 0;
}

/* 0x0022F8 (no capture reaches it yet, not counted): draw 3-digit decimal D0.b backwards to -(A0) with attribute D6 high byte. */
static int sKk_0022F8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                                /* 0x0022F8 movem.l d4-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    r->d[4] = r->d[0] & 0xFFu;                                     /* 0x0022FC..0x0022FE move.l d0, d4 ; andi.l #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);                          /* 0x002304 move.w #$20, d5 */
    r->d[7] = 0x00000064u;                                         /* 0x00232C moveq #$64, d7 */
    push_long(m, r, 0x00002330u);                                  /* 0x00232E bsr.b $233c */
    if (sKk_00233C(m, r) < 0) {
        return -1;
    }
    r->d[7] = 0x0000000Au;                                         /* 0x002330 moveq #$a, d7 */
    push_long(m, r, 0x00002334u);                                  /* 0x002332 bsr.b $233c */
    if (sKk_00233C(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002336u);                                  /* 0x002334 bsr.b $2344 */
    if (Kk_002344(m, r) < 0) {
        return -1;
    }

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+, d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                 /* 0x00233A rts */
    return 0;
}

/* 0x02573A (no capture reaches it yet, not counted): draw win count D0.w at A0 (or "0 WIN" label if zero). */
static int sKk_02573A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02573A beq.b $25768 */
        wr16(m, a0, 0x91E0u);                                      /* 0x02573C */
        wr16(m, a0 - 2u, 0x91E1u);                                 /* 0x025740 */
        wr16(m, a0 - 4u, 0x91E2u);                                 /* 0x025746 */
        wr16(m, a0 - 6u, 0x91E3u);                                 /* 0x02574C */
        wr16(m, a0 - 8u, 0x91E4u);                                 /* 0x025752 */
        r->a[0] = a0 - 0x0Au;                                      /* 0x025758 suba.l #$a, a0 */
        r->d[6] = set_word(r->d[6], 0x8300u);                      /* 0x02575E move.w #$8300, d6 */
        push_long(m, r, 0x00025766u);                              /* 0x025762 jsr $22f8.w */
        if (sKk_0022F8(m, r) < 0) {
            return -1;
        }
        r->a[7] += 4u;                                             /* 0x025766 rts */
        return 0;
    }

    wr16(m, a0, 0x91F0u);                                          /* 0x025768 */
    wr16(m, a0 - 2u, 0x91F1u);                                     /* 0x02576C */
    wr16(m, a0 - 4u, 0x91F2u);                                     /* 0x025772 */
    wr16(m, a0 - 6u, 0x91F3u);                                     /* 0x025778 */
    wr16(m, a0 - 8u, 0x91F4u);                                     /* 0x02577E */
    wr16(m, a0 - 0x0Au, 0x91F5u);                                  /* 0x025784 */
    wr16(m, a0 - 0x0Cu, 0x91F6u);                                  /* 0x02578A */
    wr16(m, a0 - 0x0Eu, 0x91F7u);                                  /* 0x025790 */
    wr16(m, a0 - 0x10u, 0x91F8u);                                  /* 0x025796 */
    r->a[7] += 4u;                                                 /* 0x02579C rts */
    return 0;
}

int Kk_0256D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    d0w = (uint16_t)rd8(m, a3 + 0xE8u);                            /* 0x0256D0..0x0256D2 moveq #0,d0 ; move.b $e8(a3),d0 */
    d0w = (uint16_t)(d0w << 2);                                    /* 0x0256D6..0x0256D8 add.w d0,d0 ; add.w d0,d0 */
    r->d[0] = (uint32_t)d0w;
    r->a[1] = rd32(m, 0x000255AEu + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0256DA movea.l $fed2(pc,d0.w),a1 */
    r->a[0] = 0x0061CCBEu;                                         /* 0x0256E0 lea.l $61ccbe.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x0256E6 move.w #$8500, d6 */
    push_long(m, r, 0x000256EEu);                                  /* 0x0256EA jsr $22ca.w */
    sKk_0022CA(m, r);

    d0w = (uint16_t)rd8(m, a4 + 0xE8u);                            /* 0x0256EE..0x0256F0 moveq #0,d0 ; move.b $e8(a4),d0 */
    d0w = (uint16_t)(d0w << 2);                                    /* 0x0256F4..0x0256F6 add.w d0,d0 ; add.w d0,d0 */
    r->d[0] = (uint32_t)d0w;
    r->a[1] = rd32(m, 0x000255DEu + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0256F8 movea.l $fee4(pc,d0.w),a1 */
    r->a[0] = 0x0061CCA2u;                                         /* 0x0256FE lea.l $61cca2.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x025704 move.w #$8500, d6 */
    push_long(m, r, 0x0002570Cu);                                  /* 0x025708 jsr $22ca.w */
    sKk_0022CA(m, r);

    if (rd8(m, a5 + 0x139Bu) == 0u) {                              /* 0x02570C..0x025710 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x0256CE rts */
        return 0;
    }
    if (rd8(m, a5 + 0x139Cu) == 0u) {                              /* 0x025712..0x025716 tst.b $139c(a5) ; beq.b $256ce */
        r->a[7] += 4u;                                             /* 0x0256CE rts */
        return 0;
    }

    /* 0x025718..0x025720 (no capture reaches it yet, not counted) */
    d0w = (uint16_t)(rd16(m, a3 + 0xE6u) + rd16(m, a4 + 0xE6u));   /* move.w $e6(a3),d0 ; add.w $e6(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* beq.b $256ce */
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    /* 0x025722 (no capture reaches it yet, not counted) */
    r->a[0] = 0x0061CC3Eu;                                         /* lea.l $61cc3e.l, a0 */
    d0w = rd16(m, a3 + 0xE6u);
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00025730u);
    if (sKk_02573A(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0061CC20u;
    d0w = rd16(m, a4 + 0xE6u);
    r->d[0] = set_word(r->d[0], d0w);
    return sKk_02573A(m, r);
}

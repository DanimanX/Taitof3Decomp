/* ROM 0x134B58: stage-intro task body. Arms its A5 block (+0x3626 state 0,
 * +0x3628 timer 0, +0x362A count 8, +0x362C tick -1, +0x36D6/+0x36D8 0),
 * calls the pad latch 0x134E00, then dispatches through the 8-byte records at
 * ROM 0x134D88 indexed by the word at A5+0x3626: slot A at +0, slot B at +4.
 * The capture ends at 0x134BB2 (the slot-B `jsr (a0)`), so this translation
 * covers the arming, the latch, the slot-A callback 0x134EC8 (which is what
 * the record for index 0 holds) and the slot-B pointer load.
 *
 *   134B58  six word stores
 *   134B7C  bsr 0x134E00              -> Ea_134E00 (already translated)
 *   134B80  move.w $3626(a5),-(a7) ; move.w (a7),d0
 *   134B86  tst.l 0x134D88[d0.w*8] ; beq ; movea.l ... ,a0 ; jsr (a0)
 *   134B9C  move.w (a7),d0 ; tst.l 0x134D8C[d0.w*8] ; movea.l ,a0
 *   134BB2  jsr (a0)                  <- exit PC
 */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper half, as the 68020 does. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x134ED0: one tick of the +0x3628 timer; true when it ran out. */
static int tick_3628(const f3mem_t *m, uint32_t a5)
{
    uint16_t t = rd16(m, a5 + 0x3628u);
    wr16(m, a5 + 0x3628u, (uint16_t)(t - 1u));
    return (int16_t)t <= 1;
}

/* 0x1356FE: copy the 9 intro list records from the stage table at 0x135744
 * (scale-4 pointer table, stage = (A5-0x6104) & 7) into A5+0x362E, 8 bytes
 * each. A record whose first long is negative is left as 0xFFFF. */
static void intro_lists(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    unsigned stage = rd16(m, a5 - 0x6104u) & 7u;
    uint32_t src = 0x135744u + stage * 4u;
    uint32_t a3 = rd32(m, src);
    uint32_t a4 = a5 + 0x362Eu;
    uint32_t d7 = 8u;

    r->d[0] = wset(r->d[0], (uint16_t)stage);      /* 0x1356FE move.w/andi.w */
    if (a3 == 0u)                                  /* 0x13570E beq.w */
        goto out;
    for (;;) {
        wr16(m, a4, 0xFFFFu);                      /* 0x135722 */
        if ((int32_t)rd32(m, a3) >= 0) {           /* 0x135726 tst.l ; bmi */
            for (unsigned w = 0; w < 8u; w += 2u)  /* 0x13572C..0x135736 */
                wr16(m, a4 + w, rd16(m, a3 + w));
            a3 += 8u;
        }
        a4 += 8u;                                  /* 0x13573A */
        if (d7 == 0u)                              /* 0x13573E dbra d7 */
            break;
        d7--;
    }
out:
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[7] = wset(r->d[7], 0xFFFFu);
}

/* 0x135858: the stage overlay records, only in the 1P attract/intro mode
 * (0x1FFFFE == 1): 0x3676 = 0x3C, 0x3678 = the table pointer, then 9 records
 * of 10 bytes zeroed from A5+0x367C. */
static void intro_overlays(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, 0x1FFFFEu) != 1u)                  /* 0x135858 cmpi.w ; bne */
        return;
    wr16(m, a5 + 0x3676u, 0x003Cu);                /* 0x135864 */
    wr32(m, a5 + 0x3678u, 0u);                     /* 0x13586A */
    unsigned stage = rd16(m, a5 - 0x6104u) & 7u;   /* 0x135872 */
    r->d[0] = wset(r->d[0], (uint16_t)stage);
    uint32_t src = rd32(m, 0x1358B6u + stage * 4u);
    if (src == 0u)                                 /* 0x135882 beq.w */
        return;
    wr32(m, a5 + 0x3678u, src);                    /* 0x135886 */
    uint32_t a4 = a5 + 0x367Cu;
    for (unsigned i = 0; i <= 8u; ++i, a4 += 0xAu) {  /* 0x135890 dbra d7 */
        wr16(m, a4, 0u);
        wr32(m, a4 + 2u, 0u);
        wr32(m, a4 + 6u, 0u);
    }
    r->a[4] = a4;
    r->d[7] = wset(r->d[7], 0xFFFFu);
}

/* 0x134F66: fold the intro position into the 0x36DC scroll key. */
static void update_scroll_key(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = rd32(m, a5 + 0x36E0u);
    uint32_t d2 = rd32(m, a5 + 0x36E4u);
    uint32_t d3 = d1, d4 = d2;

    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x134F72 swap */
    d2 = (d2 << 16) | (d2 >> 16);                  /* 0x134F74 swap */
    d1 = (d1 << 8) | (d1 >> 24);                   /* 0x134F76 rol.l #8 */
    d3 = (d3 << 8) | (d3 >> 24);                   /* 0x134F78 rol.l #8 */
    d3 ^= d4;                                      /* 0x134F7A eor.l d4,d3 */
    d2 ^= d3;                                      /* 0x134F7C */
    d1 ^= d2;                                      /* 0x134F7E */
    wr32(m, a5 + 0x36DCu, d1);                     /* 0x134F80 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[7] += 4u;                                 /* 0x134F84 rts */
}

/* 0x134EC8: the intro init state. Two list refreshes, then the +0x3628 timer;
 * when it runs out, re-arm the state machine (state 1, timer 2, the +0x36DA/
 * +0x36F8/+0x36FC/+0x3700/+0x3718/+0x371A clear) and load the stage pan from
 * the 8-byte-per-stage table at 0x134F86 (x, y, target x, target y as the high
 * words) plus the per-frame step ((target - start) >> 5). */
static void init_intro(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x134ECCu);                    /* 0x134EC8 bsr 0x1356FE */
    intro_lists(m, r);
    r->a[7] += 4u;                                 /* 0x135742 rts */
    push_long(m, r, 0x134ED0u);                    /* 0x134ECC bsr 0x135858 */
    intro_overlays(m, r);
    r->a[7] += 4u;                                 /* 0x1358B4 rts */

    if (!tick_3628(m, a5)) {                       /* 0x134ED0 ; bgt -> rts */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a5 + 0x3626u, 1u);                     /* 0x134ED8 */
    wr16(m, a5 + 0x3628u, 2u);                     /* 0x134EDE */
    wr16(m, a5 + 0x36DAu, 0u);                     /* 0x134EE4 */
    wr32(m, a5 + 0x36F8u, 0u);                     /* 0x134EEA */
    wr32(m, a5 + 0x36FCu, 0u);                     /* 0x134EEE */
    wr16(m, a5 + 0x3700u, 0u);                     /* 0x134EF2 */
    wr16(m, a5 + 0x3718u, 0u);                     /* 0x134EF6 */
    wr16(m, a5 + 0x371Au, 0u);                     /* 0x134EFA */

    unsigned stage = rd16(m, a5 - 0x6104u) & 7u;   /* 0x134EFE */
    r->d[0] = wset(r->d[0], (uint16_t)stage);
    uint32_t src = 0x134F86u + stage * 8u;         /* 0x134F06..0x134F1E */
    uint32_t x = (uint32_t)rd16(m, src) << 16;
    uint32_t y = (uint32_t)rd16(m, src + 2u) << 16;
    uint32_t tx = (uint32_t)rd16(m, src + 4u) << 16;
    uint32_t ty = (uint32_t)rd16(m, src + 6u) << 16;
    wr16(m, a5 - 0x7F02u, (uint16_t)(x >> 16));    /* 0x134F26 */
    wr16(m, a5 - 0x7EFEu, (uint16_t)(y >> 16));    /* 0x134F2A */

    r->d[1] = x;                                   /* 0x134F2E..0x134F3C */
    r->d[2] = y;
    r->d[3] = tx;
    r->d[4] = ty;
    wr32(m, a5 + 0x36E0u, x);                      /* 0x134F3E */
    wr32(m, a5 + 0x36E4u, y);                      /* 0x134F42 */
    wr32(m, a5 + 0x36F0u, tx);                     /* 0x134F46 */
    wr32(m, a5 + 0x36F4u, ty);                     /* 0x134F4A */
    wr32(m, a5 + 0x3706u, x);                      /* 0x134F4E */
    wr32(m, a5 + 0x370Au, y);                      /* 0x134F52 */
    wr32(m, a5 + 0x36E8u, (uint32_t)((int32_t)(tx - x) >> 5)); /* 0x134F5E */
    wr32(m, a5 + 0x36ECu, (uint32_t)((int32_t)(ty - y) >> 5)); /* 0x134F62 */
    update_scroll_key(m, r);                       /* 0x134F66 fallthrough */
}

int Ea_134B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t fn;

    /* 0x134B58..0x134B76 arming */
    wr16(m, a5 + 0x3626u, 0u);
    wr16(m, a5 + 0x3628u, 0u);
    wr16(m, a5 + 0x362Au, 8u);
    wr16(m, a5 + 0x362Cu, 0xFFFFu);
    wr16(m, a5 + 0x36D6u, 0u);
    wr16(m, a5 + 0x36D8u, 0u);

    /* 0x134B7C bsr.w $134e00 */
    push_long(m, r, 0x134B80u);
    if (Ea_134E00(m, r) < 0)
        return -1;

    /* 0x134B80 move.w $3626(a5),-(a7) ; 0x134B84 move.w (a7),d0 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], rd16(m, a5 + 0x3626u));
    idx = rd16(m, r->a[7]);
    r->d[0] = wset(r->d[0], idx);

    /* 0x134B86 tst.l 0x134D88+d0.w*8 ; beq ; 0x134B92 movea.l ; jsr (a0)
     * (slot A callback; index 0 holds 0x134EC8) */
    fn = rd32(m, 0x134D88u + ((uint32_t)idx << 3));
    if (fn != 0u) {
        r->a[0] = fn;
        push_long(m, r, 0x134B9Cu);
        init_intro(m, r);
    }

    /* 0x134B9C move.w (a7),d0 ; 0x134B9E tst.l 0x134D8C+d0.w*8 ;
     * 0x134BAA movea.l 0x134D8C+d0.w*8,a0 ; 0x134BB2 jsr (a0) = exit */
    r->d[0] = wset(r->d[0], rd16(m, r->a[7]));
    fn = rd32(m, 0x134D8Cu + ((uint32_t)idx << 3));
    if (fn != 0u)
        r->a[0] = fn;
    return 0;
}

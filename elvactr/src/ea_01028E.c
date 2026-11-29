/* ROM 0x01028E: dead-end tail dispatch of the boot RAM test. It is the return
 * point of the last test (0x10274 jumps to the word test with A6 = 0x1028E) and
 * only executes `jmp (a4)`: A4 holds the continuation, 0x1008A ("tests passed,
 * clear Work RAM and re-init") on the boot path, or one of the three test bodies
 * below when the dispatcher is entered with a test address. Whichever it is, the
 * routine never returns by itself; the target body ends with `jmp (a6)` and the
 * caller's rts pops the return address.
 *
 *   01028E  4ED4            jmp (a4)
 *   010290  7603            moveq #3,d3              <- byte test: one byte per
 *   010292  123C00FF        move.b #$ff,d1              group, 4 write/read-back
 *   010296  13FC0000 4A0000 move.b #$0,$4a0000 (watchdog kick)
 *   01029E  1081            move.b d1,(a0)
 *   0102A0  1410            move.b (a0),d2
 *   0102A2  B401            cmp.b d1,d2 ; beq 0x102B2
 *   0102A6  45FA0008        lea.l 0x102B0(pc),a2 ; jmp 0x10326 (error: bra .)
 *   0102B2  04010055        subi.b #$55,d1
 *   0102B6  51CBFFDE        dbra d3,0x10296
 *   0102BA  5288            addq.l #1,a0 ; 0102BC 5380 subq.l #1,d0 ; bne 0x10290
 *   0102C0  4ED6            jmp (a6)
 *   0102C2 .. same with .w at the same address, addq/subq #2, subi.w #$5555
 *   0102F4 .. same with .l, addq/subq #4, moveq #$ff (d1 = 0xFFFFFFFF),
 *              subi.l #$55555555
 *   010326  60FE            bra . (the error path spins forever, nothing to model)
 *
 * The tests only ever pass (the targets are RAM), so the captured path is the
 * loop: 4 patterns written and read back at each address, A0 advanced by the
 * element size, D0 counted down to zero. Every register the test touches is
 * written back; A1, A2, A4, A5, A6 and the upper bits of D1/D2/D3 are left
 * alone exactly as the ROM leaves them (only .b/.w touch the low half). */
#include "ea_auto.h"

/* 0x010290: byte-wide test body (4 patterns of 0xFF, 0xAA, 0x55, 0x00 at each
 * address, D0 bytes in total). Returns -1 if a read-back ever mismatches: that
 * path jumps to the 0x10326 `bra .` spin, i.e. it never returns. */
static int ea_010290_byte(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3;

    for (;;) {
        d3 = 3u;                                        /* 0x010290 moveq #3,d3 */
        d1 = (d1 & 0xFFFFFF00u) | 0x000000FFu;          /* 0x010292 move.b #$ff,d1 */
        for (;;) {
            wr8(m, 0x4A0000u, 0x00u);                   /* 0x010296 move.b #$0,$4a0000 */
            wr8(m, a0, d1 & 0xFFu);                     /* 0x01029E move.b d1,(a0) */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a0);        /* 0x0102A0 move.b (a0),d2 */
            if ((uint8_t)d2 != (uint8_t)d1) {            /* 0x0102A2 cmp.b d1,d2 */
                /* 0x0102A6 lea.l $102B0(pc),a2 ; 0x0102AA jmp $10326(pc) -> bra . */
                r->a[0] = a0; r->a[2] = 0x0102B0u;
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
                return -1;
            }
            d1 = (d1 & 0xFFFFFF00u) | ((d1 - 0x55u) & 0xFFu); /* 0x0102B2 subi.b #$55,d1 */
            d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu);  /* 0x0102B6 dbra d3 */
            if ((uint16_t)d3 != 0xFFFFu) continue;
            break;
        }
        a0 += 1u;                                       /* 0x0102BA addq.l #1,a0 */
        d0 -= 1u;                                       /* 0x0102BC subq.l #1,d0 */
        if (d0 != 0u) continue;                         /* 0x0102BE bne 0x10290 */
        break;
    }
    r->a[0] = a0;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    return 0;                                           /* 0x0102C0 jmp (a6) */
}

/* 0x0102C2: word-wide test body (D0 counts down by 2 per word). */
static int ea_0102C2_word(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3;

    for (;;) {
        d3 = 3u;                                        /* 0x0102C2 moveq #3,d3 */
        d1 = (d1 & 0xFFFF0000u) | 0x0000FFFFu;          /* 0x0102C4 move.w #$ffff,d1 */
        for (;;) {
            wr8(m, 0x4A0000u, 0x00u);                   /* 0x0102C8 move.b #$0,$4a0000 */
            wr16(m, a0, (uint16_t)d1);                  /* 0x0102D0 move.w d1,(a0) */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);       /* 0x0102D2 move.w (a0),d2 */
            if ((uint16_t)d2 != (uint16_t)d1) {          /* 0x0102D4 cmp.w d1,d2 */
                /* 0x0102D8 lea.l $102E2(pc),a2 ; 0x0102DC jmp $1032A(pc) -> bra . */
                r->a[0] = a0; r->a[2] = 0x0102E2u;
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
                return -1;
            }
            d1 = (d1 & 0xFFFF0000u) | ((d1 - 0x5555u) & 0xFFFFu); /* 0x0102E4 subi.w #$5555,d1 */
            d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu);     /* 0x0102E8 dbra d3 */
            if ((uint16_t)d3 != 0xFFFFu) continue;
            break;
        }
        a0 += 2u;                                       /* 0x0102EC addq.l #2,a0 */
        d0 -= 2u;                                       /* 0x0102EE subq.l #2,d0 */
        if (d0 != 0u) continue;                         /* 0x0102F0 bne 0x102C2 */
        break;
    }
    r->a[0] = a0;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    return 0;                                           /* 0x0102F2 jmp (a6) */
}

/* 0x0102F4: long-wide test body. moveq #$ff sign-extends, so D1 starts at
 * 0xFFFFFFFF for every group. */
static int ea_0102F4_long(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], d0 = r->d[0], d1, d2 = r->d[2], d3;

    for (;;) {
        d3 = 3u;                                        /* 0x0102F4 moveq #3,d3 */
        d1 = 0xFFFFFFFFu;                               /* 0x0102F6 moveq #$ff,d1 */
        for (;;) {
            wr8(m, 0x4A0000u, 0x00u);                   /* 0x0102F8 move.b #$0,$4a0000 */
            wr32(m, a0, d1);                            /* 0x010300 move.l d1,(a0) */
            d2 = rd32(m, a0);                           /* 0x010302 move.l (a0),d2 */
            if (d2 != d1) {                             /* 0x010304 cmp.l d1,d2 */
                /* 0x010308 lea.l $10312(pc),a2 ; 0x01030C jmp $1032E(pc) -> bra . */
                r->a[0] = a0; r->a[2] = 0x010312u;
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
                return -1;
            }
            d1 -= 0x55555555u;                          /* 0x010314 subi.l #$55555555,d1 */
            d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu); /* 0x01031A dbra d3 */
            if ((uint16_t)d3 != 0xFFFFu) continue;
            break;
        }
        a0 += 4u;                                       /* 0x01031E addq.l #4,a0 */
        d0 -= 4u;                                       /* 0x010320 subq.l #4,d0 */
        if (d0 != 0u) continue;                         /* 0x010322 bne 0x102F4 */
        break;
    }
    r->a[0] = a0;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    return 0;                                           /* 0x010324 jmp (a6) */
}

int Ea_01028E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->a[4]) {                                  /* 0x01028E jmp (a4) */
    case 0x010290u: rc = ea_010290_byte(m, r); break;
    case 0x0102C2u: rc = ea_0102C2_word(m, r); break;
    case 0x0102F4u: rc = ea_0102F4_long(m, r); break;
    default: return -1;                                 /* continuation not decompiled */
    }
    if (rc < 0) return -1;                              /* the body spun at 0x10326 */
    r->a[7] += 4u;                                      /* the body's jmp (a6) -> its rts */
    return 0;
}

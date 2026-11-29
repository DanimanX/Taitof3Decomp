/* ROM 0x171D24: the "SWITCH TEST" screen of the operator test mode (its
 * pointer sits in the test-menu table at 0x174D08, next to the string
 * "  SWITCH TEST"). The routine never returns: it saves D2-D7/A2-A4, loads the
 * screen's working registers, clears every playfield layer through 0x006D96 and
 * enters its state machine at 0x1725C6 with D5 = 0.
 *
 *   171D24  movem.l d2-d7/a2-a4,-(a7)
 *   171D28  A3 = 0x69F4 (the switch list), A4 = 0x61C000 (the text layer)
 *   171D34  D2 = 0x171CA0  D3 = 0x4000B8  D4 = 0x4000BC  D6 = 0x4000B4
 *           D7 = 0x4000C0   (the four player input shadows)
 *   171D52  jsr 0x006D96 (clear 0x610000/0x612000/0x614000/0x616000/0x61C000
 *           and the 0x62A000/0x62A200/0x62A400/0x62A600 rows, fill the
 *           0x624000/0x624400/0x624600 columns and 0x620000 rows)
 *   171D58  moveq #$0,d5
 *   171D5A  bra.w 0x1725C6 (the state machine; the capture's exit PC)
 *
 * Only the entry block is translated here. Everything from 0x1725C6 on is the
 * screen's frame loop (trap #5 yields, no rts anywhere in 0x171D24..0x1725DE),
 * which no single-call capture can observe; the captured pairs stop at the
 * 0x1725C6 tail jump. */
#include "ea_auto.h"

/* 0x006F3A: fill 0xE8 words of D0 at (A1)+, then skip 0x30 bytes. */
static void h_6f3a(const f3mem_t *m, uint16_t d0, uint32_t *a1)
{
    uint16_t d1 = 0x00E7u;

    do {
        wr16(m, *a1, d0);
        *a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);
    } while (d1 != 0xFFFFu);
    *a1 += 0x30u;
}

/* 0x006C0E: clear the 0x61C000 text layer (0x800 longs) and 5 A5 counters. */
static void h_6c0e(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x0061C000u, d1 = 0u;
    uint16_t d0 = 0x07FFu;

    do {                                           /* 0x006C1E move.l d1,(a0)+ ; dbra */
        wr32(m, a0, d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7EF2u, (uint16_t)d1);           /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, (uint16_t)d1);           /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, d1);                     /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, (uint16_t)d1);           /* 0x006C30 */
}

/* 0x006C66: clear the 0x610000 layer and the 0x62A000 row. */
static void h_6c66(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0;
    uint32_t d1 = 0u;
    uint16_t d0;

    a0 = 0x00610000u;                              /* 0x006C6A */
    d0 = 0x07FFu;
    do {
        wr32(m, a0, d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A000u;                              /* 0x006C7C */
    d0 = 0x00FFu;
    do {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F12u, (uint16_t)d1);           /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, (uint16_t)d1);
    wr16(m, a5 - 0x7EEAu, (uint16_t)d1);
    wr16(m, a5 - 0x7EE6u, (uint16_t)d1);
}

/* 0x006CA2: clear the 0x612000 layer and the 0x62A200 row. */
static void h_6ca2(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0;
    uint32_t d1 = 0u;
    uint16_t d0;

    a0 = 0x00612000u;                              /* 0x006CA6 */
    d0 = 0x07FFu;
    do {
        wr32(m, a0, d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A200u;                              /* 0x006CB8 */
    d0 = 0x00FFu;
    do {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F0Au, (uint16_t)d1);           /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, (uint16_t)d1);
    wr16(m, a5 - 0x7EE2u, (uint16_t)d1);
    wr16(m, a5 - 0x7EDEu, (uint16_t)d1);
}

/* 0x006CDE: clear 0x614000 + 0x62A400, then fill 0x628400 with 0x80 and
 * 0x624400 with 0. */
static void h_6cde(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0, a1;
    uint32_t d1 = 0u;
    uint16_t d0, d2 = 0u;

    a0 = 0x00614000u;                              /* 0x006CE2 */
    d0 = 0x07FFu;
    do {
        wr32(m, a0, d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A400u;                              /* 0x006CF4 */
    d0 = 0x00FFu;
    do {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x00628400u;                              /* 0x006D04 */
    a1 = 0x00624400u;                              /* 0x006D0A */
    d0 = 0x00FFu;
    d1 = 0x0080u;
    do {
        wr16(m, a0, (uint16_t)d1);                 /* 0x006D1C */
        a0 += 2u;
        wr16(m, a1, d2);                           /* 0x006D1E */
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F02u, d2);                     /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, d2);
    wr16(m, a5 - 0x7EDAu, d2);
    wr16(m, a5 - 0x7ED6u, d2);
}

/* 0x006D3A: the same for 0x616000 + 0x62A600 and 0x628600 / 0x624600. */
static void h_6d3a(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0, a1;
    uint32_t d1 = 0u;
    uint16_t d0, d2 = 0u;

    a0 = 0x00616000u;                              /* 0x006D3E */
    d0 = 0x07FFu;
    do {
        wr32(m, a0, d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A600u;                              /* 0x006D50 */
    d0 = 0x00FFu;
    do {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x00628600u;                              /* 0x006D60 */
    a1 = 0x00624600u;                              /* 0x006D66 */
    d0 = 0x00FFu;
    d1 = 0x0080u;
    do {
        wr16(m, a0, (uint16_t)d1);                 /* 0x006D78 */
        a0 += 2u;
        wr16(m, a1, d2);                           /* 0x006D7A */
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7EFAu, d2);                     /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, d2);
    wr16(m, a5 - 0x7ED2u, d2);
    wr16(m, a5 - 0x7ECEu, d2);
}

/* 0x006EAE: fill the eight 0x624000 column bands from the 0x006F4A table,
 * then the eight 0x620000 row groups, then set the 0x626000 scroller word. */
static void h_6eae(const f3mem_t *m, uint32_t a5, uint32_t d2in, uint32_t *d2out)
{
    uint32_t a0 = 0x00006F4Au, a1;
    uint32_t d0;
    uint32_t d2 = d2in;
    uint16_t d3;

    a1 = 0x00624000u;                              /* 0x006EB6 */
    d3 = 7u;                                       /* 0x006EBC moveq #$7,d3 */
    d0 = 0u;                                       /* 0x006EBE moveq #$0,d0 */
    if (rd8(m, a5 - 0x7EC2u) == 0u)                /* 0x006EC0 tst.b ; bne */
        d0 = 0x00000030u;                          /* 0x006EC6 moveq #$30,d0 */
    a1 += d0;                                      /* 0x006EC8 adda.l d0,a1 */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);           /* 0x006ECA move.w d0,-$7ec0(a5) */
    do {                                           /* 0x006ECE..0x006EE2, dbra d3 */
        unsigned k;

        for (k = 0; k < 4u; k++) {                 /* 4x move.w (a0)+,d0 ; bsr 0x6f3a */
            d0 = rd16(m, a0);
            a0 += 2u;
            h_6f3a(m, (uint16_t)d0, &a1);
        }
        a1 += 0x800u;                              /* 0x006EDE lea.l $800(a1),a1 */
        d3 = (uint16_t)(d3 - 1u);
    } while (d3 != 0xFFFFu);

    a1 = 0x00620000u;                              /* 0x006EE6 */
    d3 = 7u;                                       /* 0x006EEC */
    d0 = 0x00624000u;                              /* 0x006EEE move.l #$624000,d0 */
    d0 >>= 8;                                      /* 0x006EF4 lsr.l #$8 */
    d0 >>= 4;                                      /* 0x006EF6 lsr.l #$4 */
    d0 <<= 8;                                      /* 0x006EF8 lsl.l #$8 */
    d0 <<= 2;                                      /* 0x006EFA lsl.l #$2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x000Fu); /* 0x006EFC addi.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x7FFFu); /* 0x006F00 andi.w */
    do {
        uint16_t d1 = 0x00FFu;                     /* 0x006F04 move.w #$ff,d1 */

        do {                                       /* 0x006F08 move.w d0,(a1)+ ; dbra */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            d1 = (uint16_t)(d1 - 1u);
        } while (d1 != 0xFFFFu);
        d2 = (d2 >> 4) | (d2 << 28);               /* 0x006F0E ror.l #$4,d2 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0400u); /* 0x006F10 addi.w */
        d3 = (uint16_t)(d3 - 1u);
    } while (d3 != 0xFFFFu);

    if (rd16(m, a5 - 0x7EC2u) != 0u)               /* 0x006F18 tst.w ; bne $6f2c */
        wr16(m, 0x006261FEu, 0x0800u);             /* 0x006F2C */
    else
        wr16(m, 0x00626000u, 0x0800u);             /* 0x006F20 */
    *d2out = d2;
}

/* 0x006D96: the six layer clears. */
static void h_6d96(const f3mem_t *m, uint32_t a5, uint32_t d2, uint32_t *d2out)
{
    h_6c0e(m, a5);                                 /* 0x006D96 jsr $6c0e.w */
    h_6c66(m, a5);                                 /* 0x006D9A jsr $6c66.w */
    h_6ca2(m, a5);                                 /* 0x006D9E jsr $6ca2.w */
    h_6cde(m, a5);                                 /* 0x006DA2 jsr $6cde.w */
    h_6d3a(m, a5);                                 /* 0x006DA6 jsr $6d3a.w */
    h_6eae(m, a5, d2, d2out);                      /* 0x006DAA jsr $6eae.w */
}

int Ea_171D24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2];

    /* 0x171D24 movem.l d2-d7/a2-a4,-(a7) (9 longs, stored in reverse) */
    r->a[7] = sp0 - 36u;
    wr32(m, sp0 - 36u, r->a[4]);
    wr32(m, sp0 - 32u, r->a[3]);
    wr32(m, sp0 - 28u, r->a[2]);
    wr32(m, sp0 - 24u, r->d[7]);
    wr32(m, sp0 - 20u, r->d[6]);
    wr32(m, sp0 - 16u, r->d[5]);
    wr32(m, sp0 - 12u, r->d[4]);
    wr32(m, sp0 - 8u, r->d[3]);
    wr32(m, sp0 - 4u, r->d[2]);

    r->a[3] = 0x000069F4u;                         /* 0x171D28 movea.l */
    r->a[4] = 0x0061C000u;                         /* 0x171D2E movea.l */
    d2 = 0x00171CA0u;                              /* 0x171D34 move.l */
    r->d[3] = 0x004000B8u;                         /* 0x171D3A */
    r->d[4] = 0x004000BCu;                         /* 0x171D40 */
    r->d[6] = 0x004000B4u;                         /* 0x171D46 */
    r->d[7] = 0x004000C0u;                         /* 0x171D4C */

    h_6d96(m, a5, d2, &d2);                        /* 0x171D52 jsr $6d96.l */

    r->d[2] = d2;
    r->d[5] = 0u;                                  /* 0x171D58 moveq #$0,d5 */
    r->pc = 0x001725C6u;                           /* 0x171D5A bra.w $1725c6 */
    return 0;
}

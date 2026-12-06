/* ROM 0x0CC660: initialize boss phase-2 / phase-1 state: reset GFX HP bar
 * state (0x0D1768), compute phase HP thresholds from round A5+0x00F6 (0x0CD5FE),
 * clear boss timers/flags, set initial facing/angle from bit 1 of (A6), and
 * snapshot player life bytes A5+0x0272 into A5+0x6EEA.
 * Stack fix: 0x0CD5FE writes its movem.l d0-d1 save below a7. */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss HP bar GFX state. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                          /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                          /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                          /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);                /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                          /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                          /* 0x0D1782 */
    r->a[7] += 4u;                                     /* 0x0D1786 rts */
}

/* ROM 0x0CD5FE: load boss HP thresholds A5+0x6EEE/0x6EF2/0x6EF0 from round table 0x0CD626. */
static void h_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr32(m, sp - 8u, r->d[0]);                         /* 0x0CD5FE movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
    uint16_t d0 = rd16(m, a5 + 0x00F6u);               /* 0x0CD604 */
    uint16_t d1 = rd16(m, 0x000CD626u + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x0CD608 */

    wr16(m, a5 + 0x6EEEu, d1);                         /* 0x0CD610 */
    d1 >>= 1;                                          /* 0x0CD614 */
    wr16(m, a5 + 0x6EF2u, d1);                         /* 0x0CD616 */
    d1 >>= 1;                                          /* 0x0CD61A */
    wr16(m, a5 + 0x6EF0u, d1);                         /* 0x0CD61C */
    r->a[7] = sp + 4u;                                 /* 0x0CD624 movem.l (a7)+ ; rts */
}

int Bb_0CC660(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000CC666u);                      /* 0x0CC660 jsr 0x0D1768 */
    h_0D1768(m, r);
    push_long(m, r, 0x000CC66Au);                      /* 0x0CC666 bsr.w 0x0CD5FE */
    h_0CD5FE(m, r);

    wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6EEEu));      /* 0x0CC66A */
    wr8(m, a5 + 0x6F1Au, 0u);                          /* 0x0CC670 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u)); /* 0x0CC676 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));  /* 0x0CC67C */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u));  /* 0x0CC682 */
    wr8(m, a5 + 0x6EE1u, 0u);                          /* 0x0CC688 */
    wr16(m, a5 + 0x6EE2u, 0u);                         /* 0x0CC68C */
    wr16(m, a5 + 0x6EE4u, 0u);                         /* 0x0CC690 */
    wr16(m, a5 + 0x6EE8u, 0u);                         /* 0x0CC694 */
    wr8(m, a5 + 0x6EF6u, 0u);                          /* 0x0CC698 */
    wr16(m, a5 + 0x6EE6u, 0u);                         /* 0x0CC69C */
    wr16(m, a6 + 0x60u, 0u);                           /* 0x0CC6A0 */
    wr8(m, a6 + 0x62u, 0u);                            /* 0x0CC6A4 */
    wr8(m, a6 + 0x63u, 0u);                            /* 0x0CC6A8 */
    wr16(m, a6 + 0x64u, 0u);                           /* 0x0CC6AC */
    wr16(m, a6 + 0x66u, 0u);                           /* 0x0CC6B0 */
    wr32(m, a6 + 0x68u, 0u);                           /* 0x0CC6B4 */
    wr32(m, a6 + 0x6Cu, 0u);                           /* 0x0CC6B8 */
    wr8(m, a6 + 0x70u, 0u);                            /* 0x0CC6BC */
    wr8(m, a6 + 0x71u, 0u);                            /* 0x0CC6C0 */
    wr8(m, a6 + 0x72u, 0u);                            /* 0x0CC6C4 */
    wr8(m, a6 + 0x73u, 0u);                            /* 0x0CC6C8 */
    wr8(m, a6 + 0x76u, 0u);                            /* 0x0CC6CC */
    wr8(m, a6 + 0x77u, 0u);                            /* 0x0CC6D0 */
    wr8(m, a6 + 0x74u, 0u);                            /* 0x0CC6D4 */
    wr8(m, a5 + 0x01FBu, 1u);                          /* 0x0CC6D8 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                         /* 0x0CC6DE */
    if (rd8(m, a6) & 0x02u) {                          /* 0x0CC6E4 */
        wr8(m, a6 + 0x62u, 0x80u);                     /* 0x0CC6EA */
        wr8(m, a6 + 0x71u, 0u);                        /* 0x0CC6F0 */
    } else {
        wr8(m, a6 + 0x62u, 0u);                        /* 0x0CC6F6 */
        wr8(m, a6 + 0x71u, 1u);                        /* 0x0CC6FC */
    }
    wr8(m, a6 + 0x63u, 0u);                            /* 0x0CC702 */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EEEu));        /* 0x0CC706 */
    wr16(m, a6 + 0x78u, 0x0140u);                      /* 0x0CC70C */
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));          /* 0x0CC712 */
    wr8(m, a6 + 0x70u, 0u);                            /* 0x0CC718 */
    wr8(m, a6 + 0x72u, 0u);                            /* 0x0CC71C */
    wr16(m, a5 + 0x6EE2u, (uint16_t)(rd16(m, a6 + 0x60u) - 3u)); /* 0x0CC720-0x0CC726 */
    wr32(m, a5 + 0x6EEAu, rd32(m, a5 + 0x0272u));      /* 0x0CC72A */
    r->a[7] += 4u;                                     /* 0x0CC730 rts */
    return 0;
}

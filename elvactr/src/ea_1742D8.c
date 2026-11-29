/* ROM 0x1742D8: test-mode main menu, one pass. It clears every tile plane
 * through 0x006D96, primes the sound queue, then counts the filled entries of
 * the 36-byte-per-entry menu table at 0x174CE4 and starts the input/redraw
 * loop. The capture is taken with F3_INJECT_ABORT and ends at 0x17431A, the
 * 0x00150C task yield, so this file covers 0x1742D8..0x174318:
 *
 *   1742D8  movem.l d2-d6/a2-a4,-(a7)
 *   1742DC  a2=0x61c000 ; a3=0x69f4 ; a4=0x174538 ; d5=0x174ce4 ; d6=0x4000b9
 *   1742FA  d3=0 ; 0x1742FC jsr 0x6d96 ; d4=0 ; d2=d4
 *   17430A  for (;;) { if (*(long*)(0x174ce4 + d4*36) == 0) break; d4++; }
 *   17431A  jsr 0x150c (task yield)                  <- exit PC
 *
 * The 0x150C yield never returns to this stack, so the segment is cut there.
 */
#include "ea_auto.h"

static void h_006D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2, d3;
    int i;
    /* Each of 0x6C0E/0x6C66/0x6CA2/0x6CDE/0x6D3A/0x6EAE brackets its work
     * with movem.l, so the chain preserves D0-D3 and A0-A3. */
    uint32_t sv_d[4] = { r->d[0], r->d[1], r->d[2], r->d[3] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[3] };

    a0 = 0x0061C000u;                                 /* 0x006C0E */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    wr16(m, a5 - 0x7EF2u, 0u);
    wr16(m, a5 - 0x7EEEu, 0u);
    wr32(m, a5 - 0x7ECAu, 0u);
    wr16(m, a5 - 0x7EC6u, 0u);

    a0 = 0x00610000u;                                 /* 0x006C66 */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A000u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F12u, 0u);
    wr16(m, a5 - 0x7F0Eu, 0u);
    wr16(m, a5 - 0x7EEAu, 0u);
    wr16(m, a5 - 0x7EE6u, 0u);

    a0 = 0x00612000u;                                 /* 0x006CA2 */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A200u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F0Au, 0u);
    wr16(m, a5 - 0x7F06u, 0u);
    wr16(m, a5 - 0x7EE2u, 0u);
    wr16(m, a5 - 0x7EDEu, 0u);

    a0 = 0x00614000u;                                 /* 0x006CDE */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A400u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628400u;
    a1 = 0x00624400u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, 0u);
    wr16(m, a5 - 0x7EFEu, 0u);
    wr16(m, a5 - 0x7EDAu, 0u);
    wr16(m, a5 - 0x7ED6u, 0u);

    a0 = 0x00616000u;                                 /* 0x006D3A */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A600u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628600u;
    a1 = 0x00624600u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, 0u);
    wr16(m, a5 - 0x7EF6u, 0u);
    wr16(m, a5 - 0x7ED2u, 0u);
    wr16(m, a5 - 0x7ECEu, 0u);

    /* 0x006EAE: the 0x624000 strip and the 0x620000 column tags. */
    a0 = 0x00006F4Au;
    a1 = 0x00624000u;
    d3 = 7u;
    d0 = 0u;
    if (rd8(m, a5 - 0x7EC2u) == 0)
        d0 = 0x30u;
    a1 += d0;
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);
    for (;;) {
        int k;
        for (k = 0; k < 4; k++) {
            uint16_t w;
            uint16_t d1v = 0x00E7u;
            d0 = set_word(r->d[0], rd16(m, a0));
            a0 += 2u;
            w = (uint16_t)d0;
            for (;;) {                                /* 0x006F3E */
                wr16(m, a1, w);
                a1 += 2u;
                d1v = (uint16_t)(d1v - 1u);
                if ((uint16_t)d1v == 0xFFFFu)
                    break;
            }
            a1 += 0x30u;                              /* 0x006F44 */
            r->d[1] = set_word(r->d[1], d1v);
        }
        a1 += 0x800u;                                 /* 0x006EDE */
        d3 = (uint16_t)(d3 - 1u);
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    a1 = 0x00620000u;                                 /* 0x006EE6 */
    d3 = 7u;
    d0 = 0x00624000u;
    d0 >>= 8;
    d0 >>= 4;
    d0 <<= 8;
    d0 <<= 2;
    d0 = set_word(d0, (uint16_t)(d0 + 0x000Fu));
    d0 = set_word(d0, (uint16_t)(d0 & 0x7FFFu));
    for (;;) {
        d1 = 0x00FFu;
        for (;;) {
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            d1 = (uint16_t)(d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
        d2 = (uint32_t)((d0 >> 4) | (d0 << 28));      /* 0x006F0E ror.l #4,d2 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x0400u));
        d3 = (uint16_t)(d3 - 1u);
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x00626000u, 0x0800u);
    else
        wr16(m, 0x006261FEu, 0x0800u);
    (void)d0; (void)d1; (void)d2; (void)a0; (void)a1;
    for (i = 0; i < 4; i++) {
        r->d[i] = sv_d[i];
        r->a[i] = sv_a[i];
    }
    r->a[7] += 4u;                                    /* 0x006DAE rts */
}

int Ea_1742D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d4;

    /* 0x1742D8 movem.l d2-d6/a2-a4,-(a7) : D2..D6 then A2..A4 */
    r->a[7] = sp0 - 32u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    r->a[2] = 0x0061C000u;                       /* 0x1742DC movea.l #$61c000,a2 */
    r->a[3] = 0x000069F4u;                       /* 0x1742E2 movea.l #$69f4,a3 */
    r->a[4] = 0x00174538u;                       /* 0x1742E8 movea.l #$174538,a4 */
    r->d[5] = 0x00174CE4u;                       /* 0x1742EE move.l #$174ce4,d5 */
    r->d[6] = 0x004000B9u;                       /* 0x1742F4 move.l #$4000b9,d6 */
    r->d[3] = 0u;                                /* 0x1742FA moveq #0,d3 */

    push_long(m, r, 0x174302u);                  /* 0x1742FC jsr $6d96 */
    h_006D96(m, r);
    r->a[0] = 0x00174CE4u;                       /* 0x17430A movea.l d5,a0 */

    r->d[4] = 0u;                                /* 0x174302 moveq #0,d4 */
    r->d[2] = r->d[4];                           /* 0x174304 move.l d4,d2 */
    for (;;) {
        d4 = r->d[4];
        r->d[0] = d4 * 36u;                      /* 0x17430C..0x174310 */
        if (rd32(m, 0x00174CE4u + d4 * 36u) == 0u)  /* 0x174314 tst.l (a0,d0.l) */
            break;                               /* 0x174318 bne -> d4++ */
        r->d[4] = d4 + 1u;                       /* 0x174308 addq.l #1,d4 */
    }

    /* 0x17431A jsr $150c is the task yield: the exit PC of this capture. */
    return 0;
}

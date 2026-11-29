/* ROM 0x006EAE: rebuilds the two text/tile planes: fills 8 rows of 4 blocks in
 * 0x624000.. (or +0x30 when A5-0x7EC2 is set) from the ROM word table at
 * 0x6F4A, and 8 x 256 words at 0x620000 with the plane's base word; then arms
 * the plane's line-0 scroll word at 0x626000 / 0x6261FE.
 *
 *   006EAE  movem.l {D0-D3 A0-A3},-(SP)
 *   006EB2  A0 = 0x6F4A (PC-relative table) ; A1 = 0x624000 ; D3 = 7
 *   006EBE  D0 = A5-0x7EC2 ? 0 : 0x30 ; A1 += D0 ; A5-0x7EC0 = D0
 *   006ECE  x8: four words from (A0)+ each written 0xE8 times at (A1)+,
 *           +0x30 between blocks (0x6F3A) ; A1 += 0x800 ; dbra D3
 *   006EE6  A1 = 0x620000 ; D3 = 7
 *   006EEE  D0 = ((0x624000 >> 12) << 10) ; +0xF ; &0x7FFF
 *   006F04  x8: D1 = 0xFF, 0x100 words D0 at (A1)+ ; ror.l #4,D2 ;
 *           D0 += 0x400 (word) ; dbra D3
 *   006F18  A5-0x7EC2 ? 0x800 -> 0x6261FE : 0x626000 (word)
 *   006F34  movem.l (SP)+ ; rts
 *
 * All eight registers are restored; only gfx RAM and A5-0x7EC0 change. */
#include "ea_auto.h"

/* 0x006F3A: d0 written 0xE8 times at (A1)+, then A1 skips 0x30 bytes. */
static void ea_6f3a(const f3mem_t *m, uint32_t *a1, uint16_t d0)
{
    int i;

    for (i = 0; i < 0xE8; i++) {                   /* 0x006F3E..0x006F40 */
        wr16(m, *a1, d0);
        *a1 += 2u;
    }
    *a1 += 0x30u;                                  /* 0x006F44 lea 0x30(A1),A1 */
}

int Ea_006EAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0;
    int i, k;

    r->a[7] = sp - 32u;                            /* 0x006EAE movem.l */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);

    a0 = 0x0006F4Au;                               /* 0x006EB2 */
    a1 = 0x00624000u;                              /* 0x006EB6 */
    d0 = rd8(m, a5 - 0x7EC2u) ? 0u : 0x30u;        /* 0x006EBE..0x006EC6 */
    a1 += d0;                                      /* 0x006EC8 adda.l */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);           /* 0x006ECA */

    for (i = 0; i < 8; i++) {                      /* 0x006ECE..0x006EE2 */
        for (k = 0; k < 4; k++) {
            d0 = rd16(m, a0);                      /* 0x006ECE..0x006EDC */
            a0 += 2u;
            ea_6f3a(m, &a1, (uint16_t)d0);
        }
        a1 += 0x800u;                              /* 0x006EDE lea 0x800(A1),A1 */
    }

    a1 = 0x00620000u;                              /* 0x006EE6 */
    d0 = 0x00624000u;                              /* 0x006EEE..0x006EFA */
    d0 >>= 8;
    d0 >>= 4;
    d0 <<= 8;
    d0 <<= 2;
    d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) + 0xFu) & 0xFFFFu); /* 0x006EFC */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x7FFFu);          /* 0x006F00 */

    for (i = 0; i < 8; i++) {                      /* 0x006F04..0x006F14 */
        for (k = 0; k < 0x100; k++) {              /* 0x006F08..0x006F0A */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
        }
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x006F0E ror.l #4,D2 */
        d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) + 0x400u) & 0xFFFFu);
    }

    if (rd16(m, a5 - 0x7EC2u) != 0)                 /* 0x006F18..0x006F2C */
        wr16(m, 0x006261FEu, 0x0800u);
    else
        wr16(m, 0x00626000u, 0x0800u);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x006F34 movem.l (SP)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x000380: initialize tilemap/video registers at 0x600000 and 0x60B710 based on bit 0 of A5-0x7EFA. */
#include "kk_auto.h"

int Kk_000380(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600000u;                                     /* 0x000380 lea.l $600000.l,a0 */
    uint8_t b;
    uint16_t d0w;

    wr16(m, a0 + 0x26u, 0x8000u);                                  /* 0x000386 move.w #$8000,$26(a0) */
    b = rd8(m, a5 - 0x7EFAu);                                      /* 0x00038C move.b -$7efa(a5),d0 */
    wr16(m, a0 + 0x14u, 0x5000u);                                  /* 0x000390 move.w #$5000,$14(a0) */
    d0w = (uint16_t)b & 0x0001u;                                   /* 0x000396 andi.w #$1,d0 */

    if (d0w == 0u) {                                               /* 0x00039A bne.b $3aa */
        wr16(m, a0 + 4u, 0xA02Eu);                                 /* 0x00039C move.w #$a02e,$4(a0) */
        wr16(m, a0 + 6u, 0x000Fu);                                 /* 0x0003A2 move.w #$f,$6(a0) */
    } else {                                                       /* 0x0003A8 bra.b $3b6 */
        wr16(m, a0 + 4u, 0xA092u);                                 /* 0x0003AA move.w #$a092,$4(a0) */
        wr16(m, a0 + 6u, 0x0FF1u);                                 /* 0x0003B0 move.w #$ff1,$6(a0) */
    }

    d0w = (uint16_t)((d0w >> 3) | (d0w << 13));                    /* 0x0003B6 ror.w #$3,d0 */
    d0w |= 0x0100u;                                                /* 0x0003B8 ori.w #$100,d0 */
    wr16(m, a0 + 0x2Au, d0w);                                      /* 0x0003BC move.w d0,$2a(a0) */

    a0 = 0x0060B710u;                                              /* 0x0003C0 lea.l $60b710.l,a0 */
    wr16(m, a0 + 6u, 0x8000u);                                     /* 0x0003C6 move.w #$8000,$6(a0) */
    wr16(m, a0 + 0x0Au, d0w);                                      /* 0x0003CC move.w d0,$a(a0) */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0003D0 rts */
    return 0;
}

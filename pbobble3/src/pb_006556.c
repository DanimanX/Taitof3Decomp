/* ROM 0x006556: draw hex-editor grid labels and 0..F column headers into tilemap VRAM 0x61C000. */
#include "pb_auto.h"

int Pb_006556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t d1w, d2w, d3w, d0w;
    uint32_t addr, a0, base_a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x006556 movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d3w = d2w;                                      /* 0x00655A move.w d2, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->a[7] -= 8u;                                  /* 0x00655C movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 8u);                            /* 0x006560 move.w #$8, -(a7) */
    d2w <<= 7;                                      /* 0x006564 lsl.w #$7, d2 */
    d1w = (uint16_t)((d1w << 1) + d2w);             /* 0x006566..0x006568 add.w d1, d1 ; add.w d2, d1 */
    addr = (uint32_t)((int32_t)(int16_t)d1w) + 0x0061C000u; /* 0x00656A..0x00656C ext.l d1 ; addi.l #$61c000, d1 */
    r->d[1] = addr;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, addr);                          /* 0x006572 move.l d1, -(a7) */
    push_long(m, r, 0x00006618u);                   /* 0x006574 move.l #$6618, -(a7) */
    push_long(m, r, 0x00006580u);                   /* 0x00657A jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x006580 lea.l $a(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x006584 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 3u);     /* 0x006588 addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], d2w);

    r->a[7] -= 8u;                                  /* 0x00658A movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 8u);                            /* 0x00658E move.w #$8, -(a7) */
    d2w <<= 7;                                      /* 0x006592 lsl.w #$7, d2 */
    d1w = (uint16_t)((d1w << 1) + d2w);             /* 0x006594..0x006596 */
    addr = (uint32_t)((int32_t)(int16_t)d1w) + 0x0061C000u; /* 0x006598..0x00659A */
    r->d[1] = addr;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, addr);                          /* 0x0065A0 move.l d1, -(a7) */
    push_long(m, r, 0x00006618u);                   /* 0x0065A2 move.l #$6618, -(a7) */
    push_long(m, r, 0x000065AEu);                   /* 0x0065A8 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x0065AE lea.l $a(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0065B2 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d3w <<= 7;                                      /* 0x0065BC lsl.w #$7, d3 */
    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d3w; /* 0x0065B6..0x0065BE */
    a0 += (uint32_t)(int32_t)(int16_t)d1w * 2u + 0x80u; /* 0x0065C0 lea.l $80(a0, d1.w*2), a0 */
    base_a0 = a0;                                   /* 0x0065C6 move.l a0, d3 */

    d1w = 0x7A0Cu;                                  /* 0x0065C8..0x0065D0 move.w #$3d,d1; lsl #8; lsl #1; move.b #$c,d1 */
    for (d0w = 0x000Fu; d0w != 0xFFFFu; d0w--) {    /* 0x0065D4..0x0065EC */
        wr16(m, a0, d1w);
        a0 += 2u;
        d1w = (d1w & 0xFF00u) | (uint8_t)((d1w & 0xFFu) + 1u);
        if ((int8_t)(d1w & 0xFFu) > 0x1A) {
            d1w = (uint16_t)(((d1w & 0xFF00u) | 0x000Cu) + 0x0200u);
        }
    }

    a0 = base_a0 + 0x180u;                          /* 0x0065F0..0x0065F2 */
    for (d0w = 0x000Fu; d0w != 0xFFFFu; d0w--) {    /* 0x0065F6..0x00660E */
        wr16(m, a0, d1w);
        a0 += 2u;
        d1w = (d1w & 0xFF00u) | (uint8_t)((d1w & 0xFFu) + 1u);
        if ((int8_t)(d1w & 0xFFu) > 0x1A) {
            d1w = (uint16_t)(((d1w & 0xFF00u) | 0x000Cu) + 0x0200u);
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x006612 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x006616 rts */
    return 0;
}

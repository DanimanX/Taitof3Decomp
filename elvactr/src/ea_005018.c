/* ROM 0x005018: copy two 12-bit fields from the work words A5+0x1CD6 and
 * A5+0x1CDA into the pair of 16-bit GFX registers at 0x600024/0x600026 and
 * their mirror 0x608024/0x608026, leaving each word's top nibble intact. */
#include "ea_auto.h"

/* BFINS Dn,<ea>{offset:width} into memory: bit 0 is the MSB of byte ea; the
 * field's own MSB (source bit width-1) lands on the first field bit. */
static void bfins_mem(const f3mem_t *m, uint32_t ea, uint32_t src,
                      unsigned offset, unsigned width)
{
    unsigned j;

    for (j = 0; j < width; ++j) {
        unsigned bitpos = offset + j;
        uint32_t addr = ea + (bitpos >> 3);
        unsigned b = bitpos & 7u;                  /* 0 = MSB */
        uint8_t mask = (uint8_t)(0x80u >> b);
        unsigned srcbit = width - 1u - j;
        uint8_t cur = rd8(m, addr);

        if ((src >> srcbit) & 1u)
            cur |= mask;
        else
            cur &= (uint8_t)~mask;
        wr8(m, addr, cur);
    }
}

int Ea_005018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600020u;                     /* 0x005018 lea.l $600020,a0 */
    uint32_t d0 = r->d[0];

    d0 = set_word(d0, rd16(m, a5 + 0x1CD6u));      /* 0x00501E move.w $1cd6(a5),d0 */
    bfins_mem(m, a0 + 0x0004u, d0, 4, 12);         /* 0x005022 bfins d0,$4(a0){4:12} */
    bfins_mem(m, a0 + 0x8004u, d0, 4, 12);         /* 0x005028 bfins d0,$8004(a0){4:12} */

    d0 = set_word(d0, rd16(m, a5 + 0x1CDAu));      /* 0x005032 move.w $1cda(a5),d0 */
    bfins_mem(m, a0 + 0x0006u, d0, 4, 12);         /* 0x005036 bfins d0,$6(a0){4:12} */
    bfins_mem(m, a0 + 0x8006u, d0, 4, 12);         /* 0x00503C bfins d0,$8006(a0){4:12} */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x005046 rts */
    return 0;
}

/* ROM 0x16BE04: when the object at A4 has travelled at least 8 pixels from its
 * facing edge (A4+0x46 vs A4+0xC0 or A4+0xC2, chosen by the direction word
 * A4+0xAC), clear status bit {4} of the flag word A4+0x5E and the long at
 * A4+0xC8, then run 0x16AFFA to drop the {11} pending bit and its counter. */
#include "ea_auto.h"

/* BFTST/BFCLR on memory: bit 0 is the MSB of the byte at ea; fields may span
 * bytes. offset/width come from the bit-field descriptor as 6-bit halves. */
static uint32_t bfget_mem(const f3mem_t *m, uint32_t ea, unsigned offset,
                          unsigned width)
{
    uint32_t v = 0;
    unsigned j;

    for (j = 0; j < width; ++j) {
        unsigned bitpos = offset + j;
        uint8_t cur = rd8(m, ea + (bitpos >> 3));
        uint8_t mask = (uint8_t)(0x80u >> (bitpos & 7u));

        v = (v << 1) | ((cur & mask) ? 1u : 0u);
    }
    return v;
}

static void bfclr_mem(const f3mem_t *m, uint32_t ea, unsigned offset,
                      unsigned width)
{
    unsigned j;

    for (j = 0; j < width; ++j) {
        unsigned bitpos = offset + j;
        uint32_t addr = ea + (bitpos >> 3);
        uint8_t mask = (uint8_t)(0x80u >> (bitpos & 7u));

        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~mask));
    }
}

/* 0x16AFFA: if the {11} pending bit is set, clear it and bump the counter. */
static void h_16AFFA(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint16_t c;

    if (bfget_mem(m, a4 + 0x005Eu, 11, 1) != 0u) { /* 0x16AFFA bftst/beq */
        bfclr_mem(m, a4 + 0x005Eu, 11, 1);         /* 0x16B002 bfclr */
        c = rd16(m, a5 + 0x4E02u);                 /* 0x16B008 subq.w */
        wr16(m, a5 + 0x4E02u, (uint16_t)(c - 1u));
    }
    r->a[7] += 4u;                                 /* 0x16B00C rts */
}

int Ea_16BE04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    int16_t diff;

    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x16BE04 tst.w/beq */
        d0 = set_word(d0, rd16(m, a4 + 0x0046u));  /* 0x16BE0A move.w $46(a4),d0 */
        diff = (int16_t)(uint16_t)d0
             - (int16_t)rd16(m, a4 + 0x00C0u);     /* 0x16BE0E sub.w $c0(a4),d0 */
    } else {
        d0 = set_word(d0, rd16(m, a4 + 0x00C2u));  /* 0x16BE14 move.w $c2(a4),d0 */
        diff = (int16_t)(uint16_t)d0
             - (int16_t)rd16(m, a4 + 0x0046u);     /* 0x16BE18 sub.w $46(a4),d0 */
    }
    d0 = set_word(d0, (uint16_t)diff);
    r->d[0] = d0;

    if (diff < 8)                                  /* 0x16BE1C cmpi.w #$8,d0 */
        goto done;                                 /* 0x16BE20 blt */

    bfclr_mem(m, a4 + 0x005Eu, 4, 1);              /* 0x16BE22 bfclr $5e(a4){4:1} */
    wr32(m, a4 + 0x00C8u, 0u);                     /* 0x16BE28 clr.l $c8(a4) */
    push_long(m, r, 0x16BE30u);                    /* 0x16BE2C bsr.w $16affa */
    h_16AFFA(m, r, a4, r->a[5]);

done:
    r->a[7] += 4u;                                 /* 0x16BE30 rts */
    return 0;
}

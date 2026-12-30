/* ROM 0x066624: copy config bytes and bitfields from ROM 0x175318..0x1753B5 into 0x4001F0 and checksum via Pb_066248. */
#include "pb_auto.h"

int Pb_066624(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x004001F0u;                      /* 0x066624 movea.l #$4001f0, a0 */
    uint32_t a1 = 0x00175318u;                      /* 0x06662A movea.l #$175318, a1 */
    uint32_t d0;

    wr8(m, a0 + 0x12u, rd8(m, 0x001753B4u));        /* 0x066630 move.b $1753b4.l, $12(a0) */
    wr8(m, a0 + 0x13u, rd8(m, 0x001753B5u));        /* 0x066638 move.b $1753b5.l, $13(a0) */

    wr16(m, a0 + 0x14u, rd16(m, a1 + 0x14u));       /* 0x066640..0x06666A bfextu/bfins $14(a1)..{0:4..12:4} */
    wr16(m, a0 + 0x16u, rd16(m, a1 + 0x16u));       /* 0x066670..0x06669A bfextu/bfins $16(a1)..{0:4..12:4} */
    wr16(m, a0 + 0x18u, rd16(m, a1 + 0x18u));       /* 0x0666A0..0x0666F4 copy $18(a1)..$19(a1) fields */
    d0 = (uint32_t)(rd8(m, a1 + 0x19u) & 0x0Fu);    /* 0x0666EE bfextu $18(a1){12:4}, d0 */

    wr16(m, a0 + 0x1Au, rd16(m, a1 + 0x1Au));       /* 0x0666FA move.w $1a(a1), $1a(a0) */
    wr16(m, a0 + 0x1Cu, rd16(m, a1 + 0x1Cu));       /* 0x066700 move.w $1c(a1), $1c(a0) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00000020u);                   /* 0x066706 pea.l $20.w */
    push_long(m, r, a0);                            /* 0x06670A move.l a0, -(a7) */
    push_long(m, r, 0x00066710u);                   /* 0x06670C jsr $66248(pc) */
    if (Pb_066248(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x066710 addq.l #$8, a7 */
    r->a[7] += 4u;                                  /* 0x066712 rts */
    return 0;
}

/* ROM 0x0EE814: expand the 0-terminated byte string at *(A6+0xC) into words
 * (seed<<8) | byte and store them at the text-tile cursor held in A5-0x78A8
 * (advanced past the last word), at most 65536 words; the terminator is not
 * stored. seed = byte A5-0x789E. A0 ends past the string, D0 keeps the last
 * byte read (or the seed word when the string is empty), D1 the remaining
 * count -1-n. D1 and A1 are saved/restored.
 * Fixed: model the movem.l d1/a1,-(a7) save (D1 at the lower address) and its
 * restore before the rts. */
#include "bb_auto.h"

int Bb_0EE814(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], entry_sp = r->a[7];
    uint32_t sv_d1 = r->d[1], sv_a1 = r->a[1];
    uint32_t a0, a1, d0, d1;

    r->a[7] -= 8u;                              /* 0x0EE814 movem.l d1/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);               /* D1 at the lower address */
    wr32(m, r->a[7] + 4u, sv_a1);
    a0 = rd32(m, r->a[6] + 0x0Cu);              /* 0x0EE818 movea.l $c(a6),a0 */
    a1 = rd32(m, a5 - 0x78A8u);                 /* 0x0EE81C movea.l -$78a8(a5),a1 */
    d1 = 0xFFFFFFFFu;                           /* 0x0EE820 moveq #$ff,d1 (sign-extended) */
    d0 = r->d[0];
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x789Eu); /* 0x0EE822 move.b -$789e(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 8); /* 0x0EE826 lsl.w #$8,d0 */
    for (;;) {
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);   /* 0x0EE82C move.b (a0)+,d0 */
        a0 += 1u;
        if ((uint8_t)d0 == 0u)                  /* 0x0EE82E dbeq d1,0xEE82A */
            break;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
        if ((uint16_t)d1 == 0xFFFFu)
            break;
        wr16(m, a1, (uint16_t)d0);              /* 0x0EE82A move.w d0,(a1)+ */
        a1 += 2u;
    }
    wr32(m, a5 - 0x78A8u, a1);                  /* 0x0EE832 move.l a1,-$78a8(a5) */
    r->d[0] = d0;                               /* 0x0EE836 movem.l (a7)+ ; 0x0EE83A rts */
    r->d[1] = sv_d1;                            /* 0x0EE836 movem.l (a7)+,d1/a1 */
    r->a[0] = a0;
    r->a[1] = sv_a1;
    r->a[7] = entry_sp + 4u;                   /* 0x0EE83A rts */
    return 0;
}

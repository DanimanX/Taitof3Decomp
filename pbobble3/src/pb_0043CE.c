/* ROM 0x0043CE: return byte +2 of entry table[arg0] if entry's type byte == 1, else return the type byte in D0. */
#include "pb_auto.h"

int Pb_0043CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t idx;
    uint8_t b;

    /* 0x0043CE movem.l a0, -(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->a[0]);

    idx = rd16(m, r->a[7] + 8u);                  /* 0x0043D2 move.w $8(a7), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    a0 = rd32(m, a5 - 0x1B5Cu);                   /* 0x0043D6 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x0043DA movea.l (a0, d0.w*4), a0 */
    b = rd8(m, a0);                               /* 0x0043DE move.b (a0)+, d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;

    if (b == 1u) {                                /* 0x0043E0-0x0043E4 cmpi.b #$1, d0 ; bne.w $43ee */
        r->d[0] = rd8(m, a0 + 2u);                /* 0x0043E8-0x0043EA moveq #$0, d0 ; move.b $2(a0), d0 */
    }

    r->a[0] = rd32(m, r->a[7]);                   /* 0x0043EE movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                            /* 0x0043F2 rts */
    return 0;
}

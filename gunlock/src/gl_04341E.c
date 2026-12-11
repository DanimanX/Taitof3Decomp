/* ROM 0x04341E: boss approach step: decrement the approach timer; while it
 * still runs, tail-dispatch through the handler pointer at $7c(a4) and the
 * shared boss tick at 0x445EA. On expiry re-arm to 0x4346A/0x44560, compute
 * $84(a4) = 0x8000 - (rate<<8), call 0x00AFA4 and 0x04B638, store the pair at
 * $88(a4) and fall into 0x04346A. */
#include "gl_auto.h"

int Gl_04341E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u); /* 0x04341E subq.w #$1,$62(a4) */

    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w >= 0) {                          /* 0x043422 bpl.w $444d4 */
        uint32_t fn = rd32(m, a4 + 0x7Cu);
        push_long(m, r, 0x0444DAu);                 /* 0x0444D4 jsr ([$7c,a4]) */
        if (fn == 0x00044560u) {
            if (Gl_044560(m, r) < 0)
                return -1;
        } else if (fn == 0x00044580u) {
            if (Gl_044580(m, r) < 0)
                return -1;
        } else {
            return -1;                              /* target not translated */
        }
        return Gl_0445EA(m, r);                     /* 0x0444DA bra.w $445ea */
    }

    wr32(m, a4 + 0x04u, 0x0004346Au);               /* 0x043426 move.l #$4346a,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044560u);               /* 0x04342E move.l #$44560,$7c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x043436 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;                                   /* 0x04343C moveq #0,d2 */
    r->d[3] = 0u;                                   /* 0x04343E moveq #0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              rd16(m, a5 - 0x5CF0u);                /* 0x043440 move.w -$5cf0(a5),d3 */
    {                                               /* 0x043444 lsl.w #$8,d3 */
        uint16_t lo = (uint16_t)((uint16_t)r->d[3] << 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | lo;
    }
    r->d[3] = (uint32_t)(0u - r->d[3]);             /* 0x043446 neg.l d3 */
    r->d[3] = r->d[3] + 0x00008000u;                /* 0x043448 addi.l #$8000,d3 */
    wr32(m, a4 + 0x84u, r->d[3]);                   /* 0x04344E move.l d3,$84(a4) */

    push_long(m, r, 0x043458u);                     /* 0x043452 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[1] = 0x00000160u;                          /* 0x043458 move.l #$160,d1 */
    push_long(m, r, 0x043464u);                     /* 0x04345E jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    wr32(m, a4 + 0x88u, r->d[0]);                   /* 0x043464 movem.l d0-d1,$88(a4) */
    wr32(m, a4 + 0x8Cu, r->d[1]);
    return Gl_04346A(m, r);                         /* 0x04346A fallthrough */
}

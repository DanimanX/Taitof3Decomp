/* ROM 0x0A1308: claim the first free slot of the 32-entry, 0x80-byte table at
 * A5+0x275E (slot byte 0 bit 7 = in use): set bit 7 and store the long stack
 * argument at slot+4. Returns via rtd #4 (SP += 8).
 *
 * Fixed (stack check): the movem.l d0/a0,-(a7) save frame (A0 at SP-4, D0 at
 * SP-8) is now written; $c(a7) is therefore the long argument at entry SP+4. */
#include "bb_auto.h"

int Bb_0A1308(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0 = a5 + 0x275Eu;                    /* 0x0A130C lea 0x275E(a5),a0 */
    uint16_t d0 = 0x1F;                            /* 0x0A1314 move.w #$1f,d0 */

    r->a[7] = sp - 8u;                             /* 0x0A1308 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);

    for (;;) {
        if (rd8(m, a0) & 0x80u) {                  /* 0x0A1318 btst.b #7,(a0) */
            a0 += 0x80u;                           /* 0x0A132A adda.w #$80,a0 (taken) */
            d0 = (uint16_t)(d0 - 1u);              /* 0x0A132E dbra d0,0x0A1318 */
            if (d0 != 0xFFFFu)
                continue;
            break;
        }
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u)); /* 0x0A131E bset.b #7,(a0) */
        wr32(m, a0 + 4u, rd32(m, r->a[7] + 0xCu));  /* 0x0A1322 move.l $c(a7),$4(a0) */
        break;                                     /* 0x0A1328 bra 0x0A1332 */
    }

    r->d[0] = sv_d0;                               /* 0x0A1332 movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] = sp + 8u;                             /* 0x0A1336 rtd #$4 */
    return 0;
}

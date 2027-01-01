/* ROM 0x00072E: test D0 bytes of RAM at A0 by writing/verifying word patterns (0xFFFF, 0xAAAA, 0x5555, 0x0000), returning via jmp (A6). */
#include "pb_auto.h"

int Pb_00072E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];

    do {
        d3 = 3u;                                    /* 0x00072E moveq #$3, d3 */
        d1 = 0x0000FFFFu;                           /* 0x000730 move.l #$ffff, d1 */
        for (;;) {
            wr8(m, 0x004A0000u, 0u);                /* 0x000736 move.b #$0, $4a0000.l */
            d2 = 0u;                                /* 0x00073E moveq #$0, d2 */
            wr16(m, a0, (uint16_t)d1);              /* 0x000740 move.w d1, (a0) */
            d2 = set_word(d2, rd16(m, a0));         /* 0x000742 move.w (a0), d2 */
            if ((uint16_t)d2 != (uint16_t)d1) {     /* 0x000744..0x000746 cmp.w d1, d2 ; beq.b $754 */
                /* 0x000748..0x000752 (no capture reaches it yet, not counted) */
                r->a[0] = a0;
                r->a[2] = 0x00000752u;              /* 0x000748 lea.l $752(pc), a2 */
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->d[3] = d3;
                return Pb_0007A0(m, r);             /* 0x00074C jmp $7a0.l (halts inside Pb_0007B6) */
            }
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x5555u)); /* 0x000754 subi.w #$5555, d1 */
            if ((uint16_t)d3 == 0u) {               /* 0x000758 dbra d3, $736 */
                d3 = set_word(d3, 0xFFFFu);
                break;
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));
        }
        a0 += 2u;                                   /* 0x00075C addq.l #$2, a0 */
        d0 -= 2u;                                   /* 0x00075E subq.l #$2, d0 */
    } while (d0 != 0u);                             /* 0x000760 bne.b $72e */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->pc = r->a[6];                                /* 0x000762 jmp (a6) */
    return 0;
}

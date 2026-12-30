/* ROM 0x066288: copy 5 12-byte structs from 0x400210..0x40024B to 0x400270..0x4002AB. */
#include "pb_auto.h"

int Pb_066288(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2_saved = r->d[2];
    uint32_t d2 = 0u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];

    push_long(m, r, d2_saved);                      /* 0x066288 move.l d2, -(a7) */

    do {
        d1 = d2;                                    /* 0x06628C move.l d2, d1 */
        d1 += d1;                                   /* 0x06628E add.l d1, d1 */
        d1 += d2;                                   /* 0x066290 add.l d2, d1 */
        d1 <<= 2;                                   /* 0x066292 lsl.l #$2, d1 */

        a0 = d1 + 0x00400270u;                      /* 0x066294..0x066296 movea.l d1, a0 ; adda.l #$400270, a0 */
        d0 = d1 + 0x00400210u;                      /* 0x06629C..0x06629E move.l d1, d0 ; addi.l #$400210, d0 */
        a1 = d0;                                    /* 0x0662A4 movea.l d0, a1 */

        wr32(m, a0, rd32(m, a1));                   /* 0x0662A6 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));         /* 0x0662A8 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));         /* 0x0662AA move.l (a1)+, (a0)+ */
        a0 += 12u;
        a1 += 12u;

        d2 += 1u;                                   /* 0x0662AC addq.l #$1, d2 */
        d0 = d2 - 5u;                               /* 0x0662AE..0x0662B0 move.l d2, d0 ; subq.l #$5, d0 */
    } while ((int32_t)d0 < 0);                      /* 0x0662B2 blt.b $6628c */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0662B4 move.l (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x0662B6 rts */
    return 0;
}

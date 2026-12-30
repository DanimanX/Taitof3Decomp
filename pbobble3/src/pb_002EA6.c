/* ROM 0x002EA6: step D6.w RGB fade entries at A2 (24 bytes each) and write packed 0x00RRGGBB colors to (A3)+, restoring A2/A3 from D4/D5. */
#include "pb_auto.h"

int Pb_002EA6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6;

    r->d[4] = r->a[2];                              /* 0x002EA6 move.l a2,d4 */
    r->d[5] = r->a[3];                              /* 0x002EA8 move.l a3,d5 */
    d6 = (uint16_t)((uint16_t)r->d[6] - 1u);        /* 0x002EAA subq.w #$1,d6 */

    for (;;) {
        uint32_t d0, d1, d2;

        d2 = rd32(m, r->a[2] + 0x0Cu);              /* 0x002EAC move.l $c(a2),d2 */
        d0 = rd32(m, r->a[2]) + d2;                 /* 0x002EB0-0x002EB2 add.l d2,(a2) ; move.l (a2),d0 */
        wr32(m, r->a[2], d0);

        d2 = rd32(m, r->a[2] + 0x10u);              /* 0x002EB4 move.l $10(a2),d2 */
        d1 = rd32(m, r->a[2] + 4u) + d2;            /* 0x002EB8-0x002EBC add.l d2,$4(a2) ; move.l $4(a2),d1 */
        wr32(m, r->a[2] + 4u, d1);
        d1 >>= 8;                                   /* 0x002EC0 lsr.l #$8,d1 */
        d0 = set_word(d0, (uint16_t)d1);            /* 0x002EC2 move.w d1,d0 */

        d2 = rd32(m, r->a[2] + 0x14u);              /* 0x002EC4 move.l $14(a2),d2 */
        d1 = rd32(m, r->a[2] + 8u) + d2;            /* 0x002EC8-0x002ECC add.l d2,$8(a2) ; move.l $8(a2),d1 */
        wr32(m, r->a[2] + 8u, d1);
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x002ED0 swap d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);     /* 0x002ED2 move.b d1,d0 */

        wr32(m, r->a[3], d0);                       /* 0x002ED4 move.l d0,(a3)+ */
        r->a[3] += 4u;
        r->a[2] += 0x18u;                           /* 0x002ED6 lea $18(a2),a2 */

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;

        d6 = (uint16_t)(d6 - 1u);                   /* 0x002EDA dbra d6,$2eac */
        if (d6 == 0xFFFFu)
            break;
    }

    r->d[6] = set_word(r->d[6], d6);
    r->a[2] = r->d[4];                              /* 0x002EDE movea.l d4,a2 */
    r->a[3] = r->d[5];                              /* 0x002EE0 movea.l d5,a3 */
    r->a[7] += 4u;                                  /* 0x002EE2 rts */
    return 0;
}

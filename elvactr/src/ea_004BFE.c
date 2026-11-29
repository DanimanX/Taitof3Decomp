/* ROM 0x004BFE: nearest-object probe. Walks the D5+1 entries of the long list
 * at A5-0x736, skipping the ones whose type byte (entry+1) XORed against the
 * A4+0xAC word is zero, and returns the last surviving entry's distances:
 * D0 = |w(entry+8) - w(A4+0x46)| and D1 = -(w(entry+0xC) - w(A4+0x4A)) with
 * D1 forced to 0x8000 when that difference is positive.
 *
 *   004BFE  save D2-D5 ; D5 = w(A5-0x73A) ; negative -> D0 = 0x7FFF, return
 *   004C08  A0 = A5-0x736 ; loop: A1 = long(A0)+
 *   004C0E  D0 = w(A4+0xAC) XOR sign-extended byte(A1+1) ; zero -> next entry
 *   004C1C  D0 = |w(A1+8) - w(A4+0x46)| ; D1 = -(w(A1+0xC) - w(A4+0x4A))
 *   004C38  dbra D5
 */
#include "ea_auto.h"

int Ea_004BFE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = 0u, a1 = 0u;
    int16_t count;

    /* 0x004BFE movem.l d2-d5,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0x00u, d2);
    wr32(m, r->a[7] + 0x04u, d3);
    wr32(m, r->a[7] + 0x08u, d4);
    wr32(m, r->a[7] + 0x0Cu, d5);

    /* 0x004C02 move.w -$73a(a5),d5 ; 0x004C06 blt.b $4c42 */
    d5 = (d5 & 0xFFFF0000u) | rd16(m, a5 - 0x73Au);
    count = (int16_t)(uint16_t)d5;
    if (count < 0) {
        /* 0x004C42 move.w #$7fff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;
        goto restore;
    }

    /* 0x004C08 lea.l -$736(a5),a0 */
    a0 = a5 - 0x736u;

    for (;;) {
        /* 0x004C0C movea.l (a0)+,a1 ; 0x004C0E move.w $ac(a4),d0 ;
         * 0x004C12 move.b $1(a1),d1 ; 0x004C16 ext.w d1 ; 0x004C18 eor.w d1,d0 ;
         * 0x004C1A beq.b $4c38 */
        a1 = rd32(m, a0);
        a0 += 4u;
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xACu);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 1u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 ^ (uint16_t)d1);
        if ((uint16_t)d0 != 0u) {
            /* 0x004C1C move.w $8(a1),d0 ; 0x004C20 move.w $c(a1),d1 ;
             * 0x004C24 sub.w $46(a4),d0 ; 0x004C28 bge.b $4c2c ;
             * 0x004C2A neg.w d0 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x08u);
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a1 + 0x0Cu);
            d0 = (d0 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x46u));
            if ((int16_t)(uint16_t)d0 < 0)
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);
            /* 0x004C2C sub.w $4a(a4),d1 ; 0x004C30 ble.b $4c36 ;
             * 0x004C32 move.w #$8000,d1 ; 0x004C36 neg.w d1 */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d1 - rd16(m, a4 + 0x4Au));
            if ((int16_t)(uint16_t)d1 > 0)
                d1 = (d1 & 0xFFFF0000u) | 0x8000u;
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);
        }
        r->d[0] = d0;
        r->d[1] = d1;

        /* 0x004C38 dbra d5,$4c0c */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 1u);
        if ((int16_t)(uint16_t)d5 < 0)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;

restore:
    /* 0x004C3C/0x004C46 movem.l (a7)+,d2-d5 ; rts */
    r->d[2] = rd32(m, r->a[7] + 0x00u);
    r->d[3] = rd32(m, r->a[7] + 0x04u);
    r->d[4] = rd32(m, r->a[7] + 0x08u);
    r->d[5] = rd32(m, r->a[7] + 0x0Cu);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0C3A0E: claim a free 32-byte record out of the 16-slot ring at
 * A4+0x214 (byte 0 < 0 marks a free slot, scanned from +0x210 round-robin),
 * link it into the A4+0x150 and A4+0x10C pointer arrays, bump the three
 * counters at +0x14C/+0x108/+0x10A and initialise the record (+0 = +0x1E =
 * 0xFF, +0x1F = 0, +0x1C.w = 0, +8/+0xC = 0x8000). D0/D1/A1 come back from
 * the movem, so they are unchanged; only A0 keeps the new record. */
#include "ea_auto.h"

int Ea_0C3A0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0, d1;

    /* 0x0C3A0E movem.l d0-d1/a1,-(a7): all three are restored on the way out */
    r->a[7] -= 12u;                                /* 0x0C3A0E */
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[0]);

    /* 0x0C3A12 cmpi.w #$b,$10a(a4) ; 0x0C3A18 bge.b $c3a88 */
    if ((int16_t)rd16(m, a4 + 0x010Au) < 11)
        /* 0x0C3A1A cmpi.w #$f,$14c(a4) ; 0x0C3A20 bge.b $c3a88 */
        if ((int16_t)rd16(m, a4 + 0x014Cu) < 15) {
            /* 0x0C3A22 move.w $210(a4),d0 ; 0x0C3A26 lea.l $214(a4),a0 */
            d0 = rd16(m, a4 + 0x0210u);
            a0 = a4 + 0x0214u;
            /* 0x0C3A2A addq.w #$1,d0 ; 0x0C3A2C andi.w #$f,d0 ;
             * 0x0C3A30 move.w d0,d1 ; 0x0C3A32 lsl.w #$5,d1 ;
             * 0x0C3A34 tst.b (a0,d1.w) ; 0x0C3A38 bmi.b $c3a2a */
            do {
                d0 = (uint16_t)((d0 + 1u) & 0x000Fu);
                d1 = (uint16_t)(d0 << 5);
            } while ((int8_t)rd8(m, a0 + d1) < 0);
            wr16(m, a4 + 0x0210u, d0);             /* 0x0C3A3A move.w d0,$210(a4) */
            a0 += (uint16_t)d1;                    /* 0x0C3A3E adda.w d1,a0 */
            r->a[0] = a0;
            wr16(m, a4 + 0x014Cu, (uint16_t)(rd16(m, a4 + 0x014Cu) + 1u)); /* 0x0C3A40 */
            wr16(m, a4 + 0x0108u, (uint16_t)(rd16(m, a4 + 0x0108u) + 1u)); /* 0x0C3A44 */
            wr16(m, a4 + 0x010Au, (uint16_t)(rd16(m, a4 + 0x010Au) + 1u)); /* 0x0C3A48 */
            /* 0x0C3A4C move.w $14c(a4),d0 ; 0x0C3A50 lea.l $150(a4),a1 ;
             * 0x0C3A54 move.l a0,(a1,d0.w*4) */
            d0 = rd16(m, a4 + 0x014Cu);
            wr32(m, a4 + 0x0150u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0);
            /* 0x0C3A58 move.w $108(a4),d0 ; 0x0C3A5C lea.l $10c(a4),a1 ;
             * 0x0C3A60 move.l a0,(a1,d0.w*4) */
            d0 = rd16(m, a4 + 0x0108u);
            wr32(m, a4 + 0x010Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0);
            wr8(m, a0 + 0x1Eu, 0xFFu);             /* 0x0C3A64 st.b $1e(a0) */
            wr8(m, a0 + 0x00u, 0xFFu);             /* 0x0C3A68 st.b (a0) */
            wr8(m, a0 + 0x1Fu, 0x00u);             /* 0x0C3A6A sf.b $1f(a0) */
            wr16(m, a0 + 0x1Cu, 0u);               /* 0x0C3A6E clr.w $1c(a0) */
            wr32(m, a0 + 0x08u, 0x00008000u);      /* 0x0C3A72/0x0C3A78 */
            wr32(m, a0 + 0x0Cu, 0x00008000u);      /* 0x0C3A7C */
        }

    r->a[1] = rd32(m, r->a[7] + 0u);               /* 0x0C3A82/0x0C3A8A movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                /* the rts pops the return address */
    return 0;
}

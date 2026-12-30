/* ROM 0x002E0E: enqueue an 8-byte palette transfer entry (word arg3, long arg1, word arg2 << 6) at 0x4130C0[count] if count (A5-0x2360) < 0x30, set A5-0x235E = 2, and increment count. */
#include "pb_auto.h"

int Pb_002E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame;
    uint32_t a0, a2;
    uint16_t d0, d1, d2;

    r->sr |= 0x0700u;                               /* 0x002E0E ori.w #$700,sr */

    a6_frame = sp - 4u;                             /* 0x002E12 link.w a6,#$0 */
    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 20u;                       /* 0x002E16 movem.l d0-d2/a0/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x002E1A movea.l $8(a6),a0 */
    d0 = rd16(m, a6_frame + 12u);                   /* 0x002E1E move.w $c(a6),d0 */
    d1 = rd16(m, a6_frame + 14u);                   /* 0x002E22 move.w $e(a6),d1 */
    d2 = rd16(m, a5 - 0x2360u);                     /* 0x002E26 move.w -$2360(a5),d2 */

    if ((int16_t)d2 < 0x30) {                       /* 0x002E2A-0x002E2E cmpi.w #$30,d2 ; bge.b $2e50 */
        d2 = (uint16_t)(d2 << 3);                   /* 0x002E30 lsl.w #$3,d2 */
        a2 = 0x004130C0u + (uint32_t)(int32_t)(int16_t)d2; /* 0x002E32-0x002E38 lea $4130c0,a2 ; adda.w d2,a2 */
        d0 = (uint16_t)(d0 << 6);                   /* 0x002E3A lsl.w #$6,d0 */
        wr16(m, a2, d1);                            /* 0x002E3C move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                       /* 0x002E3E move.l a0,$2(a2) */
        wr16(m, a2 + 6u, d0);                       /* 0x002E42 move.w d0,$6(a2) */
        wr16(m, a5 - 0x235Eu, 2u);                  /* 0x002E46 move.w #$2,-$235e(a5) */
        wr16(m, a5 - 0x2360u, (uint16_t)(rd16(m, a5 - 0x2360u) + 1u)); /* 0x002E4C addq.w #$1,-$2360(a5) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x002E50 movem.l (a7)+,d0-d2/a0/a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x002E54 unlk a6 */
    r->sr &= 0xF0FFu;                               /* 0x002E56 andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                              /* 0x002E5A rts */
    return 0;
}

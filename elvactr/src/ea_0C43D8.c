/* ROM 0x0C43D8: per-frame tick of an enemy spawner state. Re-arms the timer at
 * 0x14(A2); when it expires it advances the state index at 0x2(A2) into the
 * 8-byte records at 0x0C4200 (the record's first long becomes A1, its word at
 * +4 the new timer) and drops the object through the shared exit at 0x0C4126
 * when that long has bit 31 set. It then converts the object position
 * 0x8/0xC(A2) to screen space (D2/D3), optionally adds the animation word from
 * *(0x18(A2))+0x1A to 0xC(A2), and while the pool slot counter at A5+0x1CF4 is
 * non-zero pushes an 18-byte spawn record at A5+0x1D08. Finally it re-arms
 * itself (0x0C43D8 stored at 0x4(A2)) and returns. */
#include "ea_auto.h"

int Ea_0C43D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint32_t slot;
    uint16_t x, w;
    uint32_t nf, zf, vf;

    /* 0x0C43D8 subq.w #1,0x14(A2) ; 0x0C43DC bgt.b 0x0C43F8 */
    x = rd16(m, a2 + 0x14u);
    w = (uint16_t)(x - 1u);
    wr16(m, a2 + 0x14u, w);
    nf = (w >> 15) & 1u;
    zf = (w == 0u);
    vf = (((x ^ w) & (x ^ 1u)) >> 15) & 1u;
    if (zf || (nf != vf))
    {
        /* timer expired: 0x0C43DE addq.w #1,0x2(A2) */
        wr16(m, a2 + 0x02u, (uint16_t)(rd16(m, a2 + 0x02u) + 1u));

        /* 0x0C43E2 move.w 0x2(A2),D0 ; 0x0C43E6 lea.l 0x0C4200(pc),A0 */
        w = rd16(m, a2 + 0x02u);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
        a0 = 0x0C4200u;
        slot = a0 + (uint32_t)((int32_t)(int16_t)w * 8);

        /* 0x0C43EA tst.l (A0,D0.w*8) ; 0x0C43EE bmi.w 0x0C4126 */
        if ((int32_t)rd32(m, slot) < 0)
        {
            /* 0x0C4126 bra.w 0x0C3EDA -> shared exit: clr.l (A3) ;
             * clr.w (A2) ; rts, i.e. the object is dropped from its slot. */
            wr32(m, a3, 0u);
            wr16(m, a2, 0u);
            r->d[0] = d0;
            r->a[0] = a0;
            r->a[7] = sp + 4u;              /* the rts pops the caller's PC */
            return 0;
        }

        /* 0x0C43F2 move.w 0x4(A0,D0.w*8),0x14(A2) */
        wr16(m, a2 + 0x14u, rd16(m, slot + 4u));
    }

    /* 0x0C43F8 move.w 0x2(A2),D0 ; 0x0C43FC lea.l ([0x0C4200,pc,D0.w*8]),A1:
     * the record's first long (a ROM pointer) is taken as A1. */
    w = rd16(m, a2 + 0x02u);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    slot = 0x0C4200u + (uint32_t)((int32_t)(int16_t)w * 8);
    a1 = rd32(m, slot);

    /* 0x0C4402 moveq #0,D1 ; 0x0C4404 move.b 0x1(A2),D1 */
    d1 = (uint32_t)rd8(m, a2 + 0x01u);
    /* 0x0C4408 move.w 0x8(A2),D2 ; 0x0C440C move.w 0xC(A2),D3 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x08u);
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x0Cu);
    /* 0x0C4410 sub.w 0x1BC4(A5),D2 ; 0x0C4414 sub.w 0x1BC6(A5),D3 */
    d2 = (d2 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u));
    d3 = (d3 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((uint16_t)d3 - rd16(m, a5 + 0x1BC6u));

    /* 0x0C4418 tst.b 0x1F(A2) ; 0x0C441C beq.b 0x0C442A */
    if (rd8(m, a2 + 0x1Fu) != 0u)
    {
        /* 0x0C441E movea.l 0x18(A2),A0 ; 0x0C4422 move.w 0x1A(A0),D0
         * 0x0C4426 add.w D0,0xC(A2) -- D3 keeps the pre-add position */
        a0 = rd32(m, a2 + 0x18u);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x1Au);
        wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) + (uint16_t)d0));
    }

    /* 0x0C442A subq.w #5,D2 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 5u);
    /* 0x0C442C tst.b 0x1(A2) ; 0x0C4430 beq.w 0x0C4436 ; 0x0C4434 subq.w #6,D2 */
    if (rd8(m, a2 + 0x01u) != 0u)
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 6u);
    /* 0x0C4436 addq.w #1,D3 */
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d3 + 1u);

    /* 0x0C4438 tst.w 0x1CF4(A5) ; 0x0C443C beq.b 0x0C4462 */
    if (rd16(m, a5 + 0x1CF4u) != 0u)
    {
        /* 0x0C443E movea.l 0x1D08(A5),A0 : push one 18-byte spawn record */
        a0 = rd32(m, a5 + 0x1D08u);
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C4442 move.w #0,-(A0)   */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);       /* 0x0C4446 move.w D1,-(A0)   */
        a0 -= 2u; wr16(m, a0, 0x0044u);            /* 0x0C4448 move.w #0x44,-(A0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);       /* 0x0C444C move.w D3,-(A0)   */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);       /* 0x0C444E move.w D2,-(A0)   */
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C4450 move.w #0,-(A0)   */
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C4454 move.w #0,-(A0)   */
        a0 -= 4u; wr32(m, a0, a1);                 /* 0x0C4458 move.l A1,-(A0)   */
        /* 0x0C445A subq.w #1,0x1CF4(A5) ; 0x0C445E move.l A0,0x1D08(A5) */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);
    }

    /* 0x0C4462 move.l #0x0C43D8,0x4(A2) ; 0x0C446A rts */
    wr32(m, a2 + 0x04u, 0x0C43D8u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                          /* the rts pops the caller's PC */
    return 0;
}

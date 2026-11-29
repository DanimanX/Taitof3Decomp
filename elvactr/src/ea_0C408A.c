/* ROM 0x0C408A: per-frame tick of an enemy spawner state. Re-arms the timer
 * at 0x14(A2); when it expires it advances the state index at 0x2(A2) into
 * the 8-byte records at 0x0C41AC (the record's first long pointer becomes the
 * spawned child's function, its word at +4 a new timer) and bails out when
 * that pointer has bit 31 set. Then it converts the object position
 * 0x8/0xC(A2) into screen space and, while the pool slot counter at
 * A5+0x1CF4 is non-zero, pushes an 18-byte spawn record at A5+0x1D08. It
 * finally re-arms itself (0x0C408A stored at 0x4(A2)) and returns. */
#include "ea_auto.h"

static void ea_0C412E(const f3mem_t *m, f3regs_t *r);

int Ea_0C408A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint32_t slot;
    uint16_t x, w;
    uint32_t nf, zf, vf;

    /* 0x0C408A subq.w #1,0x14(A2) ; 0x0C408E bgt.b 0x0C40AA */
    x = rd16(m, a2 + 0x14u);
    w = (uint16_t)(x - 1u);
    wr16(m, a2 + 0x14u, w);
    nf = (w >> 15) & 1u;
    zf = (w == 0u);
    vf = (((x ^ w) & (x ^ 1u)) >> 15) & 1u;
    if (zf || (nf != vf))
    {
        /* 0x0C4090 addq.w #1,0x2(A2) */
        wr16(m, a2 + 0x02u, (uint16_t)(rd16(m, a2 + 0x02u) + 1u));
        /* 0x0C4094 move.w 0x2(A2),D0 ; 0x0C4098 lea.l 0x0C41AC(pc),A0 */
        w = rd16(m, a2 + 0x02u);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
        a0 = 0x0C41ACu;
        slot = a0 + (uint32_t)((int32_t)(int16_t)w * 8);
        /* 0x0C409C tst.l (A0,D0.w*8) ; 0x0C40A0 bmi.w 0x0C4126 */
        if ((int32_t)rd32(m, slot) < 0)
            return -1;                 /* 0x0C4126 bra.w 0x0C3EDA: leaves this routine */
        /* 0x0C40A4 move.w 0x4(A0,D0.w*8),0x14(A2) */
        wr16(m, a2 + 0x14u, rd16(m, slot + 4u));
    }

    /* 0x0C40AA move.w 0x2(A2),D0 ; 0x0C40AE lea.l ([0x0C41AC,pc,D0.w*8]),A1 */
    w = rd16(m, a2 + 0x02u);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    slot = 0x0C41ACu + (uint32_t)((int32_t)(int16_t)w * 8);
    a1 = rd32(m, slot);                /* the record's first long: child entry point */

    /* 0x0C40B4 nop ; 0x0C40B6 moveq #0,D1 ; 0x0C40B8 move.b 0x1(A2),D1 */
    d1 = (uint32_t)rd8(m, a2 + 0x01u);
    /* 0x0C40BC move.w 0x8(A2),D2 ; 0x0C40C0 move.w 0xC(A2),D3 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x08u);
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x0Cu);
    /* 0x0C40C4 sub.w 0x1BC4(A5),D2 ; 0x0C40C8 sub.w 0x1BC6(A5),D3 */
    d2 = (d2 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u));
    d3 = (d3 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((uint16_t)d3 - rd16(m, a5 + 0x1BC6u));

    /* 0x0C40CC tst.b 0x1F(A2) ; 0x0C40D0 beq.b 0x0C40DE */
    if (rd8(m, a2 + 0x1Fu) != 0u)
    {
        /* 0x0C40D2 movea.l 0x18(A2),A0 ; 0x0C40D6 move.w 0x1A(A0),D0
         * 0x0C40DA add.w D0,0xC(A2) */
        a0 = rd32(m, a2 + 0x18u);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x1Au);
        wr16(m, a2 + 0x0Cu,
             (uint16_t)(rd16(m, a2 + 0x0Cu) + (uint16_t)d0));
    }

    /* 0x0C40DE tst.b 0x1(A2) ; 0x0C40E2 bne.w 0x0C40EA ; 0x0C40E6 subi.w #0x10,D2 */
    if (rd8(m, a2 + 0x01u) == 0u)
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 0x0010u);
    /* 0x0C40EA subi.w #0x1B,D3 */
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d3 - 0x001Bu);

    /* 0x0C40EE tst.w 0x1CF4(A5) ; 0x0C40F2 beq.b 0x0C4118 */
    if (rd16(m, a5 + 0x1CF4u) != 0u)
    {
        /* 0x0C40F4 movea.l 0x1D08(A5),A0 : push the spawn record downward */
        a0 = rd32(m, a5 + 0x1D08u);
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C40F8 move.w #0,-(A0)  */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);       /* 0x0C40FC move.w D1,-(A0)  */
        a0 -= 2u; wr16(m, a0, 0x0044u);            /* 0x0C40FE move.w #0x44,-(A0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);       /* 0x0C4102 move.w D3,-(A0)  */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);       /* 0x0C4104 move.w D2,-(A0)  */
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C4106 move.w #0,-(A0)  */
        a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x0C410A move.w #0,-(A0)  */
        a0 -= 4u; wr32(m, a0, a1);                 /* 0x0C410E move.l A1,-(A0)  */
        /* 0x0C4110 subq.w #1,0x1CF4(A5) ; 0x0C4114 move.l A0,0x1D08(A5) */
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);
    }

    /* 0x0C4118 move.l #0x0C408A,0x4(A2) ; 0x0C4120 rts */
    wr32(m, a2 + 0x04u, 0x0C408Au);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                  /* the rts pops the caller's PC */
    return 0;
}

/* ROM 0x0C412E: drop A2 from the pointer list at 0x10C(A4), counting the
 * entries down from 0x108(A4); the matching long is cleared in place.
 * Reached from the second entry point at 0x0C4122 (bsr.w 0x0C412E), which
 * sits after this routine's rts and is not reachable from 0x0C408A. */
static void ea_0C412E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    uint32_t a0 = a4 + 0x10Cu;                     /* 0x0C412E lea.l 0x10C(A4),A0 */
    uint16_t d0 = rd16(m, a4 + 0x108u);            /* 0x0C4132 move.w 0x108(A4),D0 */
    uint32_t v;

    for (;;)
    {
        v = rd32(m, a0);                           /* 0x0C4136 cmpa.l (A0)+,A2 */
        a0 += 4u;
        if (v == a2)                               /* 0x0C4138 bne.b 0x0C4140 */
        {
            wr32(m, a0 - 4u, 0u);                  /* 0x0C413A clr.l -4(A0) */
            break;                                 /* 0x0C413E rts */
        }
        d0--;                                      /* 0x0C4140 dbra D0,0x0C4136 */
        if (d0 == 0xFFFFu)
            break;                                 /* 0x0C4144 rts */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0;
    r->a[0] = a0;
}

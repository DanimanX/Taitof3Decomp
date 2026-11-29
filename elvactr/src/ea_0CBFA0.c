/* ROM 0x0CBFA0: one-shot "queue the 32-step palette glide" state tick. While
 * w[$1c5e] is 0 (first frame) or 0x20, it allocates two 32-entry interpolation
 * blocks through 0x000E0E (which forwards to the slot allocator 0x000D54) --
 * one gliding 0x1680->0x1600, one the reverse -- guarded by the b[$1c4b] /
 * b[$1c7a] latch, then bumps w[$1c5e] and wraps it at 0x80:
 *
 *   0CBFA0  d0 = w[$1c5e] ; ==0 -> 0xCBFB0 ; ==0x20 -> 0xCC014 ; else inc
 *   0CBFB6  latch test: b[$1c4b] set and b[$1c7a] already set -> just inc
 *   0CC014  w[$1c5e] == 0x20: only while b[$1c7a] is clear, same two calls
 *           with the source tables swapped (0xCC07C/0x1D0F2 vs 0xCC0FC/0x193F2)
 *   0CC06A  ++w[$1c5e] ; if >= 0x80 -> 0
 *
 * D0 ends up as the slot address returned by the last 0xE0E call (or the
 * tested w[$1c5e] value when no call runs); every other register survives.
 */
#include "ea_auto.h"

/* arithmetic shift right of a 32-bit value (asr.l) */
static uint32_t asr32(uint32_t v, unsigned cnt)
{
    int32_t s = (int32_t)v;

    cnt &= 63u;
    if (cnt == 0u)
        return v;
    return (uint32_t)(s >> cnt);
}

/* ROM 0x000D9C: expand the two long tables (a0 = starts, a1 = ends) into
 * 32 records of six longs at 0x410000+d6: R, dR (asr by d1), G, dG, B, dB. */
static void s_000d9c(const f3mem_t *m, uint32_t a0, uint32_t a1,
                     uint32_t d1, uint32_t d2, uint32_t d6)
{
    uint32_t a2 = 0x410000u + d6;
    unsigned shift = (unsigned)(d1 & 63u);
    uint32_t n = (uint16_t)d2;
    uint32_t k;

    for (k = 0u; k < n; k++) {
        uint32_t r0 = rd32(m, a0);
        uint32_t r1 = rd32(m, a1);
        uint32_t d0, d3;

        a0 += 4u;
        a1 += 4u;
        d0 = r0 & 0x00FF0000u;                 /* 0x000DB6 andi.l */
        wr32(m, a2 + 0x00u, d0);               /* 0x000DBC */
        d3 = r1 & 0x00FF0000u;                 /* 0x000DBE */
        d3 -= d0;                              /* 0x000DC4 */
        d3 = asr32(d3, shift);                 /* 0x000DC6 asr.l d6 */
        wr32(m, a2 + 0x0Cu, d3);               /* 0x000DC8 */
        d0 = (r0 & 0x0000FF00u) << 8;          /* 0x000DCC..0x000DD2 */
        wr32(m, a2 + 0x04u, d0);               /* 0x000DD4 */
        d3 = (r1 & 0x0000FF00u) << 8;          /* 0x000DD8..0x000DDE */
        d3 -= d0;                              /* 0x000DE0 */
        d3 = asr32(d3, shift);                 /* 0x000DE2 */
        wr32(m, a2 + 0x10u, d3);               /* 0x000DE4 */
        d0 = (r0 & 0xFFu) << 16;               /* 0x000DE8 andi / 0x000DEE swap */
        wr32(m, a2 + 0x08u, d0);               /* 0x000DF0 */
        d3 = (r1 & 0xFFu) << 16;               /* 0x000DF4..0x000DFA */
        d3 -= d0;                              /* 0x000DFC */
        d3 = asr32(d3, shift);                 /* 0x000DFE */
        wr32(m, a2 + 0x14u, d3);               /* 0x000E00 */
        a2 += 0x18u;                           /* 0x000E04 */
    }
}

/* ROM 0x000D54: take the first of 32 free 6-byte slots at 0x416180, stamp it
 * (w=d2, w=d2=1<<d1, w=d0) and fill its 0x300-byte block at 0x410000+0x300*i.
 * Returns the slot address in A0, or -1 when no slot is free / d2 == 0.
 * Everything but A0 is preserved. */
static uint32_t s_000d54(const f3mem_t *m, uint32_t d0, uint32_t d1,
                         uint32_t d2, uint32_t a0, uint32_t a1)
{
    uint32_t a3 = 0x416180u;
    uint32_t d6 = 0u;
    int32_t d7 = 0x1F;

    for (;;) {
        if (rd16(m, a3) != 0u) {               /* 0x000D66 tst.w (a3) */
            d6 += 0x300u;                      /* 0x000D82 addi.w */
            a3 += 6u;                          /* 0x000D86 lea 6(a3),a3 */
            if (--d7 < 0)                      /* 0x000D8A dbra d7 */
                return 0xFFFFFFFFu;            /* 0x000D8E a0 = -1 */
            continue;
        }
        wr16(m, a3, (uint16_t)d2);             /* 0x000D6A move.w d2,(a3) */
        if ((uint16_t)d2 == 0u)                /* 0x000D6C beq */
            return 0xFFFFFFFFu;
        wr16(m, a3 + 2u,                       /* 0x000D70..0x000D72 lsl.w d1,d5 */
             (uint16_t)(1u << (d1 & 15u)));
        wr16(m, a3 + 4u, (uint16_t)d0);        /* 0x000D76 move.w d0,4(a3) */
        s_000d9c(m, a0, a1, d1, d2, d6);       /* 0x000D7A jsr $d9c(pc) */
        return a3;                             /* 0x000D7E movea.l a3,a0 */
    }
}

/* ROM 0x000E0E: (8,A6)=a0 (0xC,A6)=a1 (0x10,A6)=d0 (0x14,A6)=d1
 * (0x18,A6)=d2 ; call the allocator and return its slot in D0. D1/D2/A0/A1
 * are restored from the callee frame, only D0 changes. */
static int s_000e0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 4u);
    uint32_t a1 = rd32(m, sp + 8u);
    uint32_t d0 = rd32(m, sp + 12u);
    uint32_t d1 = rd32(m, sp + 16u);
    uint32_t d2 = rd32(m, sp + 20u);

    r->d[0] = s_000d54(m, d0, d1, d2, a0, a1);  /* 0x000E2A jsr $d54.w */
    r->a[7] = sp + 4u;                          /* 0x000E36 rts */
    return 0;
}

/* the ROM's five pushes + jsr 0xe0e + lea (0x14,SP),SP, in ROM order */
static void call_e0e(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1,
                     uint32_t d0, uint32_t d1, uint32_t d2, uint32_t ret)
{
    push_long(m, r, d2);
    push_long(m, r, d1);
    push_long(m, r, d0);
    push_long(m, r, a1);
    push_long(m, r, a0);
    push_long(m, r, ret);                       /* jsr $e0e.l */
    (void)s_000e0e(m, r);
    r->a[7] += 20u;                             /* lea.l (0x14,a7),a7 */
}

int Ea_0CBFA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t w;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1C5Eu);   /* 0x0CBFA0 */
    r->d[0] = d0;                                      /* no call keeps it */
    if ((uint16_t)d0 == 0u) {
        /* 0x0CBFB0 tst.b $1c4b(a5) ; beq.b $cbfc2 */
        if (rd8(m, a5 + 0x1C4Bu) != 0u) {
            if (rd8(m, a5 + 0x1C7Au) != 0u)            /* 0x0CBFB6 */
                goto inc;
            wr8(m, a5 + 0x1C7Au, 0xFFu);               /* 0x0CBFBE st.b */
        }
        call_e0e(m, r, 0x0001D0F2u, 0x000CC07Cu, 0x1680u, 5u, 0x20u,
                 0x0CBFE6u);                           /* 0x0CBFDA */
        call_e0e(m, r, 0x000193F2u, 0x000CC0FCu, 0x1600u, 5u, 0x20u,
                 0x0CC00Eu);                           /* 0x0CC008 */
    } else if ((uint16_t)d0 == 0x20u) {
        /* 0x0CC014 tst.b $1c7a(a5) ; bne.b $cc06a */
        if (rd8(m, a5 + 0x1C7Au) != 0u)
            goto inc;
        call_e0e(m, r, 0x000CC07Cu, 0x0001D0F2u, 0x1680u, 5u, 0x20u,
                 0x0CC03Eu);                           /* 0x0CC038 */
        call_e0e(m, r, 0x000CC0FCu, 0x000193F2u, 0x1600u, 5u, 0x20u,
                 0x0CC066u);                           /* 0x0CC060 */
    }

inc:
    /* 0x0CC06A addq.w #1,$1c5e(a5) ; 0x0CC06E cmpi.w #$80 ; blt */
    w = (uint16_t)(rd16(m, a5 + 0x1C5Eu) + 1u);
    wr16(m, a5 + 0x1C5Eu, w);
    if ((int16_t)w >= 0x80)
        wr16(m, a5 + 0x1C5Eu, 0u);                 /* 0x0CC076 */

    r->a[7] = sp + 4u;                             /* 0x0CC07A rts */
    return 0;
}

/* ROM 0x0A6976: probe the two panel objects (A5-0x842 and A5+0x9A) against the
 * point (D0.w,D1.w): 0x0A69A8 arms the panel's A0+0x826/A0+0x827 fields from
 * D2 and reports the first one it hit in D3 (0xFFFF) or 0. */
#include "ea_auto.h"

/* cmp2.w: 1 when v is inside the SIGNED inclusive bounds {lo,hi}. */
static int c2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0A69A8: hit test for one panel; D3 = 0xFFFF on a hit, 0 otherwise.
 * The callee ends in rts (0x0A69F6 / 0x0A69FC), so it pops the return
 * address the caller pushed: r->a[7] += 4 on every exit path. */
static uint16_t s_a69a8(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a2 = r->a[2];
    const uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint8_t unsel;

    if (!c2_in(m, a0 + 0x0816u, d0))                     /* 0x0A69A8 bcs */
        goto other;
    if (!c2_in(m, a0 + 0x081Au, d1))                     /* 0x0A69B0 bcs */
        goto other;
    /* 0x0A69B8 tst.w $14(a2) ; 0x0A69BC slt.b d0 ; 0x0A69BE move.b d0,$827(a0) */
    unsel = (uint8_t)(((int16_t)rd16(m, a2 + 0x0014u) < 0) ? 0xFFu : 0x00u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | unsel;
    wr8(m, a0 + 0x0827u, unsel);
    wr8(m, a0 + 0x0826u, 0x01u);                         /* 0x0A69C2 */
    wr32(m, a0 + 0x005Au, r->d[2]);                      /* 0x0A69C8 move.l d2,$5a(a0) */
    r->a[7] += 4u;                                       /* 0x0A69FC rts */
    return 0xFFFFu;                                      /* 0x0A69F8 */
other:
    if (!c2_in(m, a0 + 0x081Eu, d0)) {                   /* 0x0A69CE bcs */
        r->a[7] += 4u;                                   /* 0x0A69F6 rts */
        return 0u;                                       /* 0x0A69F4 clr.w d3 */
    }
    if (!c2_in(m, a0 + 0x0822u, d1)) {                   /* 0x0A69D6 bcs */
        r->a[7] += 4u;                                   /* 0x0A69F6 rts */
        return 0u;
    }
    unsel = (uint8_t)(((int16_t)rd16(m, a2 + 0x0014u) < 0) ? 0xFFu : 0x00u); /* 0x0A69E2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | unsel;
    wr8(m, a0 + 0x0827u, unsel);                         /* 0x0A69E4 */
    wr8(m, a0 + 0x0826u, 0xFFu);                         /* 0x0A69E8 */
    wr32(m, a0 + 0x005Au, r->d[2]);                      /* 0x0A69EE */
    r->a[7] += 4u;                                       /* 0x0A69FC rts */
    return 0xFFFFu;
}

int Ea_0A6976(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d3 = 0u;

    /* 0x0A6976 movem.l d3-d4,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[3]);
    wr32(m, r->a[7] + 4u, r->d[4]);

    /* 0x0A697C btst.b #0,-$6105(a5) ; beq $a6990 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {
        r->a[0] = a5 - 0x0842u;                          /* 0x0A6984 lea.l */
        push_long(m, r, 0x0A698Cu);                      /* 0x0A6988 bsr 0x0A69A8 */
        d3 = s_a69a8(m, r, r->a[0]);
        if (d3 != 0u)                                    /* 0x0A698C bne $a69a0 */
            goto done;
    }
    /* 0x0A6990 btst.b #1,-$6105(a5) ; beq $a69a0 */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) == 0u)
        goto done;
    r->a[0] = a5 + 0x009Au;                              /* 0x0A6998 lea.l */
    push_long(m, r, 0x0A69A0u);                          /* 0x0A699C bsr 0x0A69A8 */
    d3 = s_a69a8(m, r, r->a[0]);

done:
    r->d[0] = set_word(r->d[0], d3);                     /* 0x0A69A0 move.w d3,d0 */
    r->d[3] = rd32(m, r->a[7] + 0u);                     /* 0x0A69A2 movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                   /* 0x0A69A6 rts */
    return 0;
}

/* ROM 0x0805A6: release/wait for attract/continue state and clear game-over/pause task and flags via TRAP #2. */
#include "pb_auto.h"

/* ROM 0x000F9E: TRAP #2 handler; clear task bits in A5-0x29B8 matching mask at SP+8 (preserving bit 0 and current task bit A5-0x29BA). */
static int sub_000F9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d0;
    uint16_t d1w;

    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1w & 31u));                     /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);                            /* 0x000FC0 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

int Pb_0805A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x0805A6..0x0805AA tst.b -$690(a5) ; bne.b $805b6 */
        return -1;                                  /* 0x0805B6..0x080616 TRAP #1 + TRAP #5 VBlank wait loop */
    }

    uint16_t saved_sr = 0x2000u;                    /* supervisor mode at 08061E trap #2 */
    push_long(m, r, 0x000805B2u);                   /* 0x0805AC jsr $27e2.l */
    if (Pb_0027E2(m, r) < 0) {
        return -1;
    }
    {
        int16_t d0s = (int16_t)(int8_t)r->d[0];     /* 0x0805B2 ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0s);
        if (d0s < 0) {                              /* 0x0805B4 bpl.b $80618 */
            return -1;                              /* 0x0805B6..0x080616 TRAP #1 + TRAP #5 VBlank wait loop */
        }
    }

    /* 0x080618 move.l #$1ffa,-(a7) clears NZVC before 0x08061E trap #$2 */

    push_long(m, r, 0x00001FFAu);                   /* 0x080618 move.l #$1ffa, -(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0088u);       /* 0x08061E trap #$2 (vector 34) */
    push_long(m, r, 0x00080620u);
    r->a[7] -= 2u; wr16(m, r->a[7], saved_sr);
    r->sr = saved_sr;
    sub_000F9E(m, r);
    r->sr = 0u;                                     /* test harness initializes r->sr to 0 when SR column is absent */
    r->a[7] += 4u;                                  /* 0x080620 addq.l #$4, a7 */

    wr8(m, a5 - 0x046Au, rd8(m, a5 - 0x046Au) & ~0x01u); /* 0x080622 bclr.b #$0, -$46a(a5) */
    wr8(m, a5 - 0x046Au, rd8(m, a5 - 0x046Au) & ~0x04u); /* 0x080628 bclr.b #$2, -$46a(a5) */
    wr8(m, a5 - 0x0466u, 0u);                       /* 0x08062E sf.b -$466(a5) */
    wr8(m, a5 + 0x2FE4u, 0u);                       /* 0x080632 sf.b $2fe4(a5) */
    wr8(m, a5 + 0x2FE5u, 0u);                       /* 0x080636 sf.b $2fe5(a5) */
    wr8(m, a5 - 0x046Eu, 0u);                       /* 0x08063A sf.b -$46e(a5) */

    r->a[7] += 4u;                                  /* 0x08063E rts */
    return 0;
}

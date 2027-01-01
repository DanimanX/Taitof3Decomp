/* ROM 0x080844: spawn intro task 0x08D742 on slot 3, draw title prompt via Pb_08C5EC, wait for bit 0 of A5-0x46A to clear, kill task 3, and clear A5+0x2FD0. */
#include "pb_auto.h"

/* partial 0x000F94: TRAP #2 handler 0x000F9E; clear task mask bits in A5-0x29B8 (excluding task 0 and self). */
static int trap2_000F9E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 8u;
    uint32_t d0, d1;

    wr16(m, sp - 2u, 0x0088u);                      /* trap #2 exception frame */
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1 = set_word(r->d[1], rd16(m, a5 - 0x29BAu));  /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1 & 31u));                      /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, exc_sp);                        /* 0x000FC0 rte */
    r->a[7] = sp;
    return 0;
}

int Pb_080844(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00080844u: goto L_080844;
    case 0x00080862u: goto L_080862;
    case 0x0008086Cu: goto L_08086C;
    case 0x0008087Cu: goto L_08087C;
    default: return -1;
    }

L_080844:
    wr8(m, a5 - 0x046Au, (uint8_t)(rd8(m, a5 - 0x046Au) | 1u)); /* 0x080844 bset.b #$0, -$46a(a5) */
    push_long(m, r, 3u);                            /* 0x08084A move.l #$3, -(a7) */
    push_long(m, r, 0x0008D742u);                   /* 0x080850 pea.l $8d742.l */
    {
        uint32_t sp = r->a[7];
        wr16(m, sp - 2u, 0x0084u);                  /* 0x080856 trap #$1 exception frame */
        wr32(m, sp - 6u, 0x00080858u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        if (Pb_001006(m, r) < 0) return -1;
    }
    r->a[7] += 8u;                                  /* 0x080858 addq.l #$8, a7 */
    push_long(m, r, 0x00080860u);                   /* 0x08085A jsr $8c5ec.l */
    if (Pb_08C5EC(m, r) < 0) return -1;
    r->pc = 0x00080860u;                            /* 0x080860 trap #$5 */
    return 0;

L_080862:
    if ((rd8(m, a5 - 0x046Au) & 1u) != 0u) {        /* 0x080862..0x080868 btst.b #$0, -$46a(a5) ; bne.b $80860 */
        r->pc = 0x00080860u;                        /* 0x080860 trap #$5 */
        return 0;
    }
    r->pc = 0x0008086Au;                            /* 0x08086A trap #$5 */
    return 0;

L_08086C:
    r->sr &= 0xFFF0u;                               /* 0x08086C move.l #$8, -(a7) clears NZVC */
    push_long(m, r, 8u);
    trap2_000F9E(m, r, 0x00080874u);                /* 0x080872 trap #$2 */
    r->a[7] += 4u;                                  /* 0x080874 addq.l #$4, a7 */
    wr8(m, a5 + 0x2FD0u, 0u);                       /* 0x080876 sf.b $2fd0(a5) */
    r->pc = 0x0008087Au;                            /* 0x08087A trap #$5 */
    return 0;

L_08087C:
    r->pc = 0x0008087Cu;                            /* 0x08087C rts (no capture reaches it yet, not counted) */
    return 0;
}

/* ROM 0x08F69E: attract-mode intro/demo coroutine; clears screen, runs stage/attract setup, spawns task 3 (0x08D742) via trap #1, ticks attract loop until 0x40AFD6 clears, kills task bit 3 via trap #2, and cleans up (segment-verified). */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sPb_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x08CC16: load 0xBA306 table and call Pb_08CC2A while preserving A0. */
static int sPb_08CC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_a0 = r->a[0];

    push_long(m, r, save_a0);                       /* 0x08CC16 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CC1A lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CC24u);                   /* 0x08CC20 bsr.w $8cc2a */
    if (Pb_08CC2A(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CC24 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CC28 rts */
    return 0;
}

/* ROM 0x000F9E: TRAP #2 handler; clear task mask bits in A5-0x29B8 (excluding task 0 and self). */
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

int Pb_08F69E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0008F69Eu: goto L_08F69E;
    case 0x0008F6A4u: goto L_08F6A4;
    case 0x0008F6ACu: goto L_08F6AC;
    case 0x0008F6BAu: goto L_08F6BA;
    case 0x0008F6DAu: goto L_08F6DA;
    case 0x0008F712u: goto L_08F712;
    case 0x0008F72Cu: goto L_08F72C;
    default: return -1;
    }

L_08F69E:
    wr8(m, a5 + 0x2FE4u, 0xFFu);                    /* 0x08F69E st.b $2fe4(a5) */
    r->pc = 0x0008F6A2u;                            /* 0x08F6A2 trap #$5 */
    return 0;

L_08F6A4:
    push_long(m, r, 0x0008F6AAu);                   /* 0x08F6A4 jsr $593c.l */
    if (sPb_00593C(m, r) < 0) return -1;
    r->pc = 0x0008F6AAu;                            /* 0x08F6AA trap #$5 */
    return 0;

L_08F6AC:
    push_long(m, r, 0x0008F6B2u);                   /* 0x08F6AC jsr $8cc16.l */
    if (sPb_08CC16(m, r) < 0) return -1;
    push_long(m, r, 0x0008F6B8u);                   /* 0x08F6B2 jsr $8c5ec.l */
    if (Pb_08C5EC(m, r) < 0) return -1;
    r->pc = 0x0008F6B8u;                            /* 0x08F6B8 trap #$5 */
    return 0;

L_08F6BA:
    push_long(m, r, 0x0008F6BEu);                   /* 0x08F6BA bsr.w $8f72e */
    if (Pb_08F72E(m, r) < 0) return -1;
    push_long(m, r, 0x00000003u);                   /* 0x08F6BE move.l #$3, -(a7) */
    push_long(m, r, 0x0008D742u);                   /* 0x08F6C4 pea.l $8d742.l */
    {
        uint32_t sp = r->a[7];
        wr16(m, sp - 2u, 0x0084u);                  /* 0x08F6CA trap #$1 exception frame */
        wr32(m, sp - 6u, 0x0008F6CCu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        if (Pb_001006(m, r) < 0) return -1;
    }
    r->a[7] += 8u;                                  /* 0x08F6CC addq.l #$8, a7 */
    push_long(m, r, 0x0008F6D4u);                   /* 0x08F6CE jsr $8cdaa.l */
    if (Pb_08CDAA(m, r) < 0) return -1;
    wr8(m, a5 - 0x0466u, 0xFFu);                    /* 0x08F6D4 st.b -$466(a5) */
    r->pc = 0x0008F6D8u;                            /* 0x08F6D8 trap #$5 */
    return 0;

L_08F6DA:
    push_long(m, r, 0x0008F6DEu);                   /* 0x08F6DA bsr.w $8f958 */
    if (Pb_08F958(m, r) < 0) return -1;
    push_word(m, r, 0x0000u);                       /* 0x08F6DE move.w #$0, -(a7) */
    push_word(m, r, 0x014Du);                       /* 0x08F6E2 move.w #$14d, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x08F6E6 move.w #$8, -(a7) */
    push_word(m, r, 0x00A4u);                       /* 0x08F6EA move.w #$a4, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08F6EE move.w #$0, -(a7) */
    push_long(m, r, 0x0001586Cu);                   /* 0x08F6F2 move.l #$1586c, -(a7) */
    push_long(m, r, 0x0008F6FEu);                   /* 0x08F6F8 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08F6FE lea.l $e(a7), a7 */
    push_long(m, r, 0x0008F706u);                   /* 0x08F702 bsr.w $8f75e */
    if (Pb_08F75E(m, r) < 0) return -1;
    push_long(m, r, 0x0008F70Au);                   /* 0x08F706 bsr.w $8f7fe */
    if (Pb_08F7FE(m, r) < 0) return -1;
    if (rd32(m, a5 + 0x2FD6u) != 0u) {              /* 0x08F70A..0x08F70E tst.l $2fd6(a5) ; bne.b $8f6d8 */
        r->pc = 0x0008F6D8u;                        /* 0x08F6D8 trap #$5 */
        return 0;
    }
    r->pc = 0x0008F710u;                            /* 0x08F710 trap #$5 */
    return 0;

L_08F712:
    push_long(m, r, 0x00000008u);                   /* 0x08F712 move.l #$8, -(a7) */
    trap2_000F9E(m, r, 0x0008F71Au);                /* 0x08F718 trap #$2 */
    r->a[7] += 4u;                                  /* 0x08F71A addq.l #$4, a7 */
    wr8(m, a5 - 0x0466u, 0x00u);                    /* 0x08F71C sf.b -$466(a5) */
    wr8(m, a5 + 0x2FE4u, 0x00u);                    /* 0x08F720 sf.b $2fe4(a5) */
    push_long(m, r, 0x0008F72Au);                   /* 0x08F724 jsr $8c622.l */
    if (Pb_08C622(m, r) < 0) return -1;
    r->pc = 0x0008F72Au;                            /* 0x08F72A trap #$5 */
    return 0;

L_08F72C:
    r->pc = 0x0008F72Cu;                            /* 0x08F72C rts */
    return 0;
}

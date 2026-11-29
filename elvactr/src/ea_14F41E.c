/* ROM 0x14F41E: dispose of the object passed as the stack argument — run the
 * 0x14FA3C chain walk on it, clear its own long word (0x003B96) and unlink it
 * from the active list (0x0039F0).  A4 is saved/restored around the calls, so
 * the caller's A4 survives; the argument is a plain 4-byte stack slot.
 *
 *   14F41E  link.w A6,#0
 *   14F422  move.l A4,-(A7)
 *   14F424  movea.l $8(A6),A4         ; A4 = the object argument
 *   14F428  jsr 0x14FA3C              ; walk the +0x38 chain
 *   14F42E  jsr 0x3B96                ; clr.l (A4)
 *   14F434  jsr 0x39F0                ; list surgery
 *   14F43A  movea.l (A7)+,A4
 *   14F43C  unlk A6 ; 14F43E rts */
#include "ea_auto.h"

/* ---- 0x0A6954: hand the block at A4+4 back to the A5-0xAE8 free list ---- */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0, a1;

    d0 = rd32(m, a4 + 0x04u);                       /* 0x0A6954 move.l $4(a4),d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x0A6958 beq.b 0x0A6974 */
        r->a[7] += 4u;
        return;
    }
    a1 = d0;                                        /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0x0AE8u);                     /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;
    wr32(m, a0, a1);                                /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a5 - 0x0AE8u, a0);                      /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                         /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                        /* 0x0A696C move.l #0,$4(a4) */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A6974 rts */
}

/* ---- 0x0039F0: unlink the object from the A5-0x60E6 list and park it on
 * the spare chain at A5-0x60EE ---- */
static void s_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0;

    push_long(m, r, r->d[1]);                       /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                       /* 0x0039F4 move.l $34(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x0039F8 bne.b 0x003A0A */
        a0 = d0;                                    /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));   /* 0x003A0C */
        goto l3a12;
    }
    d0 = rd32(m, a4 + 0x38u);                       /* 0x0039FA move.l $38(a4),d0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x60E6u, d0);                      /* 0x0039FE */
    if (d0 == 0u)                                   /* 0x003A02 bne.b 0x003A12 */
        wr32(m, a5 - 0x60E2u, 0u);                  /* 0x003A04 clr.l -$60e2(a5) */

l3a12:
    d0 = rd32(m, a4 + 0x38u);                       /* 0x003A12 move.l $38(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x003A16 beq.b 0x003A22 */
        a0 = d0;                                    /* 0x003A18 movea.l d0,a0 */
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));   /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu) - 4u;                /* 0x003A28 movea.l -$60ee(a5),a0 */
    wr32(m, a0, a4);                                /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a5 - 0x60EEu, a0);                      /* 0x003A2E */
    r->a[0] = a0;
    if (rd32(m, a4 + 0x04u) != 0u) {                /* 0x003A32 tst.l $4(a4) ; beq */
        push_long(m, r, 0x00003A40u);               /* 0x003A3A jsr 0x0A6954 */
        s_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                          /* 0x003A40 subq.w #1,-$60f0(a5) */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    r->d[1] = rd32(m, r->a[7]);                     /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 8u;                                  /* + rts */
}

/* ---- 0x15073C: clear the long the object points at through +0xD6 ---- */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;

    push_long(m, r, r->a[1]);                       /* 0x15073C movem.l d0-d2/a0-a1 */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd32(m, a4 + 0x00D6u) != 0u) {              /* 0x150740 tst.l $d6(a4) ; beq */
        a0 = rd32(m, a4 + 0x00D6u);                 /* 0x150748 */
        wr32(m, a0, 0u);                            /* 0x15074C clr.l (a0) */
        r->a[0] = a0;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                 /* + rts (0x150752) */
}

static void s_14F41E(const f3mem_t *m, f3regs_t *r);
static void s_14FA3C(const f3mem_t *m, f3regs_t *r);

/* ---- 0x14FA3C: walk the A4+0x38 chain and dispose of every node that
 * belongs back to A4 and still has bit 14 of its +0x5E flags set ---- */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;

    if (rd32(m, a4 + 0x0040u) != 0u) {              /* 0x14FA3C tst.l $40(a4) ; beq */
        push_long(m, r, 0x0014FA48u);               /* 0x14FA44 jsr 0x15073C(pc) */
        s_15073C(m, r);
    }
    a0 = rd32(m, a4 + 0x0038u);                     /* 0x14FA4A movea.l $38(a4),a0 */
    r->a[0] = a0;
    for (;;) {
        if (a0 == 0u)                               /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != a4)            /* 0x14FA54 cmpa.l $3c(a0),a4 ; bne */
            break;
        if (rd32(m, a0) == 0u)                      /* 0x14FA5C tst.l (a0) ; beq */
            break;
        if ((rd16(m, a0 + 0x005Eu) & 0x0002u) == 0u) /* 0x14FA62 bftst $5e(a0){14:1} */
            break;
        push_long(m, r, r->a[1]);                   /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        push_long(m, r, a0);
        push_long(m, r, r->d[0]);
        push_long(m, r, a0);                        /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x0014FA76u);               /* 0x14FA72 jsr 0x14F41E(pc) */
        s_14F41E(m, r);
        r->a[7] += 4u;                              /* 0x14FA76 lea $4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        a0 = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        a0 = rd32(m, a0 + 0x0038u);                 /* 0x14FA7E movea.l $38(a0),a0 */
        r->a[0] = a0;
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x14FA84 rts */
}

/* ---- 0x14F41E body (also re-entered by 0x14FA3C, hence the static copy) ---- */
static void s_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = rd32(m, sp + 4u);                /* 0x14F424 movea.l $8(a6),a4 */

    push_long(m, r, r->a[6]);                       /* 0x14F41E link a6,#0 */
    r->a[6] = r->a[7];
    push_long(m, r, r->a[4]);                       /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = arg;
    push_long(m, r, 0x0014F42Cu);                   /* 0x14F428 jsr 0x14FA3C(pc) */
    s_14FA3C(m, r);
    push_long(m, r, 0x0014F434u);                   /* 0x14F42E jsr 0x3B96.l */
    Ea_003B96(m, r);
    push_long(m, r, 0x0014F43Au);                   /* 0x14F434 jsr 0x39F0.l */
    s_0039F0(m, r);
    r->a[4] = rd32(m, r->a[7]);                     /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);                     /* 0x14F43C unlk a6 */
    r->a[7] += 8u;                                  /* + 0x14F43E rts */
}

int Ea_14F41E(const f3mem_t *m, f3regs_t *r)
{
    s_14F41E(m, r);
    return 0;
}

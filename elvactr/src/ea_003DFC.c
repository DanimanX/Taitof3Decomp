/* ROM 0x003DFC: one step of the stage object-list walker. It pushes the
 * walker's scratch D1-D3, runs the object's tick handler long(A4), pops D1-D3,
 * unlinks the object through 0x003F36 when the handler cleared long(A4),
 * follows +0x38 to the next node and repeats; a node whose long(A4) is
 * already 0 is skipped, and the chain end branches back to the task's
 * TRAP #5 at 0x003DE8, where this capture ends:
 *
 *   003DFC  movem.l d1-d3,-(a7)
 *   003E00  a6 = long(A4) ; jsr (a6)
 *   003E04  movem.l (a7)+,d1-d3
 *   003E08  tst.l (A4) ; bne.b 0x3E10
 *   003E0C  bsr.w $3F36                     unlink + free the dead object
 *   003E10  d0 = long($38(A4)) ; beq.b 0x3E1A
 *   003E16  a4 = d0 ; bra.b 0x3DF6          walk the next node
 *   003DF6  tst.l (A4) ; beq.w 0x3E10       skip an already-dead node
 *   003E1A  bra.b 0x3DE8                    TRAP #5 (yield, capture exit)
 *
 * The tick handler is data: the captured pairs pin it to 0x003FF0 (clr.l (a4)
 * ; rts, a self-deleting object) and 0x003E1C (a bare rts, an object that
 * survives). Any other target is an undecompiled handler and reports -1. */
#include "ea_auto.h"

/* 0x003F36: unlink A4 from the A5-0x60BE list, push it on the 0x0A6954
 * per-node free chain, and update the A5-0x60D6/0x60D4 object counters. */
static void s_003f36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, a0;

    wr32(m, sp - 4u, r->d[1]);                     /* 0x003F36 movem.l d1,-(a7) */
    r->a[7] = sp - 4u;

    d0 = rd32(m, a4 + 0x34u);                      /* 0x003F3A move.l $34(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x003F3E bne $3f50 */
        a0 = d0;                                   /* 0x003F50 movea.l d0,a0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));  /* 0x003F52 */
    } else {
        d0 = rd32(m, a4 + 0x38u);                  /* 0x003F40 move.l $38(a4),d0 */
        r->d[0] = d0;
        wr32(m, a5 - 0x60BEu, d0);                 /* 0x003F44 */
        if (d0 != 0u)                              /* 0x003F48 bne $3f58 */
            goto have_next;
        wr32(m, a5 - 0x60BAu, 0u);                 /* 0x003F4A clr.l -$60ba(a5) */
    }

have_next:
    d0 = rd32(m, a4 + 0x38u);                      /* 0x003F58 move.l $38(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x003F5C beq $3f68 */
        a0 = d0;                                   /* 0x003F5E movea.l d0,a0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));  /* 0x003F60 */
    } else {
        wr32(m, a5 - 0x60BAu, rd32(m, a4 + 0x34u));/* 0x003F68 */
    }

    a0 = rd32(m, a5 - 0x60D2u);                    /* 0x003F6E movea.l -$60d2(a5),a0 */
    a0 -= 4u;                                      /* 0x003F72 move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60D2u, a0);                     /* 0x003F74 */
    r->a[0] = a0;

    push_long(m, r, 0x003F7Eu);                    /* 0x003F78 jsr $a6954.l */
    Ea_0A6954(m, r);

    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) - 1u)); /* 0x003F7E */
    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0)          /* 0x003F82 tst.w / bge */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) - 1u)); /* 0x003F88 */

    r->d[1] = rd32(m, r->a[7]);                    /* 0x003F8C movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x003F90 rts */
}

/* 0x003E02 jsr (a6): dispatch the captured tick handlers. */
static int s_tick(const f3mem_t *m, f3regs_t *r, uint32_t a6)
{
    if (a6 == 0x003FF0u) {                         /* clr.l (a4) ; rts */
        push_long(m, r, 0x003E04u);
        return Ea_003FF0(m, r);
    }
    if (a6 == 0x003E1Cu) {                         /* bare rts */
        push_long(m, r, 0x003E04u);
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

/* 0x003DFC..0x003E0C: push D1-D3, run one object's handler, pop them, and
 * unlink the object when the handler cleared long(A4). */
static int s_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;
    uint32_t a6;

    wr32(m, sp + 0u, r->d[1]);                     /* 0x003DFC movem.l d1-d3,-(a7) */
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->d[3]);
    r->a[7] = sp;

    a6 = rd32(m, r->a[4]);                         /* 0x003E00 movea.l (a4),a6 */
    r->a[6] = a6;
    if (s_tick(m, r, a6) < 0)                      /* 0x003E02 jsr (a6) */
        return -1;

    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x003E04 movem.l (a7)+,d1-d3 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    if (rd32(m, r->a[4]) == 0u) {                  /* 0x003E08 tst.l (a4) / bne */
        push_long(m, r, 0x003E10u);                /* 0x003E0C bsr.w $3f36 */
        s_003f36(m, r);
    }
    return 0;
}

int Ea_003DFC(const f3mem_t *m, f3regs_t *r)
{
    /* Entered at 0x003DFC, so the first object skips the 0x3DF6 test. */
    if (s_step(m, r) < 0)
        return -1;

    for (;;) {
        r->d[0] = rd32(m, r->a[4] + 0x38u);        /* 0x003E10 move.l $38(a4),d0 */
        if (r->d[0] == 0u)                         /* 0x003E14 beq $3e1a */
            return 0;                              /* 0x003E1A bra $3de8 (TRAP #5) */
        r->a[4] = r->d[0];                         /* 0x003E16 movea.l d0,a4 */
        /* 0x003E18 bra $3df6 */
        if (rd32(m, r->a[4]) == 0u)                /* 0x003DF6 tst.l (a4) / beq.w */
            continue;                              /* dead node -> 0x003E10 */
        if (s_step(m, r) < 0)                      /* 0x003DFC */
            return -1;
    }
}

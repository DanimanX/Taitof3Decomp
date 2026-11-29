/* ROM 0x003E00: one object of the stage object list, entered from the walker
 * at 0x003DFC..0x003DF6. The caller has pushed D1-D3, so the body pops them,
 * runs the object's tick handler at long(A4), unlinks the object when its
 * handler cleared long(A4), and advances to the next node:
 *
 *   003E00  a6 = long(a4) ; jsr (a6)          object tick handler
 *   003E04  movem.l (a7)+,d1-d3               restore the walker's scratch regs
 *   003E08  tst.l (a4) ; bne 0x3e10           handler cleared it -> dead
 *   003E0C  bsr $3f36                         unlink + free the object
 *   003E10  d0 = long($38(a4)) ; beq 0x3e1a   next node
 *   003E16  a4 = d0 ; bra 0x3df6              walk the next object
 *   003E1A  bra 0x3de8                        back to the task's TRAP #5
 *
 * The tick handler is data (the first long of the object record): the captured
 * pairs pin it to 0x003FF0 (clr.l (a4) ; rts, a self-deleting object) and to
 * 0x003E1C (a bare rts, an object that survives). Both are dispatched below;
 * any other target would be an undecompiled handler and reports -1. The next
 * node is zero in both captures, so 0x3DF6 (the walker, outside this function)
 * is not entered. */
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

int Ea_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6;

    uint32_t sp = r->a[7];

    a6 = rd32(m, a4);                              /* 0x003E00 movea.l (a4),a6 */
    r->a[6] = a6;
    /* 0x003E02 jsr (a6): dispatch the captured tick handlers */
    if (a6 == 0x003FF0u) {
        push_long(m, r, 0x003E04u);
        Ea_003FF0(m, r);
    } else if (a6 == 0x003E1Cu) {
        push_long(m, r, 0x003E04u);                /* bare rts */
        r->a[7] += 4u;
    } else {
        return -1;
    }

    /* 0x003E04 movem.l (a7)+,d1-d3: the walker pushed them before 0x003E00 */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;

    if (rd32(m, a4) == 0u) {                       /* 0x003E08 tst.l / bne */
        push_long(m, r, 0x003E10u);                /* 0x003E0C bsr.w $3f36 */
        s_003f36(m, r);
    }

    r->d[0] = rd32(m, a4 + 0x38u);                 /* 0x003E10 move.l $38(a4),d0 */
    if (r->d[0] != 0u)                             /* 0x003E14 beq $3e1a */
        return -1;                                 /* 0x003E16 a4 = d0 ; bra $3df6 */

    /* 0x003E1A bra.b $3de8: back to the task's TRAP #5 (capture exit). */
    return 0;
}

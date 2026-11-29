/* ROM 0x0A421A: start the eight stage/script tasks through this ROM's TRAP #1
 * handler (0x1420), pushing the slot id first and the entry point on top, in
 * the order 4/0xBE218, 5/0x3DD4, 6/0x3834, 3/0xC5704, 7/0x14941C,
 * 0xA/0xA667E, 8/0xB9398, 2/0x13283C, each followed by addq.l #$8,a7. D0 ends
 * up holding the slot the last create used.
 *
 *   0A421A  move.l #4,-(A7) ; pea $BE218 ; trap #1 ; addq.l #8,A7
 *   0A422A  ... and the same for the other seven pairs, then rts. */
#include "ea_auto.h"

/* ROM 0x1420, this ROM's TRAP #1: claim a free task slot from the mask at
 * A5-0x7D0C (the argument at A7+0x1C is the wanted id: 0 = first free,
 * >= 0x10 = highest free), clear its A5-0x7C80 word, set its status at
 * A5-0x7D00+4*id to (current id << 16), then build a context on the stack top
 * from the ROM table 0x1910 (d0-d7/a0-a6 of the caller with d0 = the new slot,
 * SR 0x2000, the entry PC, a zero frame word, the 0x13F2 task exit and the
 * caller's stack argument) and store its SP at A5-0x7D50+4*id. D0 = the slot
 * used, 0 when none was free; A7 is back at the caller's frame. */
static void trap01_create(const f3mem_t *m, f3regs_t *r, uint32_t id, uint32_t entry)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0 = id, d6, d7, a0, base;
    uint32_t mask = rd32(m, a5 - 0x7D0Cu);          /* 0x1428/0x142C */

    wr32(m, sp - 8u, entry);                        /* pea.l entry */
    wr32(m, sp - 4u, id);                           /* move.l #id,-(a7) */

    if (d0 == 0u) {                                 /* 0x1432 bne.b $1444 */
        for (;;) {                                  /* 0x1434 btst.l d0,d6 */
            if ((mask & (1u << (d0 & 31u))) == 0u)
                break;                              /* 0x1436 beq.b $1458 */
            d0 = (uint16_t)(d0 + 1u);               /* 0x1438 addq.w #$1,d0 */
            if ((uint16_t)d0 >= 0x10u) {            /* 0x143A/0x143E bcs */
                r->d[0] = 0u;                       /* 0x1440 moveq #$0,d0 */
                return;                             /* 0x1442 bra $14be */
            }
        }
    } else if ((uint16_t)d0 < 0x10u) {              /* 0x1444/0x1448 bcs */
        /* use the slot as asked */
    } else {                                        /* 0x144A moveq #$f,d0 */
        uint16_t d = 0x000Fu;
        while (mask & (1u << (d & 31u))) {          /* 0x144C btst.l d0,d6 */
            uint16_t prev = d;                      /* 0x1450 dbra d0,$144c */
            d = (uint16_t)(d - 1u);
            if (prev == 0u) {
                r->d[0] = 0u;                       /* 0x1454 moveq #$0,d0 */
                return;                             /* 0x1456 bra $14be */
            }
        }
        d0 = d;
    }

    /* 0x1458 move.w d0,d7 ; 0x145A bset.b d7,d6 ; 0x145C beq.b $1462 */
    d7 = (uint16_t)d0;
    if (mask & (1u << (d7 & 31u))) {                /* the bit was already set */
        r->d[0] = 0u;                               /* 0x145E moveq #$0,d0 */
        return;                                     /* 0x1460 bra $14be */
    }
    d6 = mask | (1u << (d7 & 31u));
    wr32(m, a5 - 0x7D0Cu, d6);                      /* 0x1462 move.l d6,(a1) */

    a0 = a5 - 0x7C80u;                              /* 0x1464 lea.l -$7c80(a5),a0 */
    d7 = (uint16_t)(d7 << 1);                       /* 0x1468 add.w d7,d7 */
    if ((uint16_t)d7 < 0x20u)                       /* 0x146A cmpi.w #$20,d7 */
        wr16(m, a0 + d7, 0xFFFFu);                  /* 0x1470 move.w #$ffff,(a0,d7.w) */
    d7 = (uint16_t)(d7 << 1);                       /* 0x1476 add.w d7,d7 */
    wr32(m, a5 - 0x7D00u + d7,                      /* 0x1478..0x1480 */
         (uint32_t)rd16(m, a5 - 0x7D0Eu) << 16);
    base = rd32(m, 0x1910u + d7);                   /* 0x1484/0x1488 table of stack tops */

    /* 0x148C..0x14B2: the context, built downward from the stack top */
    wr32(m, base - 4u, rd32(m, sp));                /* 0x148C the caller's stack argument */
    wr32(m, base - 8u, 0x000013F2u);                /* 0x1490 the TRAP #3 task exit */
    wr16(m, base - 10u, 0u);                        /* 0x1496 clr.w -(a1) */
    wr32(m, base - 14u, entry);                     /* 0x1498 the task entry point */
    wr16(m, base - 16u, 0x2000u);                   /* 0x149C move.w #$2000,-(a1) */
    wr32(m, base - 36u, r->a[2]);                   /* 0x14A0 movem.l a2-a6,-(a1) */
    wr32(m, base - 32u, r->a[3]);
    wr32(m, base - 28u, r->a[4]);
    wr32(m, base - 24u, r->a[5]);
    wr32(m, base - 20u, r->a[6]);
    wr32(m, base - 40u, r->a[1]);                   /* 0x14A4 move.l $c(a7),-(a1) */
    wr32(m, base - 44u, r->a[0]);                   /* 0x14A8 move.l $8(a7),-(a1) */
    wr32(m, base - 48u, r->d[7]);                   /* 0x14AC move.l $4(a7),-(a1) */
    wr32(m, base - 52u, r->d[6]);                   /* 0x14B0 move.l (a7),-(a1) */
    wr32(m, base - 76u, d0);                        /* 0x14B2 movem.l d0-d5,-(a1) */
    wr32(m, base - 72u, r->d[1]);
    wr32(m, base - 68u, r->d[2]);
    wr32(m, base - 64u, r->d[3]);
    wr32(m, base - 60u, r->d[4]);
    wr32(m, base - 56u, r->d[5]);
    wr32(m, a5 - 0x7D50u + d7, base - 76u);         /* 0x14B6/0x14BA move.l a1,(a0,d7.w) */

    r->d[0] = d0;                                   /* the slot id is left in D0 */
}

int Ea_0A421A(const f3mem_t *m, f3regs_t *r)
{
    trap01_create(m, r, 4u, 0x000BE218u);           /* 0x0A421A..0x0A4228 */
    trap01_create(m, r, 5u, 0x00003DD4u);           /* 0x0A422A..0x0A4238 */
    trap01_create(m, r, 6u, 0x00003834u);           /* 0x0A423A..0x0A4248 */
    trap01_create(m, r, 3u, 0x000C5704u);           /* 0x0A424A..0x0A4258 */
    trap01_create(m, r, 7u, 0x0014941Cu);           /* 0x0A425A..0x0A4268 */
    trap01_create(m, r, 0xAu, 0x000A667Eu);         /* 0x0A426A..0x0A4278 */
    trap01_create(m, r, 8u, 0x000B9398u);           /* 0x0A427A..0x0A4288 */
    trap01_create(m, r, 2u, 0x0013283Cu);           /* 0x0A428A..0x0A4298 */
    r->a[7] += 4u;                                  /* 0x0A429A rts */
    return 0;
}

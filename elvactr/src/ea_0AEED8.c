/* ROM 0x0AEED8: refresh the actor's ground probe (0x04466) and return in D0.w
 * whether the foot point (+0x46, -8 facing left / +8 facing right) is past the
 * left edge 0xC0(a4) or the top edge 0xC2(a4) of the box the probe found:
 *
 *   0AEED8  jsr $4466.w                     (probe; fills A4+0xBE/0xC0..0xC6)
 *   0AEEDC  d0 = word 0x46(a4)
 *   0AEEE0  tst.w 0xAC(a4) ; bne 0AEEF6
 *   0AEEE6  d0 -= 8 ; d1 = word 0xC4(a4) ; d0 -= word 0xC0(a4) ; bgt -> 0
 *   0AEEF6  d0 += 8 ; d1 = word 0xC6(a4) ; d0 -= word 0xC2(a4) ; blt -> 0
 *   0AEF02  d0.w = 0xFFFF ; rts             (blocked)
 *   0AEF08  d0.w = 0 ; rts
 *
 * Same family as 0x0B030A / 0x0A832A (only the probe bias differs). */
#include "ea_auto.h"

/* ROM 0x0456E: probe (D0.w = 0x46(a4), D1.w = 0x4A(a4) - 0x28) through
 * 0x0BDB38, then pop the rewritten key word into D0 and the record pointer
 * into A0. The 3 pushed words ARE the lookup's result buffer. */
static void h_0456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));       /* 0x00456E */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));       /* 0x004572 */
    d2 = set_word(r->d[2], (uint16_t)d1);              /* 0x004576 move.w d1,d2 */
    d1 = set_word(d1, (uint16_t)(d1 - 0x0028u));       /* 0x004578 subi.w #$28,d1 */
    d2 = set_word(d2, (uint16_t)(d2 - 2u));            /* 0x00457C subq.w #2,d2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                     /* 0x00457E */
    push_word(m, r, (uint16_t)d1);                     /* 0x004580 */
    push_word(m, r, (uint16_t)d0);                     /* 0x004582 */
    push_long(m, r, 0x00458Au);                        /* 0x004584 jsr $bdb38.l */
    Ea_0BDB38(m, r);
    r->d[0] = (uint16_t)rd16(m, r->a[7]);              /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                        /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 8u;                                     /* pops + rts */
}

/* ROM 0x04590: same probe with 0x0BDD0E (the 0x34/0x3C box slots). */
static void h_04590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));       /* 0x004590 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));       /* 0x004594 */
    d2 = set_word(r->d[2], (uint16_t)d1);              /* 0x004598 move.w d1,d2 */
    d1 = set_word(d1, (uint16_t)(d1 - 0x0028u));       /* 0x00459A */
    d2 = set_word(d2, (uint16_t)(d2 - 2u));            /* 0x00459E */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                     /* 0x0045A0 */
    push_word(m, r, (uint16_t)d1);                     /* 0x0045A2 */
    push_word(m, r, (uint16_t)d0);                     /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                        /* 0x0045A6 jsr $bdd0e.l */
    Ea_0BDD0E(m, r);
    r->d[0] = (uint16_t)rd16(m, r->a[7]);              /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                        /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 8u;                                     /* pops + rts */
}

/* ROM 0x04466: probe the ground under (0x46(a4), 0x4A(a4)-8), latch the found
 * box into 0xBE/0xC0..0xC6, nudge 0x4A towards the found surface by 0x18000
 * (down) or 0x10000 (up), then widen that box with the two side probes. */
static void h_04466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t a0;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));       /* 0x004466 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));       /* 0x00446A */
    d1 = set_word(d1, (uint16_t)(d1 - 0x0008u));       /* 0x004472 addi.w #$fff8 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x00447Cu);                        /* 0x004476 jsr $bd9f2.l */
    Ea_0BD9F2(m, r);

    a0 = r->a[0];
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);            /* 0x00447C */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 0x00u));          /* 0x004480 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 0x02u));          /* 0x004484 */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 0x04u));          /* 0x00448A */
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 0x06u));          /* 0x004490 */

    if ((int16_t)rd16(m, a4 + 0x4Au) == (int16_t)(uint16_t)r->d[0]) { /* 0x004496 beq */
        /* same surface: no nudge (0x0044B0) */
    } else if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au)) {
        wr32(m, a4 + 0x4Au,                           /* 0x0044A8 subi.l #$10000 */
             rd32(m, a4 + 0x4Au) - 0x00010000u);
    } else {
        wr32(m, a4 + 0x4Au,                           /* 0x00449E addi.l #$18000 */
             rd32(m, a4 + 0x4Au) + 0x00018000u);
    }

    push_long(m, r, r->d[0]);                          /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                        /* 0x0044B4 bsr $456e */
    h_0456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u)) /* 0x0044B8 ble */
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);        /* 0x0044BE */

    push_long(m, r, 0x0044C2u);                        /* 0x0044C2 bsr $4590 */
    h_04590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u)) /* 0x0044C6 bge */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);        /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                        /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                     /* pops + rts */
}

int Ea_0AEED8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0;

    push_long(m, r, 0x0AEEDCu);                        /* 0x0AEED8 jsr $4466.w */
    h_04466(m, r);

    d0 = (int16_t)rd16(m, a4 + 0x46u);                 /* 0x0AEEDC move.w $46(a4),d0 */
    if (rd16(m, a4 + 0xACu) == 0u) {                   /* 0x0AEEE0 tst.w $ac(a4) */
        d0 = (int16_t)(uint16_t)(d0 - 8);              /* 0x0AEEE6 addi.w #$fff8 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC4u)); /* 0x0AEEEA */
        if (d0 > (int16_t)rd16(m, a4 + 0xC0u))         /* 0x0AEEEE sub.w ; bgt */
            goto zero;
    } else {
        d0 = (int16_t)(uint16_t)(d0 + 8);              /* 0x0AEEF6 addq.w #8 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC6u)); /* 0x0AEEF8 */
        if (d0 < (int16_t)rd16(m, a4 + 0xC2u))         /* 0x0AEEFC sub.w ; blt */
            goto zero;
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);              /* 0x0AEF02 move.w #$ffff,d0 */
    r->a[7] += 4u;                                     /* 0x0AEF06 rts */
    return 0;

zero:
    r->d[0] = set_word(r->d[0], 0u);                   /* 0x0AEF08 clr.w d0 */
    r->a[7] += 4u;                                     /* 0x0AEF0A rts */
    return 0;
}

/* ROM 0x0A832A: refresh the actor's ground probe (0x04466) and return in D0.w
 * whether the actor's foot point (+0x46 with the -6/+6 probe bias) is past the
 * left (-0xC0) or top (-0xC2) edge of the box the probe found:
 *
 *   0B030A  jsr $4466.w                     (probe; fills A4+0xBE/0xC0..0xC6)
 *   0A832E  d0 = word 0x46(a4)              (x)
 *   0A8332  tst.w 0xAC(a4) ; bne 0A8348     (facing)
 *   0A8338  d0 -= 6 ; d1 = word 0xC4(a4) ; d0 -= word 0xC0(a4) ; bgt -> 0 (ok)
 *   0A8348  d0 += 6 ; d1 = word 0xC6(a4) ; d0 -= word 0xC2(a4) ; blt -> 0 (ok)
 *   0A8354  d0.w = 0xFFFF ; rts             (blocked)
 *   0A835A  d0.w = 0 ; rts
 *
 * 0x0AEED8, 0x0A832A, 0x0A6ACE and 0x0AF0E8 are siblings of the same object
 * family (+0x46/+0x4A = position, +0xAC = facing, +0xBE..+0xC6 = probe box). */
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

int Ea_0A832A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0;

    push_long(m, r, 0x0A832Eu);                        /* 0x0A832A jsr $4466.w */
    h_04466(m, r);

    d0 = (int16_t)rd16(m, a4 + 0x46u);                 /* 0x0A832E move.w $46(a4),d0 */
    if (rd16(m, a4 + 0xACu) == 0u) {                   /* 0x0A8332 tst.w $ac(a4) */
        d0 = (int16_t)(uint16_t)(d0 - 6);              /* 0x0A8338 addi.w #$fffa */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC4u)); /* 0x0A833C */
        if (d0 > (int16_t)rd16(m, a4 + 0xC0u)) {          /* 0x0A8340 sub.w ; bgt */
            r->d[0] = set_word(r->d[0], 0u);           /* 0x0A835A clr.w d0 */
            r->a[7] += 4u;
            return 0;
        }
    } else {
        d0 = (int16_t)(uint16_t)(d0 + 6);              /* 0x0A8348 addq.w #6 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC6u)); /* 0x0A834A */
        if (d0 < (int16_t)rd16(m, a4 + 0xC2u)) {          /* 0x0A834E sub.w ; blt */
            r->d[0] = set_word(r->d[0], 0u);           /* 0x0A835A clr.w d0 */
            r->a[7] += 4u;
            return 0;
        }
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);              /* 0x0A8354 move.w #$ffff,d0 */
    r->a[7] += 4u;                                     /* 0x0A8358 rts */
    return 0;
}

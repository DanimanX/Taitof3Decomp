/* ROM 0x08A1AC: open test sub-menu if bit 6 of A5-0x6AB is set, draw/poll menu 08A282 via Pb_005F96/Pb_006088, and dispatch selected submenu. */
#include "pb_auto.h"

/* partial 0x08A246: initialize scroll loop counter D0.w=5 and yield at 08A24A trap #$5. */
static int sub_08A246(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = set_word(r->d[0], 0x0005u);           /* 0x08A246 move.w #$5, d0 */
    r->pc = 0x0008A24Au;                            /* 0x08A24A trap #$5 */
    return 0;
}

static void do_trap8(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x00A0u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    Pb_0011EC(m, r);
}

static int do_trap5(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_08A1AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0;
    int rc;

    switch (r->pc) {
    case 0x0008A1C4u: goto L_08A1C4;
    case 0x0008A1C6u: goto L_08A1C6;
    case 0x0008A214u: goto L_08A214;
    default: break;
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x40u) == 0u) {     /* 0x08A1AC btst.b #$6, -$6ab(a5) ; 0x08A1B2 beq.w $8a244 */
        r->sr |= 0x0004u;
        r->pc = 0x0008A244u;
        return 0;
    }
    r->sr &= ~0x0004u;

    r->sr &= ~0x000Fu;                              /* 0x08A1B6 move.l #$fffe, -(a7) clears N,Z,V,C */
    push_long(m, r, 0x0000FFFEu);
    do_trap8(m, r, 0x0008A1BEu);                    /* 0x08A1BC trap #$8 */
    r->a[7] += 4u;                                  /* 0x08A1BE addq.l #$4, a7 */

    push_long(m, r, 0x0008A1C4u);                   /* 0x08A1C0 bsr.w $8a246 */
    return sub_08A246(m, r);

L_08A1C4:
    return do_trap5(m, r, 0x0008A1C6u);             /* 0x08A1C4 trap #$5 */

L_08A1C6:
    a0 = rd32(m, a5 - 0x0422u);                     /* 0x08A1C6 movea.l -$422(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x08A1CA move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x08A1CC move.w #$6, -(a7) */
    push_word(m, r, 0x0004u);                       /* 0x08A1D0 move.w #$4, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x08A1D4 move.w #$12, -(a7) */
    push_long(m, r, 0x0008A1DEu);                   /* 0x08A1D8 jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x08A1DE lea.l $a(a7), a7 */

    push_long(m, r, 0x0008A282u);                   /* 0x08A1E2 move.l #$8a282, -(a7) */
    push_long(m, r, a0);                            /* 0x08A1E8 move.l a0, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x08A1EA move.w #$5, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x08A1EE move.w #$8, -(a7) */
    push_word(m, r, 0x0002u);                       /* 0x08A1F2 move.w #$2, -(a7) */
    push_long(m, r, 0x0008A1FCu);                   /* 0x08A1F6 jsr $6088.l */
    if ((rc = Pb_006088(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x08A1FC lea.l $e(a7), a7 */

    d0 = r->d[0];                                   /* 0x08A200 tst.l d0 */
    if ((int32_t)d0 < 0) {                          /* 0x08A202 bmi.w $8a222 */
        r->pc = 0x0008A222u;
        return 0;
    }
    if (d0 == 0u) {                                 /* 0x08A206 beq.b $8a1c4 */
        r->sr = (r->sr & ~0x001Fu) | 0x0004u;       /* Pb_006088 cleared X; tst.l d0 sets Z=1 */
        goto L_08A1C4;
    }

    wr32(m, a5 - 0x0422u, rd32(m, a5 - 0x0422u) + 4u); /* 0x08A208 addq.l #$4, -$422(a5) */
    r->a[1] = rd32(m, a5 - 0x0422u);                /* 0x08A20C movea.l -$422(a5), a1 */
    r->a[0] = d0;                                   /* 0x08A210 movea.l d0, a0 */
    push_long(m, r, 0x0008A214u);                   /* 0x08A212 jsr (a0) */
    r->pc = d0;
    return 0;

L_08A214:
    {
        uint32_t old_v = rd32(m, a5 - 0x0422u);
        uint32_t new_v = old_v - 4u;
        uint16_t sr = r->sr & ~0x001Fu;

        wr32(m, a5 - 0x0422u, new_v);               /* 0x08A214 subq.l #$4, -$422(a5) */
        if (old_v < 4u) sr |= 0x0011u;
        if (((old_v ^ 4u) & (old_v ^ new_v) & 0x80000000u) != 0u) sr |= 0x0002u;
        if (new_v == 0u) sr |= 0x0004u;
        if ((new_v & 0x80000000u) != 0u) sr |= 0x0008u;
        r->sr = sr;
    }
    goto L_08A1C4;                                  /* 0x08A218 bra.b $8a1c4 */
}

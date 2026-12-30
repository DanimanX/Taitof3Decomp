/* ROM 0x09385E: spawn burst of 0x093E8C sprite objects from A4 velocity/count fields using PRNG 0x000F1E and Pb_08A49C. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                     /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E8C. */
static int sub_08A49C_093E8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x00093E8Cu) {
                if (Pb_093E8C(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_09385E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    for (;;) {
        uint32_t d0_saved = r->d[0];
        uint32_t d2, d3;
        int16_t rem;

        push_long(m, r, d0_saved);                  /* 0x09385E movem.l d0, -(a7) */

        push_long(m, r, 0x00093868u);               /* 0x093862 jsr $f1e.l */
        sub_000F1E(m, r);
        d2 = r->d[0] & 0x0000F000u;                 /* 0x093868..0x09386E andi.l #$f000, d0 ; move.l d0, d2 */
        r->d[2] = d2;

        push_long(m, r, 0x00093876u);               /* 0x093870 jsr $f1e.l */
        sub_000F1E(m, r);
        d3 = r->d[0] & 0x0000F000u;                 /* 0x093876..0x09387C andi.l #$f000, d0 ; move.l d0, d3 */
        r->d[3] = d3;

        r->d[0] = rd32(m, r->a[7]);                 /* 0x09387E movem.l (a7)+, d0 */
        r->a[7] += 4u;

        if ((int32_t)rd32(m, a4 + 0x18u) < 0) {     /* 0x093882..0x093886 tst.l $18(a4) ; bpl.b $9388a */
            d2 = (uint32_t)(-(int32_t)d2);          /* 0x093888 neg.l d2 */
        }
        d2 += rd32(m, a4 + 0x18u);                  /* 0x09388A add.l $18(a4), d2 */
        r->d[2] = d2;

        d3 = (uint32_t)(-(int32_t)d3);              /* 0x09388E neg.l d3 */
        d3 += rd32(m, a4 + 0x1Cu);                  /* 0x093890 add.l $1c(a4), d3 */
        r->d[3] = d3;

        push_long(m, r, 0x00093E8Cu);               /* 0x093894 move.l #$93e8c, -(a7) */
        push_long(m, r, 0x000938A0u);               /* 0x09389A jsr $8a49c.l */
        rc = sub_08A49C_093E8C(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x0938A0 addq.w #$4, a7 */

        r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 1u)); /* 0x0938A2 addq.w #$1, d5 */
        r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + rd16(m, a4 + 0x26u))); /* 0x0938A4 add.w $26(a4), d7 */

        rem = (int16_t)(rd16(m, a4 + 0x28u) - 1u);  /* 0x0938A8 subq.w #$1, $28(a4) */
        wr16(m, a4 + 0x28u, (uint16_t)rem);
        if (rem < 0) {                              /* 0x0938AC bpl.b $9385e */
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0938AE rts */
    return 0;
}

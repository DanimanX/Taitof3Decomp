/* ROM 0x0C416C: sweep the D0+1 long entries of the list at A1 for objects
 * close to the probe point (D4,D5): skip null/negative entries, entries whose
 * byte at +0x1E is set and A2 itself, then keep those whose +0x08/+0x0C
 * position lies within +-4 of the probe (cmp2.w against the word pair at
 * 0x0C41A8). A kept object is unhooked: the list slot, its +0x04 long and its
 * type word are cleared. */
#include "ea_auto.h"

/* cmp2.w <pair at addr>,v: v inside the signed window [word0, word1]. */
static int c2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t x = (int16_t)v;

    return x >= lo && x <= hi;
}

int Ea_0C416C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3];
    const uint32_t d4 = r->d[4], d5 = r->d[5];

    for (;;) {
        uint16_t count;

        d2 = rd32(m, a1);                            /* 0x0C416C move.l (a1)+,d2 */
        a1 += 4u;
        if ((int32_t)d2 <= 0)                        /* 0x0C416E ble.b $c41a2 */
            goto L_0C41A2;
        a0 = d2;                                     /* 0x0C4170 movea.l d2,a0 */
        if (rd8(m, a0 + 0x001Eu) != 0u)              /* 0x0C4172 tst.b ; bne */
            goto L_0C41A2;
        if (a2 == a0)                                /* 0x0C4178 cmpa.l a0,a2 ; beq */
            goto L_0C41A2;

        d2 = set_word(d2, rd16(m, a0 + 0x0008u));    /* 0x0C417C */
        d3 = set_word(d3, rd16(m, a0 + 0x000Cu));    /* 0x0C4180 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d4)); /* 0x0C4184 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d5)); /* 0x0C4186 */
        if (!c2_in(m, 0x000C41A8u, (uint16_t)d2))    /* 0x0C4188 bcs.b */
            goto L_0C41A2;
        if (!c2_in(m, 0x000C41A8u, (uint16_t)d3))    /* 0x0C4190 bcs.b */
            goto L_0C41A2;

        wr32(m, a1 - 4u, 0u);                        /* 0x0C4198 clr.l -$4(a1) */
        wr32(m, a0 + 0x0004u, 0u);                   /* 0x0C419C clr.l $4(a0) */
        wr16(m, a0, 0u);                             /* 0x0C41A0 clr.w (a0) */

L_0C41A2:
        count = (uint16_t)d0;                        /* 0x0C41A2 dbra d0 */
        d0 = set_word(d0, (uint16_t)(count - 1u));
        if (count == 0u)
            break;
    }

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                   /* 0x0C41A6 rts */
    return 0;
}

/* ROM 0x05382A: tick all 8 particle slots at A4+0x80..0x15F, step their frame
 * scripts, integrate velocity, emit sprites via 0x02A04E, and clear off-screen
 * or ended slots. Returns active on-screen count in D6.w. */
#include "gl_auto.h"

int Gl_05382A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d7 = 7u;

    r->a[3] = a4 + 0x80u;                       /* 0x05382A lea.l $80(a4), a3 */
    r->d[7] = 7u;                               /* 0x05382E moveq #$7, d7 */
    r->d[6] = 0u;                               /* 0x053830 moveq #$0, d6 */

    for (;;) {
        uint32_t a3 = r->a[3];
        uint32_t v;
        uint16_t w;

        if (rd16(m, a3) == 0u)                  /* 0x053832 tst.w (a3) ; beq.w $538c8 */
            goto clear_slot;

        w = (uint16_t)(rd16(m, a3 + 8u) - 1u);  /* 0x053838 subq.w #$1, $8(a3) ; bpl.b $53852 */
        wr16(m, a3 + 8u, w);
        if ((int16_t)w < 0) {
            uint32_t a0 = rd32(m, a3);          /* 0x05383E movea.l (a3), a0 */
            w = rd16(m, a0);                    /* 0x053840 move.w (a0)+, $8(a3) */
            a0 += 2u;
            wr16(m, a3 + 8u, w);
            r->a[0] = a0;
            if ((int16_t)w < 0)                 /* 0x053844 bmi.w $538c8 */
                goto clear_slot;
            wr8(m, a3 + 0x0Au, rd8(m, a0++));   /* 0x053848 move.b (a0)+, $a(a3) */
            wr8(m, a3 + 0x0Bu, rd8(m, a0++));   /* 0x05384C move.b (a0)+, $b(a3) */
            r->a[0] = a0;
            wr32(m, a3, a0);                    /* 0x053850 move.l a0, (a3) */
        }

        /* 0x053852..0x053860 */
        v = rd32(m, a3 + 0x0Cu);
        v -= (uint32_t)((int32_t)v >> 5);
        wr32(m, a3 + 0x0Cu, v);
        wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + v);

        /* 0x053864..0x05387C */
        v = rd32(m, a5 - 0x294Cu) - 0x1C0u - rd32(m, a3 + 0x10u);
        v = rd32(m, a3 + 0x10u) + (uint32_t)((int32_t)v >> 3);
        wr32(m, a3 + 0x10u, v);
        wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) + v);

        /* 0x053880..0x0538AC */
        r->d[0] = rd32(m, a3 + 0x14u);
        r->d[1] = rd32(m, a3 + 0x18u);
        r->d[2] = rd32(m, a4 + 0x70u);
        r->d[3] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a4 + 0x40u) + 0x0Au);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Au);
        r->d[5] = (uint32_t)rd8(m, a3 + 0x0Bu);
        r->a[0] = rd32(m, a3 + 4u);

        push_long(m, r, r->d[7]);               /* 0x0538A2 movem.l d6-d7, -(a7) */
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x000538ACu);           /* 0x0538A6 jsr $2a04e.l */
        if (Gl_02A04E(m, r) < 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u; /* 0x0538AC movem.l (a7)+, d6-d7 */
        r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;

        /* 0x0538B0..0x0538C4 */
        w = (uint16_t)((uint16_t)r->d[0] + 0x0080u);
        r->d[0] = set_word(r->d[0], w);
        if (w > 0x0100u)
            goto clear_slot;
        w = (uint16_t)((uint16_t)r->d[1] + 0x00B0u);
        r->d[1] = set_word(r->d[1], w);
        if (w > 0x0160u)
            goto clear_slot;

        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));
        goto next_slot;

    clear_slot:
        wr16(m, a3, 0u);                        /* 0x0538C8 clr.w (a3) */

    next_slot:
        r->a[3] += 0x1Cu;                       /* 0x0538CA lea.l $1c(a3), a3 */
        d7 = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x0538CE dbra d7, $53832 */
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;                              /* 0x0538D2 tst.w d6 ; 0x0538D4 rts */
    return 0;
}

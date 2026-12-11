/* ROM 0x0014A6: task scheduler loop; save caller SP to 0x413004, scan task slots 0x410000..0x412FFE, and dispatch the next runnable task (or resume caller if none). */
#include "gl_auto.h"

int Gl_0014A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    r->sr |= 0x0700u;                                    /* 0x0014A6 ori.w #$700, sr */
    wr32(m, 0x00413004u, r->a[7]);                       /* 0x0014AA move.l a7, $413004.l */
    a6 = 0x00410000u;                                    /* 0x0014B0 lea.l $410000.l, a6 */

    for (;;) {
        uint16_t d1w = rd16(m, a6);                      /* 0x0014B6 move.w (a6)+, d1 */
        a6 += 2u;
        r->d[1] = set_word(r->d[1], d1w);

        if ((d1w & 0x8000u) != 0u) {                     /* 0x0014B8 bpl.w $1512 */
            uint16_t next_d1w;
            r->a[7] = rd32(m, a6);                       /* 0x0014BC movea.l (a6), a7 */
            next_d1w = (uint16_t)(d1w + 1u);             /* 0x0014BE addq.w #$1, d1 */
            r->d[1] = set_word(r->d[1], next_d1w);

            if (d1w == 0xFFFFu) {                        /* 0x0014C0 bcc.b $14da (C=1 only when d1w == 0xFFFF) */
                uint16_t rem = (uint16_t)(rd16(m, r->a[7] + 0x40u) - 1u); /* 0x0014C2 subq.w #$1, $40(a7) */
                wr16(m, r->a[7] + 0x40u, rem);
                if (rem == 0u) {                         /* 0x0014C6 bne.w $1512 */
                    /* 0x0014CA..0x0014D8 (no capture reaches it yet, not counted) */
                    wr32(m, 0x00413000u, a6);
                    break;
                }
            } else {
                wr32(m, 0x00413000u, a6);                /* 0x0014DA move.l a6, $413000.l */
                wr16(m, a6 + 6u, 0u);                    /* 0x0014E0 clr.w $6(a6) */
                a6 -= 2u;                                /* 0x0014E4 move.w #$ffff, -(a6) */
                wr16(m, a6, 0xFFFFu);
                break;
            }
        }

        a6 += 0x1FEu;                                    /* 0x001512 lea.l $1fe(a6), a6 */
        if (a6 >= 0x00413000u) {                         /* 0x001516..0x00151C cmpa.l #$413000, a6 ; bcs */
            /* 0x001520..0x00152A (no capture reaches it yet, not counted) */
            r->a[6] = a6;
            r->a[7] = rd32(m, 0x00413004u);
            r->sr &= 0xF0FFu;
            r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;
            r->a[7] += 4u;
            return 0;
        }
    }

    r->a[6] = a6;
    for (unsigned i = 0; i < 8u; ++i) {                  /* 0x0014D0 / 0x0014E8 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (unsigned i = 0; i < 7u; ++i) {
        r->a[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->sr &= 0xF0FFu;                                    /* 0x0014D4 / 0x0014EC andi.w #$f0ff, sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x0014D8 / 0x0014F0 rts */
    r->a[7] += 4u;
    return 0;
}

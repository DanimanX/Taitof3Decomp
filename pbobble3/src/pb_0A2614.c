/* ROM 0x0A2614: advance player round-clear timer and clear finished bubble slots in A4/A3 tables (using 0x41F83E/0x41F838 flags). */
#include "pb_auto.h"

int Pb_0A2614(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a1;
    uint16_t d0w, target;

    r->a[7] = save_sp;                              /* 0x0A2614 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    if ((rd8(m, 0x0041F83Eu) & 0x20u) != 0u) {      /* 0x0A2618..0x0A2620 */
        goto done;
    }

    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0A2624..0x0A262C */
        d0w = (uint16_t)(rd16(m, 0x0041F7BAu) + 1u); /* 0x0A262E..0x0A2636 */
        wr16(m, 0x0041F7BAu, d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w < rd16(m, 0x0041F7B8u)) {           /* 0x0A263C..0x0A2642 */
            goto done;
        }
        goto set_done;                              /* 0x0A2644 bra.b $a26b2 */
    }

    d0w = (uint16_t)(rd16(m, 0x0041F7BAu) + 1u);    /* 0x0A2646..0x0A264E */
    wr16(m, 0x0041F7BAu, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    target = rd16(m, 0x0041F7B8u);                  /* 0x0A2654 */
    if (d0w < target) {                             /* 0x0A265A bcs.b $a26c0 */
        goto done;
    }
    d0w = target;                                   /* 0x0A265C..0x0A2662 */
    wr16(m, 0x0041F7BAu, d0w);

    a1 = r->a[4];                                   /* 0x0A2668 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                     /* 0x0A266A move.w $41f788.l, d0 */
    do {                                            /* 0x0A2670..0x0A2690 */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0A2670..0x0A2674 */
            if (rd8(m, a1 + 5u) != 0u) {            /* 0x0A2676..0x0A267C */
                r->d[0] = set_word(r->d[0], d0w);
                goto done;
            }
            wr8(m, a1 + 0u, 0u);                    /* 0x0A267E */
            wr8(m, a1 + 1u, 0u);                    /* 0x0A2680 */
            wr8(m, a1 + 2u, 0u);                    /* 0x0A2684 */
        }
        a1 += 0x10u;                                /* 0x0A268A */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0A2690 dbra d0, $a2670 */
    } while (d0w != 0xFFFFu);

    a1 = r->a[3];                                   /* 0x0A2694 movea.l a3, a1 */
    d0w = rd16(m, 0x0041F7B2u);                     /* 0x0A2696 move.w $41f7b2.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                /* 0x0A269C beq.b $a26b2 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0A269E subi.w #$1, d0 */
        do {                                        /* 0x0A26A2..0x0A26AE */
            if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x0A26A2..0x0A26A6 */
                r->d[0] = set_word(r->d[0], d0w);
                goto done;
            }
            a1 += 0x10u;                            /* 0x0A26A8 */
            d0w = (uint16_t)(d0w - 1u);             /* 0x0A26AE dbra d0, $a26a2 */
        } while (d0w != 0xFFFFu);
        r->d[0] = set_word(r->d[0], d0w);
    }

set_done:
    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x20u)); /* 0x0A26B2 */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A26BA */

done:
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0A26C0 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0A26C4 rts */
    return 0;
}

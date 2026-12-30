/* ROM 0x05E52E: check active board/falling bubbles in grids A4/A3, update flags 0x41F831 and 0x41F82B, or reset round state on test flags. */
#include "pb_auto.h"

int Pb_05E52E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0], a3 = r->a[3], a4 = r->a[4];
    uint32_t a1;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

    r->a[7] = save_sp;                              /* 0x05E52E movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, a3);
    wr32(m, save_sp + 16u, a4);

    if ((rd8(m, 0x00407954u) & 0x40u) != 0u &&      /* 0x05E532..0x05E544 */
        (rd8(m, 0x00407958u) & 0x40u) != 0u) {
        wr8(m, 0x0041F82Bu, (uint8_t)(rd8(m, 0x0041F82Bu) | 0x40u)); /* 0x05E602 */
        goto done;
    }

    if ((rd8(m, 0x00407954u) & 0x20u) != 0u &&      /* 0x05E548..0x05E55A */
        (rd8(m, 0x00407958u) & 0x20u) != 0u) {
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x05E61A */
        wr16(m, 0x0041F774u, 0u);                   /* 0x05E620 */
        wr16(m, 0x0041F772u, 0x001Eu);              /* 0x05E626 */
        goto done;
    }

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x05E55E..0x05E566 */
        uint16_t lim = rd16(m, 0x0041F7E0u);
        d0 = (uint32_t)rd8(m, 0x0041F819u);         /* 0x05E568..0x05E56A */
        d0 = set_word(d0, (uint16_t)(d0 - 6u));     /* 0x05E570 subi.w #$6, d0 */
        if ((uint16_t)d0 > lim) {                   /* 0x05E574..0x05E57C cmp.w $41f7e0.l, d0 ; beq ; bcc */
            goto done;
        }
    }

    d1 = set_word(d1, 0u);                          /* 0x05E580 clr.w d1 */
    d2 = set_word(d2, 0u);                          /* 0x05E582 clr.w d2 */
    a1 = a4;                                        /* 0x05E584 movea.l a4, a1 */
    d0 = set_word(d0, rd16(m, 0x0041F788u));        /* 0x05E586 move.w $41f788.l, d0 */
    if ((uint16_t)d0 == 0u) {                       /* 0x05E58C beq.w $5e60a */
        goto done;
    }

    do {                                            /* 0x05E590..0x05E5C4 */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x05E590..0x05E594 */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0x23u || t >= 0x25u) {         /* 0x05E596..0x05E5AC */
                d1 = set_word(d1, (uint16_t)(d1 + 1u)); /* 0x05E5B0 addi.w #$1, d1 */
            } else if (t != 0x20u) {                /* 0x05E5B6..0x05E5BC */
                wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) & ~0x02u)); /* 0x05E610 */
                goto done;
            }
        }
        a1 += 0x10u;                                /* 0x05E5BE adda.l #$10, a1 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));     /* 0x05E5C4 dbra d0, $5e590 */
    } while ((uint16_t)d0 != 0xFFFFu);

    wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) | 0x02u)); /* 0x05E5C8 bset.b #$1, $41f831.l */

    if ((rd8(m, a0) & 0x08u) == 0u &&               /* 0x05E5D0..0x05E5DC */
        rd8(m, a0 + 2u) != 0x22u) {
        wr8(m, a0, 0u);                             /* 0x05E5DE clr.b (a0) */
        wr8(m, a0 + 1u, 0u);                        /* 0x05E5E0 clr.b $1(a0) */
    }

    a1 = a3;                                        /* 0x05E5E4 movea.l a3, a1 */
    d0 = set_word(d0, rd16(m, 0x0041F7B2u));        /* 0x05E5E6 move.w $41f7b2.l, d0 */
    if ((uint16_t)d0 == 0u) {                       /* 0x05E5EC beq.b $5e602 */
        wr8(m, 0x0041F82Bu, (uint8_t)(rd8(m, 0x0041F82Bu) | 0x40u)); /* 0x05E602 */
        goto done;
    }

    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x05E5EE subi.w #$1, d0 */
    do {                                            /* 0x05E5F2..0x05E5FE */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x05E5F2..0x05E5F6 */
            goto done;
        }
        a1 += 0x10u;                                /* 0x05E5F8 adda.l #$10, a1 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));     /* 0x05E5FE dbra d0, $5e5f2 */
    } while ((uint16_t)d0 != 0xFFFFu);

    wr8(m, 0x0041F82Bu, (uint8_t)(rd8(m, 0x0041F82Bu) | 0x40u)); /* 0x05E602 bset.b #$6, $41f82b.l */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x05E60A movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u + 4u;                   /* 0x05E60E rts */
    return 0;
}

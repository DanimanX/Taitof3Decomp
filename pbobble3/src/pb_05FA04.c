/* ROM 0x05FA04: advance round-clear / stage-end transition timer and clear finished bubble slots in A4/A3 tables. */
#include "pb_auto.h"

int Pb_05FA04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a1;
    uint16_t d0w, target;

    r->a[7] = save_sp;                              /* 0x05FA04 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    if ((rd8(m, 0x0041F82Eu) & 0x20u) != 0u) {      /* 0x05FA08..0x05FA10 */
        goto done;
    }

    if ((rd8(m, 0x0041F828u) & 0x01u) != 0u) {      /* 0x05FA14..0x05FA1C */
        d0w = (uint16_t)(rd16(m, 0x0041F7BAu) + 1u); /* 0x05FA1E..0x05FA26 */
        wr16(m, 0x0041F7BAu, d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w < rd16(m, 0x0041F7B8u)) {           /* 0x05FA2C..0x05FA32 */
            goto done;
        }
        goto set_done;                              /* 0x05FA34 bra.b $5faa2 */
    }

    d0w = (uint16_t)(rd16(m, 0x0041F7BAu) + 1u);    /* 0x05FA36..0x05FA3E */
    wr16(m, 0x0041F7BAu, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    target = rd16(m, 0x0041F7B8u);                  /* 0x05FA44 */
    if (d0w < target) {                             /* 0x05FA4A bcs.b $5fab0 */
        goto done;
    }
    d0w = target;                                   /* 0x05FA4C..0x05FA52 */
    wr16(m, 0x0041F7BAu, d0w);

    a1 = r->a[4];                                   /* 0x05FA58 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                     /* 0x05FA5A move.w $41f788.l, d0 */
    do {                                            /* 0x05FA60..0x05FA80 */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x05FA60..0x05FA64 */
            if (rd8(m, a1 + 5u) != 0u) {            /* 0x05FA66..0x05FA6C */
                r->d[0] = set_word(r->d[0], d0w);
                goto done;
            }
            wr8(m, a1 + 0u, 0u);                    /* 0x05FA6E */
            wr8(m, a1 + 1u, 0u);                    /* 0x05FA70 */
            wr8(m, a1 + 2u, 0u);                    /* 0x05FA74 */
        }
        a1 += 0x10u;                                /* 0x05FA7A */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x05FA80 dbra d0, $5fa60 */
    } while (d0w != 0xFFFFu);

    a1 = r->a[3];                                   /* 0x05FA84 movea.l a3, a1 */
    d0w = rd16(m, 0x0041F7B2u);                     /* 0x05FA86 move.w $41f7b2.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                /* 0x05FA8C beq.b $5faa2 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x05FA8E subi.w #$1, d0 */
        do {                                        /* 0x05FA92..0x05FA9E */
            if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x05FA92..0x05FA96 */
                r->d[0] = set_word(r->d[0], d0w);
                goto done;
            }
            a1 += 0x10u;                            /* 0x05FA98 */
            d0w = (uint16_t)(d0w - 1u);             /* 0x05FA9E dbra d0, $5fa92 */
        } while (d0w != 0xFFFFu);
        r->d[0] = set_word(r->d[0], d0w);
    }

set_done:
    wr8(m, 0x0041F82Eu, (uint8_t)(rd8(m, 0x0041F82Eu) | 0x20u)); /* 0x05FAA2 */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05FAAA */

done:
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x05FAB0 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x05FAB4 rts */
    return 0;
}

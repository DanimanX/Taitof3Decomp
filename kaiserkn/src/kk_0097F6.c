/* ROM 0x0097F6: clear tilemap/sprite buffers via Kk_0026BA and fill a 20x14 grid at 0x608400/0x600400 using palette/tile attribute at A5+0x27E0. */
#include "kk_auto.h"

int Kk_0097F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d7w, d6w, d5w, d4w;

    push_long(m, r, 0x000097FCu);                                  /* 0x0097F6 jsr $26ba.l */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }

    a0 = 0x00608400u;                                              /* 0x0097FC lea.l $608400.l,a0 */
    d7w = 0x00D8u;                                                 /* 0x009802 move.w #$d8,d7 */
    d6w = 0x000Du;                                                 /* 0x009806 move.w #$d,d6 */
    do {
        d5w = 0x0130u;                                             /* 0x00980A move.w #$130,d5 */
        d4w = 0x0013u;                                             /* 0x00980E move.w #$13,d4 */
        do {
            uint16_t attr = rd16(m, a5 + 0x27E0u);

            wr16(m, a0 + 4u, d5w);                                 /* 0x009812 move.w d5,$4(a0) */
            wr16(m, a0 - 0x7FFCu, d5w);                            /* 0x009816 move.w d5,-$7ffc(a0) */
            wr16(m, a0 + 6u, d7w);                                 /* 0x00981A move.w d7,$6(a0) */
            wr16(m, a0 - 0x7FFAu, d7w);                            /* 0x00981E move.w d7,-$7ffa(a0) */
            wr16(m, a0 + 0xAu, attr);                              /* 0x009822 move.w $27e0(a5),$a(a0) */
            wr16(m, a0 - 0x7FF6u, attr);                           /* 0x009828 move.w $27e0(a5),-$7ff6(a0) */
            d5w = (uint16_t)(d5w - 0x0010u);                       /* 0x00982E subi.w #$10,d5 */
            a0 += 0x10u;                                           /* 0x009832 lea.l $10(a0),a0 */
            d4w = (uint16_t)(d4w - 1u);                            /* 0x009836 dbra d4,$9812 */
        } while (d4w != 0xFFFFu);
        d7w = (uint16_t)(d7w - 0x0010u);                           /* 0x00983A subi.w #$10,d7 */
        d6w = (uint16_t)(d6w - 1u);                                /* 0x00983E dbra d6,$980a */
    } while (d6w != 0xFFFFu);

    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x009842 rts */
    return 0;
}

/* ROM 0x03C654: collision task: each frame tests the attack list (A5+0x40FC) against the target list (A5+0x4300). */
#include "kk_auto.h"

int Kk_03C654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    switch (r->pc) {
    case 0x03C678u: goto L_3C678;
    default: break;
    }

L_3C654:
    wr32(m, a5 + 0x40F8u, 0x4140FCu);                       /* 0x03C654 */
    wr32(m, a5 + 0x42FCu, 0x414300u);                       /* 0x03C65C */
    wr16(m, a5 + 0x40FCu, 0xFFFFu);                         /* 0x03C664 */
    wr16(m, a5 + 0x4300u, 0xFFFFu);                         /* 0x03C66A */
    push_word(m, r, 1u);                                    /* 0x03C670 */
    push_long(m, r, 0x03C678u);                             /* 0x03C674 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_3C678:
    r->a[7] += 2u;                                          /* 0x03C678 */
    wr16(m, a5 + 0x4484u, 0xFFFFu);                         /* 0x03C67A */
    push_long(m, r, 0x03C684u);                             /* 0x03C680 */
    if (Kk_03D0BC(m, r)) return -1;
    w = (uint8_t)(rd8(m, a5 + 0x40FCu) | rd8(m, a5 + 0x4300u)); /* 0x03C684 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | w;
    if (w & 0x80u) goto L_3C654;                            /* 0x03C68C */
    r->a[1] = a5 + 0x4300u;                                 /* 0x03C68E */

    do {
        r->a[0] = a5 + 0x40FCu;                             /* 0x03C692 */
        do {
            w = rd16(m, r->a[1]) & rd16(m, r->a[0]) & rd16(m, a5 + 0x4484u); /* 0x03C696 */
            r->d[0] = set_word(r->d[0], w);
            if (w != 0u) {                                  /* 0x03C69E */
                uint32_t sp;
                push_long(m, r, r->a[1]);                   /* 0x03C6A0 movem.l d0/a0-a1 */
                push_long(m, r, r->a[0]);
                push_long(m, r, r->d[0]);
                sp = r->a[7];
                r->a[4] = rd32(m, r->a[1] + 8u);            /* 0x03C6A4 */
                r->a[3] = rd32(m, r->a[1] + 4u);
                r->a[2] = rd32(m, r->a[0] + 2u);
                r->a[1] = rd32(m, r->a[4] + 0xCu);
                r->a[0] += 6u;                              /* 0x03C6B4 */
                push_long(m, r, 0x03C6BCu);                 /* 0x03C6B8 */
                if (Kk_03D02A(m, r)) return -1;
                if ((uint16_t)r->d[0] == 0xFFFFu) {         /* 0x03C6BC carry set = overlap */
                    r->d[0] = rd32(m, sp);                  /* 0x03C6C0 */
                    r->a[0] = rd32(m, sp + 4u);
                    r->a[1] = rd32(m, sp + 8u);
                    wr16(m, r->a[0], 0u);                   /* 0x03C6C4 */
                    wr16(m, r->a[3] + 0x54u, rd16(m, r->a[3] + 0x54u) | (uint16_t)r->d[0]); /* 0x03C6C6 */
                    if (rd8(m, r->a[4] + 0x12u) & 0x40u) {  /* 0x03C6CA */
                        unsigned bit;
                        wr8(m, r->a[3], rd8(m, r->a[3]) | 0x04u); /* 0x03C6D2 */
                        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((rd8(m, r->a[3] + 1u) & 0x40u) ? 0xFFu : 0u); /* 0x03C6D8 */
                        r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x03C6E0 */
                        bit = r->d[1] & 7u;
                        wr8(m, a5 + 0x4485u, (uint8_t)(rd8(m, a5 + 0x4485u) & ~(1u << bit))); /* 0x03C6E2 */
                    }
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 3u); /* 0x03C6E6 */
                    if (r->d[0] & 3u) return -1;            /* 0x03C6EC -> 0x03C8EE (no capture reaches it yet) */
                }
                r->d[0] = rd32(m, r->a[7]);                 /* 0x03C6F0 */
                r->a[0] = rd32(m, r->a[7] + 4u);
                r->a[1] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;
            }
            w = rd16(m, r->a[0] + 6u);                      /* 0x03C6F4 */
            r->d[1] = set_word(r->d[1], w);
            r->a[0] += 0x10u + (uint32_t)((int32_t)(int16_t)w * 8); /* 0x03C6F8 */
        } while (!(rd8(m, r->a[0]) & 0x80u));               /* 0x03C6FC */
        r->a[1] += 0xCu;                                    /* 0x03C700 */
    } while (!(rd8(m, r->a[1]) & 0x80u));                   /* 0x03C704 */
    goto L_3C654;                                           /* 0x03C708 */
}

/* partial 0x06380C: initialize legacy table pointer at A5-0x7EB4 (0x40014C) and unpack entries from 0x007996 into 0x400810/0x400E90 if "TAITO   " header at 0x400808 is absent. */
#include "pb_auto.h"

int Pb_06380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    int i;

    r->a[7] = save_sp;                              /* 0x06380C movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, save_sp + 32u + (uint32_t)i * 4u, r->a[i]);
    }

    wr32(m, a5 - 0x7EB4u, 0x00400810u);             /* 0x063810 move.l #$400810, -$7eb4(a5) */

    if (rd32(m, 0x00400808u) != 0x54414954u ||      /* 0x063818..0x06382E cmpi.l #"TAIT", $400808 ; cmpi.l #"O   ", $40080c */
        rd32(m, 0x0040080Cu) != 0x4F202020u) {
        /* 0x063832..0x0638C0 (no capture reaches it yet, not counted) */
        uint32_t a0 = 0x00007996u;
        uint32_t a1 = 0x00400810u;
        uint32_t a2 = 0x00400E90u;
        uint16_t d7w = rd16(m, 0x0000810Eu);

        wr32(m, 0x00400808u, 0x54414954u);
        wr32(m, 0x0040080Cu, 0x4F202020u);

        if ((int16_t)d7w >= 0) {
            do {
                uint32_t a3;
                uint16_t d0w;
                int16_t disp;
                uint32_t target;

                wr32(m, a1, a2);
                a1 += 4u;
                a3 = rd32(m, a0);
                a0 += 4u;

                d0w = (uint16_t)rd8(m, a3);
                disp = (int16_t)rd16(m, 0x00063876u + (uint32_t)d0w * 2u);
                target = (uint32_t)(0x00063876u + (int32_t)disp);

                switch (target) {
                case 0x00063880u:
                    d0w = 2u;
                    break;
                case 0x0006388Cu:
                    d0w = 3u;
                    break;
                case 0x00063898u:
                    d0w = 7u;
                    break;
                case 0x000638A4u:
                    d0w = (uint16_t)(1u + rd8(m, a3 + 1u));
                    break;
                case 0x000638B8u:
                    d0w = 1u;
                    break;
                default:
                    return -1;
                }

                do {
                    wr8(m, a2++, rd8(m, a3++));
                    d0w = (uint16_t)(d0w - 1u);
                } while (d0w != 0xFFFFu);

                d7w = (uint16_t)(d7w - 1u);
            } while (d7w != 0xFFFFu);
        }
    }

    for (i = 0; i < 8; i++) {                       /* 0x0638C4 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, save_sp + (uint32_t)i * 4u);
    }
    for (i = 0; i < 7; i++) {
        r->a[i] = rd32(m, save_sp + 32u + (uint32_t)i * 4u);
    }
    r->a[7] = sp + 4u;                              /* 0x0638C8 rts */
    return 0;
}

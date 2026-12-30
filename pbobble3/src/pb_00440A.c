/* ROM 0x00440A: initialize sound pointer table at 0x40654C and packed entries at 0x40694C from 0x32046 if "TAITO   " header is absent. */
#include "pb_auto.h"

int Pb_00440A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    int i;

    r->a[7] = save_sp;                              /* 0x00440A movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, save_sp + 32u + (uint32_t)i * 4u, r->a[i]);
    }

    wr32(m, a5 - 0x1B5Cu, 0x0040654Cu);             /* 0x00440E move.l #$40654c, -$1b5c(a5) */

    if (rd32(m, 0x00406544u) != 0x54414954u ||      /* 0x004416..0x00442C cmpi.l #"TAIT", $406544 ; cmpi.l #"O   ", $406548 */
        rd32(m, 0x00406548u) != 0x4F202020u) {
        uint32_t a0 = 0x00032046u;                  /* 0x004444..0x00444A lea/movea #$32046, a0 */
        uint32_t a1 = 0x0040654Cu;                  /* 0x004450 lea $40654c, a1 */
        uint32_t a2 = 0x0040694Cu;                  /* 0x004456 lea $40694c, a2 */
        uint16_t d7w = rd16(m, 0x00032372u);        /* 0x00445C move.w $32372.l, d7 */

        wr32(m, 0x00406544u, 0x54414954u);          /* 0x004430 move.l #$54414954, $406544.l */
        wr32(m, 0x00406548u, 0x4F202020u);          /* 0x00443A move.l #$4f202020, $406548.l */

        if ((int16_t)d7w >= 0) {                    /* 0x004462 bmi.w $44c8 */
            do {
                uint32_t a3;
                uint16_t d0w;
                int16_t disp;
                uint32_t target;

                wr32(m, a1, a2);                    /* 0x004466 move.l a2, (a1)+ */
                a1 += 4u;
                a3 = rd32(m, a0);                   /* 0x004468 movea.l (a0)+, a3 */
                a0 += 4u;

                d0w = (uint16_t)rd8(m, a3);         /* 0x00446A..0x00446C moveq #0, d0 ; move.b (a3), d0 */
                disp = (int16_t)rd16(m, 0x0000447Au + (uint32_t)(int16_t)d0w * 2u); /* 0x00446E move.w $447a(pc, d0.w*2), d0 */
                target = (uint32_t)(0x0000447Au + (int32_t)disp); /* 0x004476 jmp $447a(pc, d0.w) */

                switch (target) {
                case 0x00004484u:
                    d0w = 2u;                       /* 0x004484 moveq #2, d0 */
                    break;
                case 0x00004490u:
                    d0w = 3u;                       /* 0x004490 moveq #3, d0 */
                    break;
                case 0x0000449Cu:
                    d0w = 7u;                       /* 0x00449C moveq #7, d0 */
                    break;
                case 0x000044A8u:
                    d0w = (uint16_t)(1u + rd8(m, a3 + 1u)); /* 0x0044A8..0x0044B0 */
                    break;
                case 0x000044BCu:
                    d0w = 1u;                       /* 0x0044BC moveq #1, d0 */
                    break;
                default:
                    return -1;
                }

                do {
                    wr8(m, a2++, rd8(m, a3++));     /* move.b (a3)+, (a2)+ */
                } while (d0w-- != 0u);              /* dbra d0 */
            } while (d7w-- != 0u);                  /* 0x0044C4 dbra d7, $4466 */
        }
    }

    for (i = 0; i < 8; i++) {                       /* 0x0044C8 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, save_sp + (uint32_t)i * 4u);
    }
    for (i = 0; i < 7; i++) {
        r->a[i] = rd32(m, save_sp + 32u + (uint32_t)i * 4u);
    }
    r->a[7] = sp + 4u;                              /* 0x0044CC rts */
    return 0;
}

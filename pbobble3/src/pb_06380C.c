/* ROM 0x06380C: initialize legacy table pointer at A5-0x7EB4 (0x40014C) and unpack entries from 0x007996 into 0x400810/0x400E90 if "TAITO   " header at 0x400808 is absent. */
#include "pb_auto.h"

int Pb_06380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a0 = 0, a1 = 0, a2 = 0, a3 = 0;
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d7w = (uint16_t)r->d[7];
    int i;

    /* The game never reaches 063832-0638C0 because 0x400808 already holds "TAITO   "
     * and 0x007996/0x00810E hold code in this ROM; mid-routine segment entries
     * allow MAME captures to verify those paths. */
    switch (entry_pc) {
    case 0x00063832u: goto L_063832;
    case 0x00063862u:
        a0 = r->a[0];
        a1 = r->a[1];
        a2 = r->a[2];
        goto L_063862;
    default: break;
    }

    r->a[7] = save_sp;                              /* 0x06380C movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, save_sp + 32u + (uint32_t)i * 4u, r->a[i]);
    }

    wr32(m, a5 - 0x7EB4u, 0x00400810u);             /* 0x063810 move.l #$400810, -$7eb4(a5) */

    if (rd32(m, 0x00400808u) != 0x54414954u ||      /* 0x063818..0x063822 cmpi.l #"TAIT", $400808 ; bne.b $63832 */
        rd32(m, 0x0040080Cu) != 0x4F202020u) {      /* 0x063824..0x06382E cmpi.l #"O   ", $40080c ; beq.w $638c4 */
L_063832:
        wr32(m, 0x00400808u, 0x54414954u);          /* 0x063832 move.l #$54414954, $400808.l */
        wr32(m, 0x0040080Cu, 0x4F202020u);          /* 0x06383C move.l #$4f202020, $40080c.l */
        a0 = 0x00007996u;                           /* 0x063846 lea.l $7996.l, a0 */
        a1 = 0x00400810u;                           /* 0x06384C lea.l $400810.l, a1 */
        a2 = 0x00400E90u;                           /* 0x063852 lea.l $400e90.l, a2 */
        d7w = rd16(m, 0x0000810Eu);                 /* 0x063858 move.w $810e.l, d7 */

        if ((int16_t)d7w >= 0) {                    /* 0x06385E bmi.w $638c4 */
            if (entry_pc == 0x00063832u) {
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[2] = a2;
                r->d[7] = set_word(r->d[7], d7w);
                r->pc = 0x00063862u;
                return 0;
            }
L_063862:
            do {
                int16_t disp;
                uint32_t target;

                wr32(m, a1, a2);                    /* 0x063862 move.l a2, (a1)+ */
                a1 += 4u;
                a3 = rd32(m, a0);                   /* 0x063864 movea.l (a0)+, a3 */
                a0 += 4u;

                d0w = (uint16_t)rd8(m, a3);         /* 0x063866..0x063868 moveq #0, d0 ; move.b (a3), d0 */
                disp = (int16_t)rd16(m, 0x00063876u + (uint32_t)d0w * 2u); /* 0x06386A move.w $63876(pc, d0.w*2), d0 */
                /* 0x06386E..0x063870 nop ; nop */
                target = (uint32_t)(0x00063876 + (int32_t)disp); /* 0x063872 jmp $63876(pc, d0.w) */
                /* DATA 0x063876-0x06387F: 5-word PC-relative jump table */

                switch (target) {
                case 0x00063880u:
                    d0w = 2u;                       /* 0x063880 moveq #$2, d0 */
                    do {
                        wr8(m, a2++, rd8(m, a3++)); /* 0x063882 move.b (a3)+, (a2)+ */
                        d0w = (uint16_t)(d0w - 1u); /* 0x063884 dbra d0, $63882 */
                    } while (d0w != 0xFFFFu);
                    break;                          /* 0x063888 bra.w $638c0 */
                case 0x0006388Cu:
                    d0w = 3u;                       /* 0x06388C moveq #$3, d0 */
                    do {
                        wr8(m, a2++, rd8(m, a3++)); /* 0x06388E move.b (a3)+, (a2)+ */
                        d0w = (uint16_t)(d0w - 1u); /* 0x063890 dbra d0, $6388e */
                    } while (d0w != 0xFFFFu);
                    break;                          /* 0x063894 bra.w $638c0 */
                case 0x00063898u:
                    d0w = 7u;                       /* 0x063898 moveq #$7, d0 */
                    do {
                        wr8(m, a2++, rd8(m, a3++)); /* 0x06389A move.b (a3)+, (a2)+ */
                        d0w = (uint16_t)(d0w - 1u); /* 0x06389C dbra d0, $6389a */
                    } while (d0w != 0xFFFFu);
                    break;                          /* 0x0638A0 bra.w $638c0 */
                case 0x000638A4u:
                    d0w = 1u;                       /* 0x0638A4 moveq #$1, d0 */
                    /* 0x0638A6..0x0638AC moveq #0, d1 ; move.b 1(a3), d1 ; add.w d1, d0 */
                    d1 = (uint32_t)rd8(m, a3 + 1u);
                    d0w = (uint16_t)(d0w + (uint16_t)d1);
                    do {
                        wr8(m, a2++, rd8(m, a3++)); /* 0x0638AE move.b (a3)+, (a2)+ */
                        d0w = (uint16_t)(d0w - 1u); /* 0x0638B0 dbra d0, $638ae */
                    } while (d0w != 0xFFFFu);
                    break;                          /* 0x0638B4 bra.w $638c0 */
                case 0x000638B8u:
                    d0w = 1u;                       /* 0x0638B8 moveq #$1, d0 */
                    do {
                        wr8(m, a2++, rd8(m, a3++)); /* 0x0638BA move.b (a3)+, (a2)+ */
                        d0w = (uint16_t)(d0w - 1u); /* 0x0638BC dbra d0, $638ba */
                    } while (d0w != 0xFFFFu);
                    break;
                default:
                    r->d[0] = (uint32_t)(uint16_t)disp;
                    r->d[1] = d1;
                    r->d[7] = set_word(r->d[7], d7w);
                    r->a[0] = a0;
                    r->a[1] = a1;
                    r->a[2] = a2;
                    r->a[3] = a3;
                    r->pc = target;
                    return 0;
                }

                d7w = (uint16_t)(d7w - 1u);         /* 0x0638C0 dbra d7, $63862 */
            } while (d7w != 0xFFFFu);

            if (entry_pc == 0x00063862u) {
                r->d[0] = (uint32_t)d0w;
                r->d[1] = d1;
                r->d[7] = set_word(r->d[7], d7w);
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[2] = a2;
                r->a[3] = a3;
                r->pc = 0x000638C4u;
                return 0;
            }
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

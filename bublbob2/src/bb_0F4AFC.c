/* ROM 0x0F4AFC: build the sound-sequence bank header at 0x418000: write
 * "TAITO   " once, then for each of the (word 0x0E8340)+1 records whose
 * pointers sit at 0x0E8000 write the record's destination 0x418400 and copy
 * the record body there, the length coming from its type byte (jump table
 * 0x0F4B36: 0 -> 2, 1 -> 3, 2 -> 6, 3 -> (byte1 + 1) sign-extended, 4 -> 1;
 * the shared tail copies type+1 bytes). A0/A1/A2/A3/D0/D7 are left as the
 * loop leaves them.
 * Fix: the jsr ([$f4b36,pc,d0.w*4]) pushes 0x0F4B2E, writes it on the stack,
 * and the handler's rts pops it. */
#include "bb_auto.h"

int Bb_0F4AFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00418000u, a3 = 0x00418400u, a1 = 0x000E8000u;
    uint32_t a2, d0 = r->d[0], d7;

    wr32(m, a0, 0x54414954u);                   /* 0x0F4B0E move.l #$54414954,(a0)+ */
    a0 += 4u;
    wr32(m, a0, 0x4F202020u);                   /* 0x0F4B14 move.l #$4f202020,(a0)+ */
    a0 += 4u;
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, 0x000E8340u); /* 0x0F4B1A move.w $e8340.l,d7 */
    for (;;) {
        a2 = rd32(m, a1);                       /* 0x0F4B20 movea.l (a1)+,a2 */
        a1 += 4u;
        wr32(m, a0, a3);                        /* 0x0F4B22 move.l a3,(a0)+ */
        a0 += 4u;
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);   /* 0x0F4B24 move.b (a2),d0 */
        d0 = (d0 & 0xFFFF0000u)
           | (uint16_t)(int16_t)(int8_t)(uint8_t)d0; /* 0x0F4B26 ext.w d0 */
        push_long(m, r, 0x000F4B2Eu);           /* 0x0F4B28 jsr ([$f4b36,pc,d0.w*4]) */
        switch ((int)(int8_t)(uint8_t)d0) {
        case 0: d0 = 2u; break;                 /* 0x0F4B4A moveq #2,d0 */
        case 1: d0 = 3u; break;                 /* 0x0F4B4E moveq #3,d0 */
        case 2: d0 = 6u; break;                 /* 0x0F4B52 moveq #6,d0 */
        case 3:                                 /* 0x0F4B56 move.b 1(a2),d0 */
            d0 = (d0 & 0xFFFF0000u)
               | (uint16_t)(int16_t)(int8_t)(uint8_t)(rd8(m, a2 + 1u) + 1u); /* 0x0F4B5A ; 0x0F4B5C */
            break;
        case 4: d0 = 1u; break;                 /* 0x0F4B60 moveq #1,d0 */
        default: return -1;                     /* no capture reaches it yet */
        }
        for (;;) {                              /* 0x0F4B62 move.b (a2)+,(a3)+ ; 0x0F4B64 dbra d0 */
            wr8(m, a3, rd8(m, a2));
            a2 += 1u;
            a3 += 1u;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
            if ((uint16_t)d0 == 0xFFFFu)
                break;
        }
        r->a[7] += 4u;                          /* 0x0F4B2E handler rts pops the return pc */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u); /* 0x0F4B30 dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    r->d[0] = d0;                               /* 0x0F4B34 rts */
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;
    return 0;
}

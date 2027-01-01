/* ROM 0x0044B0: copy D0+D1+1 bytes from A3 to A2, finish remaining D7 sound entries via 0x004466 loop, pop D0-D7/A0-A6, and return. */
#include "pb_auto.h"

int Pb_0044B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x0044B0 add.w d1, d0 */
    uint16_t d7w = (uint16_t)r->d[7];
    int i;

    do {
        wr8(m, a2++, rd8(m, a3++));                 /* 0x0044B2 move.b (a3)+, (a2)+ */
    } while (d0w-- != 0u);                          /* 0x0044B4 dbra d0, $44b2 */

    /* 0x0044B8 bra.w $44c4 */
    while (d7w-- != 0u) {                           /* 0x0044C4 dbra d7, $4466 */
        int16_t disp;
        uint32_t target;

        wr32(m, a1, a2);                            /* 0x004466 move.l a2, (a1)+ */
        a1 += 4u;
        a3 = rd32(m, a0);                           /* 0x004468 movea.l (a0)+, a3 */
        a0 += 4u;

        d0w = (uint16_t)rd8(m, a3);                 /* 0x00446A..0x00446C moveq #$0, d0 ; move.b (a3), d0 */
        disp = (int16_t)rd16(m, 0x0000447Au + (uint32_t)(int16_t)d0w * 2u); /* 0x00446E move.w $447a(pc, d0.w*2), d0 */
        target = (uint32_t)(0x0000447Au + (int32_t)disp); /* 0x004476 jmp $447a(pc, d0.w) */

        switch (target) {
        case 0x00004484u:
            d0w = 2u;                               /* 0x004484 (no capture reaches it yet, not counted) moveq #$2, d0 */
            break;
        case 0x00004490u:
            d0w = 3u;                               /* 0x004490 (no capture reaches it yet, not counted) moveq #$3, d0 */
            break;
        case 0x0000449Cu:
            d0w = 7u;                               /* 0x00449C moveq #$7, d0 */
            break;
        case 0x000044A8u:
            d0w = (uint16_t)(1u + rd8(m, a3 + 1u)); /* 0x0044A8..0x0044B0 */
            break;
        case 0x000044BCu:
            d0w = 1u;                               /* 0x0044BC moveq #$1, d0 */
            break;
        default:
            return -1;
        }

        do {
            wr8(m, a2++, rd8(m, a3++));             /* 0x0044BE / 0x004486 / 0x004492 / 0x00449E / 0x0044B2 move.b (a3)+, (a2)+ */
        } while (d0w-- != 0u);                      /* 0x0044C0 dbra d0, $44be */
    }

    for (i = 0; i < 8; i++) {                       /* 0x0044C8 movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, sp + (uint32_t)i * 4u);
    }
    for (i = 0; i < 7; i++) {
        r->a[i] = rd32(m, sp + 32u + (uint32_t)i * 4u);
    }
    r->a[7] = sp + 64u;                             /* 0x0044CC rts (after +60 movem) */
    return 0;
}

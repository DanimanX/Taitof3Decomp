/* ROM 0x0031EE: flush the pending port-event table (4 rows x 8 columns based
 * at A5-0x6152 words / A5-0x6171 bytes) to the video port window at 0xC00000:
 * every set entry is cleared and sent as a 0x58F message into the staging
 * buffer at A5-0x7E2C, then the advanced port offset is doubled and stored
 * back to 0xC00480.
 *
 *   0031EE  movem.l {D0-D4 A0-A3},-(SP)
 *   0031F2  A1 = 0xC00000 ; D1 = 0xC00480, lsr.w #1   (current port offset / 2)
 *   0031FE  bra 0x324A
 *   00324A  D2 = 1 (row) ; D4 = 4 (4 rows) ; bra 0x3294
 *   3254/3256  D3 = 1..8 (column):  D0 = 8*(D2-1)+D3
 *   3260  A3 = A5-0x6152 + D0.w*2 (word table), A2 = A5-0x6171 + D0.w (byte table)
 *   3266  if word != 0 and byte != 0: clear both, stage msg 0x58F + (row,col,byte)
 *   3286  bsr 0x2E8C: write the staged length-prefixed string to (A1,D1.w),
 *                     D1 += length, D1 &= 0x3FF
 *   3298  D1 += D1 ; 0xC00480 = D1 ; movem.l (SP)+ ; rts
 *
 * Every register is restored; only the two tables, the staging buffer, the
 * pushed frame and the 0xC00480 port word change. */
#include "ea_auto.h"

/* ROM 0x002E8C: copy the length-prefixed staging string at A5-0x7E2C to the
 * port window (A1,D1.w).  The first byte is the total length (length byte plus
 * length-1 payload bytes); D1 advances by that length and is masked to 10 bits.
 * Returns the updated D1 low word. */
static uint16_t ea_0031EE_msg_out(const f3mem_t *m, uint32_t a5, uint32_t a1, uint16_t d1)
{
    uint32_t a2 = a5 - 0x7E2Cu;                        /* 0x002E8C lea -$7e2c(a5),a2 */
    uint16_t d0 = (uint16_t)rd8(m, a2);                /* 0x002E92 move.b (a2)+,d0 */
    a2++;

    wr8(m, a1 + (uint32_t)d1, (uint8_t)d0);            /* 0x002E94 move.b d0,(a1,d1.w) */
    d0 = (uint16_t)(d0 - 1u);                          /* 0x002E98 subq.w #1,d0 */
    d1 = (uint16_t)((d1 + 1u) & 0x03FFu);              /* 0x002EA0 addq.w #1,d1; andi.w #$3ff */

    for (;;) {
        d0 = (uint16_t)(d0 - 1u);                      /* 0x002EA6 dbra d0,0x2E9C */
        if (d0 == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)d1, rd8(m, a2));         /* 0x002E9C move.b (a2)+,(a1,d1.w) */
        a2++;
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);          /* 0x002EA0 addq.w #1,d1; andi.w #$3ff */
    }
    return d1;                                          /* 0x002EAA rts */
}

int Ea_0031EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    int32_t idx;

    r->a[7] = sp - 36u;                                /* 0x0031EE movem.l d0-d4/a0-a3,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, a0);
    wr32(m, r->a[7] + 24u, a1);
    wr32(m, r->a[7] + 28u, a2);
    wr32(m, r->a[7] + 32u, a3);

    a1 = 0xC00000u;                                    /* 0x0031F2 lea $c00000.l,a1 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0031F8/0x0031FC */

    d2 = (d2 & 0xFFFF0000u) | 1u;                      /* 0x00324A move.w #1,d2 */
    d4 = (d4 & 0xFFFF0000u) | 4u;                      /* 0x00324E move.w #4,d4 */

    for (;;) {                                         /* 0x003252 bra 0x3294 */
        d4 = (d4 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d4 - 1u);
        if ((uint16_t)d4 == 0xFFFFu)                   /* 0x003294 dbra d4,0x3254 */
            break;

        d3 = 1u;                                       /* 0x003254 moveq #1,d3 */
        for (;;) {
            d0 = (d0 & 0xFFFF0000u) | (d2 & 0xFFFFu);  /* 0x003256 move.w d2,d0 */
            d0 = (d0 & 0xFFFF0000u) |
                 (uint32_t)(uint16_t)((uint16_t)d0 - 1u);   /* 0x003258 subi.w #1,d0 */
            d0 = (d0 & 0xFFFF0000u) |
                 (uint32_t)(uint16_t)((uint16_t)d0 << 3);   /* 0x00325C asl.w #3,d0 */
            d0 = (d0 & 0xFFFFFF00u) |
                 (uint32_t)(uint8_t)((uint8_t)d0 + (uint8_t)d3); /* 0x00325E add.b d3,d0 */
            idx = (int32_t)(int16_t)(uint16_t)d0;      /* index 8*(row-1)+col, 1..32 */

            a3 = (uint32_t)((int32_t)a5 + (int32_t)-0x6152 + idx * 2); /* 0x003260, word table */
            if (rd16(m, a3) != 0u) {                   /* 0x003266 tst.w (a3) */
                a2 = (uint32_t)((int32_t)a5 + (int32_t)-0x6171 + idx); /* 0x00326A, byte table */
                d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);  /* 0x003270 move.b (a2),d0 */
                if ((d0 & 0xFFu) != 0u) {              /* 0x003272 beq 0x328A */
                    wr16(m, a3, 0u);                   /* 0x003274 clr.w (a3) */
                    wr8(m, a2, 0u);                    /* 0x003276 clr.b (a2) */

                    a2 = a5 - 0x7E2Cu;                 /* 0x003278 lea -$7e2c(a5),a2 */
                    wr16(m, a2, 0x058Fu);              /* 0x00327C move.w #$58f,(a2)+ */
                    a2 += 2u;
                    wr8(m, a2, (uint8_t)(d2 & 0xFFu)); /* 0x003280 move.b d2,(a2)+ */
                    a2 += 1u;
                    wr8(m, a2, (uint8_t)(d3 & 0xFFu)); /* 0x003282 move.b d3,(a2)+ */
                    a2 += 1u;
                    wr8(m, a2, (uint8_t)(d0 & 0xFFu)); /* 0x003284 move.b d0,(a2)+ */
                    a2 += 1u;

                    d1 = (d1 & 0xFFFF0000u) |             /* 0x003286 bsr 0x2E8C */
                         (uint32_t)ea_0031EE_msg_out(m, a5, a1, (uint16_t)d1);
                }
            }

            d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d3 + 1u); /* 0x00328A */
            if ((uint16_t)d3 > 8u)                     /* 0x00328C/0x003290 cmpi.w #8,d3; bls */
                break;
        }

        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 + 1u); /* 0x003292 */
    }

    d1 = (d1 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d1); /* 0x003298 add.w d1,d1 */
    wr16(m, a1 + 0x480u, (uint16_t)d1);                /* 0x00329A move.w d1,$480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x00329E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;                                 /* the rts pops the caller's PC */
    return 0;
}

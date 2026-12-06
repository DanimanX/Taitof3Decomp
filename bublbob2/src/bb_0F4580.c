/* ROM 0x0F4580: flush the pending sound requests. Every non-zero byte of the
 * 128-entry table at A5-0x7340 is cleared and queued twice (0x486 id/echo and
 * 0x382), then every live slot of the 5 x 8 object table (word A5+0x8E06,
 * byte A5+0x8DE7) is cleared and queued as 0x58F. The queue is the length
 * prefixed buffer at A5-0x72C0, drained by 0x0F4238 into the 1 KiB ring at
 * 0xC00000 with ring index D1.w. Finally D1.w*2 is stored in the DPRAM word
 * 0xC00480. d0-d4/a0-a3 are saved and restored.
 * Fix: write the missing movem.l d0-d4/a0-a3,-(a7) save (9 longs), pop it at the
 * rts, and push 0x0F45C4 (not 0x0F45C0) as the second bsr's return address. */
#include "bb_auto.h"

int Bb_0F4580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0xC00000u, a5 = r->a[5];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv2 = r->d[2], sv3 = r->d[3], sv4 = r->d[4];
    uint32_t sa0 = r->a[0], sa1 = r->a[1], sa2 = r->a[2], sa3 = r->a[3];
    uint32_t a2, a3;
    uint16_t d1, d2, d3, d4;

    /* 0x0F4580 movem.l d0-d4/a0-a3,-(a7) */
    push_long(m, r, sa3);                       /* A3 at SP-4 */
    push_long(m, r, sa2);                       /* A2 at SP-8 */
    push_long(m, r, sa1);                       /* A1 at SP-12 */
    push_long(m, r, sa0);                       /* A0 at SP-16 */
    push_long(m, r, sv4);                       /* D4 at SP-20 */
    push_long(m, r, sv3);                       /* D3 at SP-24 */
    push_long(m, r, sv2);                       /* D2 at SP-28 */
    push_long(m, r, sv1);                       /* D1 at SP-32 */
    push_long(m, r, sv0);                       /* D0 at SP-36 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0F4584-0x0F458E */

    for (d3 = 0u; d3 <= 0x7Fu; d3++) {          /* 0x0F4590-0x0F45C6 (dbra d2) */
        d4 = rd8(m, a5 - 0x7340u + (uint32_t)d3); /* 0x0F4596-0x0F459E */
        if (d4 == 0u)
            continue;
        wr8(m, a5 - 0x7340u + (uint32_t)d3, 0u); /* 0x0F45A0 clr.b */
        a2 = a5 - 0x72C0u;                      /* 0x0F45A4 */
        wr16(m, a2, 0x486u); a2 += 2u;          /* 0x0F45A8 move.w #$486,(a2)+ */
        wr8(m, a2, (uint8_t)d4); a2 += 1u;      /* 0x0F45AC move.b d4,(a2)+ */
        wr8(m, a2, 0u); a2 += 1u;               /* 0x0F45AE move.b #$0,(a2)+ */
        r->a[1] = a1;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[5] = a5;
        push_long(m, r, 0x000F45B6u);           /* 0x0F45B2 bsr.w 0x0F4238 */
        if (Bb_0F4238(m, r) < 0)
            return -1;
        d1 = (uint16_t)r->d[1];
        a2 = a5 - 0x72C0u;                      /* 0x0F45B6 */
        wr16(m, a2, 0x382u); a2 += 2u;          /* 0x0F45BA move.w #$382,(a2)+ */
        wr8(m, a2, (uint8_t)d4); a2 += 1u;      /* 0x0F45BE move.b d4,(a2)+ */
        r->a[1] = a1;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[5] = a5;
        push_long(m, r, 0x000F45C4u);           /* 0x0F45C0 bsr.w 0x0F4238 */
        if (Bb_0F4238(m, r) < 0)
            return -1;
        d1 = (uint16_t)r->d[1];
    }

    for (d2 = 1u; d2 <= 4u; d2++) {             /* 0x0F45CA-0x0F45D2 ; dbra d4 */
        for (d3 = 1u; d3 <= 8u; d3++) {         /* 0x0F45D4-0x0F4610 (dbra after cmpi #8) */
            uint16_t d0 = (uint16_t)(((uint16_t)(d2 - 1u) & 0xFFu) << 3); /* 0x0F45D6-0x0F45DC */

            d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + (uint8_t)d3)); /* 0x0F45DE add.b d3,d0 */
            a3 = a5 - 0x71FAu + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x0F45E0 */
            if (rd16(m, a3) == 0u)              /* 0x0F45E6 tst.w ; beq */
                continue;
            a2 = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)d0; /* 0x0F45EA */
            d0 = (uint16_t)((d0 & 0xFF00u) | rd8(m, a2)); /* 0x0F45F0 move.b (a2),d0 */
            if ((uint8_t)d0 == 0u)              /* 0x0F45F2 beq */
                continue;
            wr16(m, a3, 0u);                    /* 0x0F45F4 clr.w (a3) */
            wr8(m, a2, 0u);                     /* 0x0F45F6 clr.b (a2) */
            a2 = a5 - 0x72C0u;                  /* 0x0F45F8 */
            wr16(m, a2, 0x58Fu); a2 += 2u;      /* 0x0F45FC move.w #$58f,(a2)+ */
            wr8(m, a2, (uint8_t)d2); a2 += 1u;  /* 0x0F4600 move.b d2,(a2)+ */
            wr8(m, a2, (uint8_t)d3); a2 += 1u;  /* 0x0F4602 move.b d3,(a2)+ */
            wr8(m, a2, (uint8_t)d0); a2 += 1u;  /* 0x0F4604 move.b d0,(a2)+ */
            r->a[1] = a1;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->a[5] = a5;
            push_long(m, r, 0x000F460Au);       /* 0x0F4606 bsr.w 0x0F4238 */
            if (Bb_0F4238(m, r) < 0)
                return -1;
            d1 = (uint16_t)r->d[1];
        }
    }

    d1 = (uint16_t)(d1 + d1);                   /* 0x0F4618 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                   /* 0x0F461A move.w d1,$480(a1) */
    r->d[0] = sv0; r->d[1] = sv1; r->d[2] = sv2; r->d[3] = sv3; r->d[4] = sv4; /* 0x0F461E */
    r->a[0] = sa0; r->a[1] = sa1; r->a[2] = sa2; r->a[3] = sa3;
    r->a[7] += 40u;                             /* 0x0F461E movem.l (a7)+ ; 0x0F4622 rts */
    return 0;
}

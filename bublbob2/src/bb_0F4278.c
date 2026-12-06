/* ROM 0x0F4278: sound-request watchdog. For each live slot of the 4 x 8 object
 * table (word A5-0x71FA, byte A5-0x7219) whose word is positive: decrement it
 * and, when it reaches 0, clear its pending byte and queue it as 0x58F through
 * the length-prefixed buffer at A5-0x72C0 (0x0F4238 drains it into the 1 KiB
 * ring at 0xC00000 with ring index D1.w). Finally D1.w*2 goes to the DPRAM word
 * 0xC00480. d0-d4/a0-a2 are saved and restored.
 * Fix: write the missing movem.l d0-d4/a0-a2,-(a7) save (8 longs) and pop it at the rts. */
#include "bb_auto.h"

int Bb_0F4278(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0xC00000u, a5 = r->a[5];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv2 = r->d[2], sv3 = r->d[3], sv4 = r->d[4];
    uint32_t sa0 = r->a[0], sa1 = r->a[1], sa2 = r->a[2];
    uint32_t a2;
    uint16_t d1, d2, d3;

    /* 0x0F4278 movem.l d0-d4/a0-a2,-(a7) */
    push_long(m, r, sa2);                       /* A2 at SP-4 */
    push_long(m, r, sa1);                       /* A1 at SP-8 */
    push_long(m, r, sa0);                       /* A0 at SP-12 */
    push_long(m, r, sv4);                       /* D4 at SP-16 */
    push_long(m, r, sv3);                       /* D3 at SP-20 */
    push_long(m, r, sv2);                       /* D2 at SP-24 */
    push_long(m, r, sv1);                       /* D1 at SP-28 */
    push_long(m, r, sv0);                       /* D0 at SP-32 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0F427C-0x0F4286 */
    for (d2 = 1u; d2 <= 4u; d2++) {             /* 0x0F4288-0x0F4290 ; dbra d4 */
        for (d3 = 1u; d3 <= 8u; d3++) {         /* 0x0F4292-0x0F42D2 */
            uint16_t d0 = (uint16_t)(((uint16_t)(d2 - 1u) & 0xFFu) << 3); /* 0x0F4294-0x0F429A */

            d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + (uint8_t)d3)); /* 0x0F429C add.b d3,d0 */
            a2 = a5 - 0x71FAu + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x0F429E */
            if (rd16(m, a2) == 0u)              /* 0x0F42A4 tst.w ; beq */
                continue;
            if (rd16(m, a2) & 0x8000u)          /* 0x0F42A6 bmi */
                continue;
            {   uint16_t t = (uint16_t)(rd16(m, a2) - 1u);
                wr16(m, a2, t);                 /* 0x0F42AA subq.w #1,(a2) */
                if (t != 0u)                    /* 0x0F42AC bne */
                    continue;
            }
            a2 = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)d0; /* 0x0F42AE */
            d0 = (uint16_t)((d0 & 0xFF00u) | rd8(m, a2)); /* 0x0F42B4 move.b (a2),d0 */
            if ((uint8_t)d0 == 0u)              /* 0x0F42B6 beq */
                continue;
            wr8(m, a2, 0u);                     /* 0x0F42B8 clr.b (a2) */
            a2 = a5 - 0x72C0u;                  /* 0x0F42BA */
            wr16(m, a2, 0x58Fu); a2 += 2u;      /* 0x0F42BE move.w #$58f,(a2)+ */
            wr8(m, a2, (uint8_t)d2); a2 += 1u;  /* 0x0F42C2 move.b d2,(a2)+ */
            wr8(m, a2, (uint8_t)d3); a2 += 1u;  /* 0x0F42C4 move.b d3,(a2)+ */
            wr8(m, a2, (uint8_t)d0); a2 += 1u;  /* 0x0F42C6 move.b d0,(a2)+ */
            r->a[1] = a1;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->a[5] = a5;
            push_long(m, r, 0x000F42CCu);       /* 0x0F42C8 bsr.w 0x0F4238 */
            if (Bb_0F4238(m, r) < 0)
                return -1;
            d1 = (uint16_t)r->d[1];
        }
    }
    d1 = (uint16_t)(d1 + d1);                   /* 0x0F42DA add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                   /* 0x0F42DC move.w d1,$480(a1) */
    r->d[0] = sv0; r->d[1] = sv1; r->d[2] = sv2; r->d[3] = sv3; r->d[4] = sv4; /* 0x0F42E0 */
    r->a[0] = sa0; r->a[1] = sa1; r->a[2] = sa2;
    r->a[7] += 36u;                             /* 0x0F42E0 movem.l (a7)+ ; 0x0F42E4 rts */
    return 0;
}

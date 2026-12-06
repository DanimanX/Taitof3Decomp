/* ROM 0x00BE4C: reset the four 0x40-byte effect blocks at A5-0x43B8 whose
 * bit 7 is set (0x0C97C8), update the sound volume (0x0F456E) and then send
 * sound command 5 through Line-A 0xA015.
 * PREFIX ONLY: the capture exits at the $A015 trap (0x00BE5C); the sound
 * service itself, the second $A015 (command 6) and the rest of the block are
 * not translated.
 * Fixed (stack check): h_0F456E now saves/restores all 9 movem registers (a3 was missing, frame 36 bytes). */
#include "bb_auto.h"

/* ROM 0x0C97C8: for each of the four records at A5-0x43B8 (0x40 bytes apart),
 * when its first byte has bit 7 set clear +0x36, set +0x31 = 1 and set bit 7 of
 * +1. */
static int h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    r->a[7] = sp - 8u;                           /* 0x0C97C8 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    r->a[0] = a5 - 0x43B8u;                      /* 0x0C97CC lea -$43b8(a5),a0 */
    d0 = 3u;                                     /* 0x0C97D0 move.w #$3,d0 */
    for (;;) {
        if (rd8(m, r->a[0]) & 0x80u) {           /* 0x0C97D4 btst.b #$7,(a0) ; 0x0C97D8 beq */
            wr8(m, r->a[0] + 0x36u, 0u);         /* 0x0C97DA clr.b $36(a0) */
            wr8(m, r->a[0] + 0x31u, 1u);         /* 0x0C97DE move.b #$1,$31(a0) */
            wr8(m, r->a[0] + 1u, (uint8_t)(rd8(m, r->a[0] + 1u) | 0x80u)); /* 0x0C97E4 bset.b */
        }
        r->a[0] += 0x40u;                        /* 0x0C97EA adda.w #$40,a0 */
        d0 = (uint16_t)(d0 - 1u);                /* 0x0C97EE dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                           /* 0x0C97F6 rts */
    return 0;
}

/* ROM 0x0F456E: sound volume update: volume = DPRAM 0xC00480 >> 1; for each of
 * the 5 channels x 8 sub-slots flush the pending record of A5+0x8E06 (word) /
 * A5+0x8DE7 (byte) through 0x0F4238; finally write volume*2 to 0xC00480. */
static int h_0F456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                   /* 0x0F4572 lea $c00000.l,a1 */
    uint32_t d0, d1, d2, d3, d4, a2, a3;
    uint32_t sv[9];
    int i;

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3];
    sv[4] = r->d[4]; sv[5] = r->a[0]; sv[6] = r->a[1]; sv[7] = r->a[2];
    sv[8] = r->a[3];
    r->a[7] = sp - 36u;                          /* 0x0F456E movem.l d0-d4/a0-a3,-(a7) */
    for (i = 0; i < 9; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    d1 = rd16(m, a1 + 0x0480u);                  /* 0x0F4578 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((d1 >> 1) & 0xFFFFu); /* 0x0F457C lsr.w #1 */
    r->d[1] = d1;

    d2 = (r->d[2] & 0xFFFF0000u) | 0x0001u;      /* 0x0F45CA move.w #1,d2 */
    d4 = (r->d[4] & 0xFFFF0000u) | 0x0004u;      /* 0x0F45CE move.w #4,d4 */
    r->d[2] = d2; r->d[4] = d4;

    for (;;) {                                   /* 0x0F45D4 outer dbra d4 */
        d3 = (r->d[3] & 0xFFFF0000u) | 0x0001u;  /* 0x0F45D4 moveq #1,d3 */
        r->d[3] = d3;
        for (;;) {                               /* 0x0F45D6 inner */
            d0 = (d2 & 0xFFFFu) - 1u;            /* 0x0F45D6-0x0F45D8 subi.w #1,d0 */
            d0 = (d0 << 3) & 0xFFFFu;            /* 0x0F45DC asl.w #3,d0 */
            d0 = (d0 & 0xFF00u) | (((d0 & 0xFFu) + (d3 & 0xFFu)) & 0xFFu); /* 0x0F45DE add.b d3,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            a3 = (uint32_t)((int32_t)(a5 - 0x71FAu) + (int32_t)(int16_t)(uint16_t)d0 * 2);
            if (rd16(m, a3) != 0u) {             /* 0x0F45E6 tst.w (a3) */
                a2 = (uint32_t)((int32_t)(a5 - 0x7219u) + (int32_t)(int16_t)(uint16_t)d0);
                d0 = rd8(m, a2);                 /* 0x0F45F0 move.b (a2),d0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                if (d0 != 0u) {                  /* 0x0F45F2 beq */
                    wr16(m, a3, 0u);             /* 0x0F45F4 */
                    wr8(m, a2, 0u);              /* 0x0F45F6 */
                    a2 = a5 - 0x72C0u;           /* 0x0F45F8 */
                    wr16(m, a2, 0x058Fu);        /* 0x0F45FC */
                    wr8(m, a2 + 2u, (uint8_t)(d2 & 0xFFu)); /* 0x0F4600 */
                    wr8(m, a2 + 3u, (uint8_t)(d3 & 0xFFu)); /* 0x0F4602 */
                    wr8(m, a2 + 4u, (uint8_t)(d0 & 0xFFu)); /* 0x0F4604 */
                    push_long(m, r, 0x000F460Au); /* 0x0F4606 bsr.w $f4238 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);
                    r->a[1] = a1;
                    if (Bb_0F4238(m, r) < 0)
                        return -1;
                    d1 = (d1 & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
                    a1 = r->a[1];
                }
            }
            d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F460A */
            r->d[3] = d3;
            if ((d3 & 0xFFFFu) > 0x0008u)         /* 0x0F460C-0x0F4610 bls */
                break;
        }
        d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F4612 */
        r->d[2] = d2;
        d4 = (d4 - 1u) & 0xFFFFu;                 /* 0x0F4614 dbra d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        if (d4 == 0xFFFFu)
            break;
    }

    d1 = (d1 & 0xFFFF0000u) | (((d1 & 0xFFFFu) + (d1 & 0xFFFFu)) & 0xFFFFu); /* 0x0F4618 */
    r->d[1] = d1;
    wr16(m, a1 + 0x0480u, (uint16_t)d1);          /* 0x0F461A */

    for (i = 0; i < 9; i++)                       /* 0x0F461E movem.l (a7)+ */
        sv[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7];
    r->a[3] = sv[8];
    r->a[7] = sp + 4u;                            /* 0x0F4620 lea (a7),a7 ; rts */
    return 0;
}

int Bb_00BE4C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00BE52u);                  /* 0x00BE4C jsr $c97c8.l */
    if (h_0C97C8(m, r) < 0)
        return -1;
    push_long(m, r, 0x00BE58u);                  /* 0x00BE52 jsr $f456e.l */
    if (h_0F456E(m, r) < 0)
        return -1;
    push_word(m, r, 5u);                         /* 0x00BE58 move.w #$5,-(a7) */
    /* 0x00BE5C dc.w $a015: sound service; capture exit. */
    return 0;
}

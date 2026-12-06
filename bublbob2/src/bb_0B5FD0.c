/* ROM 0x0B5FD0: per-frame step of the round-banner/bonus counter: run
 * 0x0AB9D8 and 0x0B6244, age the 0x6DB9/0x6DB8 countdown when the 0x6DC8
 * word is set, then for the two banner slots (D7 = 1, 0) clear their 0x6DCC
 * table entry (0x0B6034), refresh it (0x0B6050) and, when the slot's byte at
 * A5+0x6DC8+D7 is non-zero, step it (0x0B62B0). Finally mark A5+0x6DC7 = 1.
 *
 * The entry is a task body (`addq.l #$2,a7`), so the capture stops at the rts
 * at 0x0B601A: a synthetic jsr cannot leave a matching 2-byte frame.
 * Fix: write 0x0B6050's movem.l d0-d7 save before calling it. */
#include "bb_auto.h"

int Bb_0B5FD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    r->a[7] = sp + 2u;                         /* 0x0B5FD0 addq.l #$2,a7 */

    push_long(m, r, 0x000B5FD8u);              /* 0x0B5FD2 jsr $ab9d8.l */
    if (Bb_0AB9D8(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B5FDCu);              /* 0x0B5FD8 bsr.w $b6244 */
    if (Bb_0B6244(m, r) < 0)
        return -1;

    if (rd16(m, a5 + 0x6DC8u) != 0u) {         /* 0x0B5FDC tst.w $6dc8(a5) */
        uint8_t b = rd8(m, a5 + 0x6DB9u);      /* 0x0B5FE2 subq.b #1,$6db9(a5) */
        wr8(m, a5 + 0x6DB9u, (uint8_t)(b - 1u));
        if (b != 0u)                           /* 0x0B5FE6 bcc.w $b601c */
            return -1;                         /* 0x0B601C (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x6DB9u, 0x3Bu);           /* 0x0B5FE8 move.b #$3b,$6db9(a5) */
        b = rd8(m, a5 + 0x6DB8u);              /* 0x0B5FEE subq.b #1,$6db8(a5) */
        wr8(m, a5 + 0x6DB8u, (uint8_t)(b - 1u));
        if (b != 0u)                           /* 0x0B5FF2 bcc.w $b601c */
            return -1;                         /* 0x0B601C (no capture reaches it yet, not counted) */
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x0001u; /* 0x0B5FF4 move.w #$1,d7 */
    for (;;) {
        push_long(m, r, 0x000B5FFCu);          /* 0x0B5FF8 bsr.w $b6034 */
        if (Bb_0B6034(m, r) < 0)
            return -1;
        push_long(m, r, 0x000B6000u);          /* 0x0B5FFC bsr.w $b6050 */
        /* 0x0B6050 movem.l d0-d7,-(a7): its translation keeps the save in a
         * local array, so write the frame here. */
        wr32(m, r->a[7] - 32u, r->d[0]);
        wr32(m, r->a[7] - 28u, r->d[1]);
        wr32(m, r->a[7] - 24u, r->d[2]);
        wr32(m, r->a[7] - 20u, r->d[3]);
        wr32(m, r->a[7] - 16u, r->d[4]);
        wr32(m, r->a[7] - 12u, r->d[5]);
        wr32(m, r->a[7] -  8u, r->d[6]);
        wr32(m, r->a[7] -  4u, r->d[7]);
        if (Bb_0B6050(m, r) < 0)
            return -1;
        v = rd8(m, a5 + 0x6DC8u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) | v; /* 0x0B6000 bfextu $6dc8(a5,d7.w){0:8},d6 */
        if (v != 0u) {                         /* 0x0B6008 beq.w $b6010 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(v - 1u); /* 0x0B600A subq.w #1,d6 */
            push_long(m, r, 0x000B6010u);      /* 0x0B600C bsr.w $b62b0 */
            if (Bb_0B62B0(m, r) < 0)
                return -1;
        }
        v = (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x0B6010 dbra d7,$b5ff8 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | v;
        if (v == 0xFFFFu)
            break;
    }
    wr8(m, a5 + 0x6DC7u, 1u);                  /* 0x0B6014 move.b #$1,$6dc7(a5) */
    /* 0x0B601A rts: the captured post state is taken before it executes. */
    return 0;
}

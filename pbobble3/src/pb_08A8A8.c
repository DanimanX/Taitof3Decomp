/* ROM 0x08A8A8: draw a NUL-terminated ASCII string at A0 with 8px advance via Pb_002A70 using glyph table 0x08A98C. */
#include "pb_auto.h"

int Pb_08A8A8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;                                 /* 0x08A8A8 movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);

    r->a[1] = 0x0008A98Cu;                          /* 0x08A8AC lea.l $8a98c.l, a1 */
    r->d[3] = set_word(r->d[3], 0u);                /* 0x08A8B2 clr.w d3 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]);               /* 0x08A8B4 move.b (a0)+, d3 */
        r->a[0] += 1u;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x08A8B6 beq.b $8a8f4 */
            break;
        }
        ch = (uint8_t)(ch - 0x20u);                 /* 0x08A8B8 subi.b #$20, d3 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 2)); /* 0x08A8BC lsl.w #$2, d3 */

        r->d[4] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]); /* 0x08A8BE move.l (a1, d3.w), d4 */
        if (r->d[4] != 0u) {                        /* 0x08A8C2 beq.b $8a8f0 */
            push_long(m, r, r->d[0]);               /* 0x08A8C4 movem.l d0, -(a7) */
            if (r->d[4] == 0x000152F0u) {           /* 0x08A8C8..0x08A8CE cmpi.l #$152f0, d4 ; bne.b */
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 4u)); /* 0x08A8D0 subq.w #$4, d0 */
            }
            push_word(m, r, 0u);                    /* 0x08A8D2 move.w #$0, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x08A8D6 move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x08A8D8 move.w d1, -(a7) */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x08A8DA move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* 0x08A8DC move.w #$0, -(a7) */
            push_long(m, r, r->d[4]);               /* 0x08A8E0 move.l d4, -(a7) */
            push_long(m, r, 0x0008A8E8u);           /* 0x08A8E2 jsr $2a70.l */
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;                       /* 0x08A8E8 lea.l $e(a7), a7 */
            r->d[0] = rd32(m, r->a[7]);             /* 0x08A8EC movem.l (a7)+, d0 */
            r->a[7] += 4u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x08A8F0 addq.w #$8, d0 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A8F4 movem.l (a7)+, d0-d4/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                  /* 0x08A8F8 rts */
    return 0;
}

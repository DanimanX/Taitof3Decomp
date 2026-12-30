/* ROM 0x08A8FA: draw a NUL-terminated ASCII string at A0 with 16px advance via Pb_002A70 using glyph table 0x08AA8C. */
#include "pb_auto.h"

int Pb_08A8FA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;                                 /* 0x08A8FA movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);

    r->a[1] = 0x0008AA8Cu;                          /* 0x08A8FE lea.l $8aa8c.l, a1 */
    r->d[3] = set_word(r->d[3], 0u);                /* 0x08A904 clr.w d3 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]);               /* 0x08A906 move.b (a0)+, d3 */
        r->a[0] += 1u;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x08A908 beq.b $8a936 */
            break;
        }
        ch = (uint8_t)(ch - 0x20u);                 /* 0x08A90A subi.b #$20, d3 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 2)); /* 0x08A90E lsl.w #$2, d3 */

        r->d[4] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]); /* 0x08A910 move.l (a1, d3.w), d4 */
        if (r->d[4] != 0u) {                        /* 0x08A914 beq.b $8a930 */
            push_word(m, r, 0u);                    /* 0x08A916 move.w #$0, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x08A91A move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x08A91C move.w d1, -(a7) */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x08A91E move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* 0x08A920 move.w #$0, -(a7) */
            push_long(m, r, r->d[4]);               /* 0x08A924 move.l d4, -(a7) */
            push_long(m, r, 0x0008A92Cu);           /* 0x08A926 jsr $2a70.l */
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;                       /* 0x08A92C lea.l $e(a7), a7 */
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x10u)); /* 0x08A930 addi.w #$10, d0 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A936 movem.l (a7)+, d0-d4/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                  /* 0x08A93A rts */
    return 0;
}

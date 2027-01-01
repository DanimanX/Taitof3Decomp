/* ROM 0x0931D4: draw NUL-terminated string A0 at (D0.w, D1.w) pal D2.w using glyph sprite table 0x0930D4 via Pb_002A70. */
#include "pb_auto.h"

int Pb_0931D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint16_t d3w;
    uint32_t d4;

    r->a[7] = save_sp;                              /* 0x0931D4 movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);

    r->a[1] = 0x000930D4u;                          /* 0x0931D8 lea.l $930d4.l, a1 */
    r->d[3] = set_word(r->d[3], 0u);                /* 0x0931DE clr.w d3 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]++);             /* 0x0931E0 move.b (a0)+, d3 */
        uint8_t idx8;

        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0931E2 beq.b $9320e */
            break;
        }
        idx8 = (uint8_t)(ch - 0x20u);               /* 0x0931E4 subi.b #$20, d3 */
        d3w = (uint16_t)(((r->d[3] & 0xFF00u) | idx8) << 2); /* 0x0931E8 lsl.w #$2, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        d4 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d3w); /* 0x0931EA move.l (a1, d3.w), d4 */
        r->d[4] = d4;
        if (d4 != 0u) {                             /* 0x0931EE beq.b $9320a */
            push_word(m, r, 0u);                    /* 0x0931F0 move.w #$0, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0931F4 move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0931F6 move.w d1, -(a7) */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x0931F8 move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* 0x0931FA move.w #$0, -(a7) */
            push_long(m, r, d4);                    /* 0x0931FE move.l d4, -(a7) */
            push_long(m, r, 0x00093206u);           /* 0x093200 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;                         /* 0x093206 lea.l $e(a7), a7 */
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 8u)); /* 0x09320A addq.w #$8, d0 */
        /* 0x09320C bra.b $931e0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09320E movem.l (a7)+, d0-d4/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x093212 rts */
    return 0;
}

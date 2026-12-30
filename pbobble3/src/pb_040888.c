/* ROM 0x040888: render NUL-terminated string A0 at (D0, D1) using sprite descriptor table 0x12225A and legacy callee 0x002AE0. */
#include "pb_auto.h"

/* Helper for mid-instruction entry 0x002AE0 (inside 0x002ACA): emit sprite word into (A0), advance A0 by 8 and A1 by 2, and increment A5-0x2362. */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                              /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                                 /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)d0;                            /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (uint8_t)d0); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                               /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                       /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x002AF8 rts */
    return 0;
}

int Pb_040888(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;

    r->a[7] = save_sp;                              /* 0x040888 movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    r->a[1] = 0x0012225Au;                          /* 0x04088C lea.l $12225a.l, a1 */
    r->d[2] &= 0xFFFF0000u;                         /* 0x040892 clr.w d2 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]);               /* 0x040894 move.b (a0)+, d2 */
        uint16_t d2w;
        uint32_t d3;

        r->a[0] += 1u;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x040896 beq.b $408c4 */
            break;
        }
        d2w = (uint16_t)((uint8_t)(ch - 0x20u) << 2); /* 0x040898..0x04089C subi.b #$20, d2 ; lsl.w #$2, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        d3 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d2w); /* 0x04089E move.l (a1, d2.w), d3 */
        r->d[3] = d3;
        if (d3 != 0u) {                             /* 0x0408A2 beq.b $408c0 */
            push_word(m, r, 0u);                    /* 0x0408A4 move.w #$0, -(a7) */
            push_word(m, r, 0x0126u);               /* 0x0408A8 move.w #$126, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0408AC move.w d1, -(a7) */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x0408AE move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* 0x0408B0 move.w #$0, -(a7) */
            push_long(m, r, d3);                    /* 0x0408B4 move.l d3, -(a7) */
            push_long(m, r, 0x000408BCu);           /* 0x0408B6 jsr $2ae0.l */
            if (sub_002AE0(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;                         /* 0x0408BC lea.l $e(a7), a7 */
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x0408C0 addq.w #$8, d0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0408C4 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x0408C8 rts */
    return 0;
}

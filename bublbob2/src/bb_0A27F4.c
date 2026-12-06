/* ROM 0x0A27F4: draw 16x16 credits strings from script *(A5+0x2748) relative to
 * (A5+0x2750, A5+0x2751) into pivot tile RAM (0x630000) and playfield attr RAM (0x61C000).
 *
 * Fixed (stack check): the movem.l d0-d7/a0-a4,-(a7) save frame (D0 at SP-52
 * up to A4 at SP-4) and its restore are now written. */
#include "bb_auto.h"

int Bb_0A27F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d[8], sv_a[5];
    uint32_t a0;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x0A27F4 movem.l d0-d7/a0-a4,-(a7) */
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];
    r->a[7] = sp - 52u;
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + 32u + (uint32_t)i * 4u, sv_a[i]);

    a0 = rd32(m, a5 + 0x2748u);                /* 0x0A27F8 movea.l $2748(a5),a0 */

    if (a0 == 0u) {                            /* 0x0A2800-0x0A2806 cmpa.l #0,a0 ; beq */
        /* 0x0A2806 (no capture reaches it yet, not counted) */
        goto out;                              /* 0x0A28D8 bra -> movem (a7)+ ; rts */
    }

    for (;;) {
        uint8_t c = rd8(m, a0++);              /* 0x0A280A move.b (a0)+,d0 */
        int16_t x, y, off_a1, off_a4;
        uint32_t a1, a4;

        if (c == 0xFFu)                        /* 0x0A280C-0x0A2810 cmpi.b #$ff,d0 ; beq */
            break;
        x = (int16_t)(int8_t)(c - rd8(m, a5 + 0x2750u)); /* 0x0A2814-0x0A281C */
        y = (int16_t)(int8_t)(rd8(m, a0++) - rd8(m, a5 + 0x2751u)); /* 0x0A2822-0x0A282C */
        off_a1 = (int16_t)(((int16_t)(x << 5) + y) << 5); /* 0x0A2820-0x0A2832 */
        a1 = 0x00630000u + (uint32_t)(int32_t)off_a1; /* 0x0A2834 lea $630000(d0.w),a1 */
        off_a4 = (int16_t)((int16_t)(y << 6) + x); /* 0x0A283C-0x0A283E */
        a4 = 0x0061C000u + (uint32_t)(int32_t)off_a4 * 2u; /* 0x0A2840 lea $61c000(d3.w*2),a4 */

        for (;;) {
            static const uint32_t dst_off[4] = { 0u, 0x400u, 0x20u, 0x420u };
            uint8_t ch = rd8(m, a0++);         /* 0x0A2848 move.b (a0)+,d0 */
            uint32_t a2;
            int q, i;

            if (ch == 0u)                      /* 0x0A284A beq.b $a280a */
                break;
            a2 = rd32(m, 0x000A361Au + (uint32_t)ch * 4u) + 2u; /* 0x0A2850-0x0A2856 */
            for (q = 0; q < 4; q++) {          /* 0x0A285A-0x0A28B8 */
                uint32_t tile = (uint32_t)rd16(m, a2 + (uint32_t)q * 2u) << 5;
                uint32_t src = 0x00021254u + tile;
                uint32_t dst = a1 + dst_off[q];

                for (i = 0; i < 8; i++)
                    wr32(m, dst + (uint32_t)i * 4u, rd32(m, src + (uint32_t)i * 4u));
            }
            a1 += 0x800u;                      /* 0x0A28BE adda.w #$800,a1 */
            wr32(m, a4, 0x1E001E00u);          /* 0x0A28C2 move.l #$1e001e00,(a4) */
            wr32(m, a4 + 0x80u, 0x1E001E00u);  /* 0x0A28C8 move.l #$1e001e00,$80(a4) */
            a4 += 4u;                          /* 0x0A28D0 adda.w #$4,a4 */
        }
    }

out:
    for (i = 0; i < 8; i++)                    /* 0x0A28D8 movem.l (a7)+,d0-d7/a0-a4 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)i * 4u);
    r->a[7] = sp;
    r->a[7] += 4u;                             /* 0x0A28DC rts */
    return 0;
}

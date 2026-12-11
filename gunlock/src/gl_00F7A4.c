/* ROM 0x00F7A4: draw a scanline/tile strip from the current row D3 to the
 * clamped endpoint D1 (0xE0 going up, -1 going down) into the two tile planes
 * at A2 (bytes at A2+0x4000, scroll words at A2, tiles at A2+0x6000), then
 * repeat with the endpoints read from the strip table at A4 (long start,
 * word divisor) until the table is exhausted (D7) or the divider overflows.
 * D0 = D6 - row (strip base row). Clears the two boundary words of the list
 * whose pointer is at A5-0x5CA0. */
#include "gl_auto.h"

#define W16(r, v) ((r) = ((r) & 0xFFFF0000u) | (uint16_t)(v))

int Gl_00F7A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];

    /* 0x00F7A4: clamp the first endpoint to 0xE0 (up) or -1 (down). */
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d4) {   /* 0x00F7A4 cmp.w d4, d1 ; ble 0xF7B4 */
        W16(d1, 0x00E0u);                                  /* 0x0000F7A8 move.w #$e0, d1 */
    } else {
        d1 = 0xFFFFFFFFu;                                  /* 0x0000F7B4 moveq #$ff, d1 */
    }
    if ((uint16_t)d1 == (uint16_t)d3)                      /* 0x0000F7AC/0x0000F7B6 bne */
        goto finish;                                       /* 0x0000F7B0/0x0000F7BA bra $f83a */

    for (;;) {
        if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)  /* 0x0000F7D0 blt */
            goto back;

        /* 0x0000F7D2: upward strip, D0 = row - base row. */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a4);             /* 0x0000F7D2 move.w (a4)+, d2 */
        a4 += 2u;
        do {
            wr8(m, a2 + 0x4000u + (uint32_t)((int16_t)(uint16_t)d3 * 2),
                (uint8_t)d2);                              /* 0x0000F7D8 move.b d2, $4000(a2,d3.w*2) */
            W16(d0, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
            W16(d0, (uint16_t)d0 & 0x01FFu);               /* 0x00F7DE andi.w #$1ff, d0 */
            wr16(m, a2 + (uint32_t)((int16_t)(uint16_t)d3 * 2), (uint16_t)d0); /* 0x0000F7E2 */
            W16(d0, (uint16_t)((uint16_t)d0 - 1u));        /* 0x00F7E6 subq.w #$1, d0 */
            wr16(m, a2 + 0x6000u + (uint32_t)((int16_t)(uint16_t)d3 * 2),
                 rd16(m, a3 + (uint32_t)((int16_t)(uint16_t)d2 * 2))); /* 0x0000F7E8 */
            W16(d3, (uint16_t)((uint16_t)d3 + 1u));        /* 0x0000F7F0 addq.w #$1, d3 */
        } while ((uint16_t)d3 != (uint16_t)d1);            /* 0x0000F7F2 bne $f7d8 */
        goto next;

back:
        /* 0x0000F800: downward strip, D0 = row - base row. */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a4);             /* 0x0000F800 move.w (a4)+, d2 */
        a4 += 2u;
        do {
            wr8(m, a2 + 0x4000u + (uint32_t)((int16_t)(uint16_t)d3 * 2),
                (uint8_t)d2);                              /* 0x0000F806 */
            W16(d0, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
            W16(d0, (uint16_t)d0 & 0x01FFu);               /* 0x00F80C andi.w #$1ff, d0 */
            wr16(m, a2 + (uint32_t)((int16_t)(uint16_t)d3 * 2), (uint16_t)d0); /* 0x0000F810 */
            W16(d0, (uint16_t)((uint16_t)d0 + 1u));        /* 0x00F814 addq.w #$1, d0 */
            wr16(m, a2 + 0x6000u + (uint32_t)((int16_t)(uint16_t)d3 * 2),
                 rd16(m, a3 + (uint32_t)((int16_t)(uint16_t)d2 * 2))); /* 0x0000F816 */
            W16(d3, (uint16_t)((uint16_t)d3 - 1u));        /* 0x0000F81E subq.w #$1, d3 */
        } while ((uint16_t)d3 != (uint16_t)d1);            /* 0x0000F820 bne $f806 */

next:   /* 0x0000F7F6 / 0x0000F824 */
        W16(d6, (uint16_t)((uint16_t)d6 - 1u));
        W16(d7, (uint16_t)((uint16_t)d7 - 1u));            /* 0x0000F7F8 dbra d7, $f7be */
        if ((uint16_t)d7 == 0xFFFFu)
            goto finish;

        /* 0x0000F7BE: next endpoint from the strip table. */
        d1 = rd32(m, a4) - a1;                             /* 0x0000F7BE move.l (a4)+, d1 ; sub.l a1, d1 */
        a4 += 4u;
        {
            int32_t dividend = (int32_t)d1;                /* 0x0000F7C2 divs.w (a4)+, d1 */
            int16_t divisor = (int16_t)rd16(m, a4);
            a4 += 2u;
            int64_t q;
            if (divisor == 0)
                return -1;                                 /* divide by zero, no capture reaches it */
            q = (int64_t)dividend / (int64_t)divisor;
            if (q < -32768 || q > 32767)                   /* 0x0000F7C4 bvs $f7ba */
                goto finish;
            d1 = ((uint32_t)(uint16_t)(dividend % (int32_t)divisor) << 16)
                 | (uint16_t)(int16_t)q;
        }
        W16(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d4));   /* 0x0000F7C6 add.w d4, d1 */
        if ((uint16_t)d1 >= (uint16_t)d5)                   /* 0x0000F7C8 bcc $f7a4 */
            goto clamp_or_draw;
        if ((uint16_t)d1 == (uint16_t)d3) {                 /* 0x0000F7CC beq $f82e */
            W16(d6, (uint16_t)((uint16_t)d6 - 1u));         /* 0x0000F82E */
            a4 += 2u;                                      /* 0x0000F830 addq.l #$2, a4 */
            W16(d7, (uint16_t)((uint16_t)d7 - 1u));         /* 0x0000F832 dbra d7, $f7be */
            if ((uint16_t)d7 == 0xFFFFu)
                goto finish;
            continue;
        }
        continue;

clamp_or_draw:                                             /* 0x00F7A4 */
        if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d4) {
            W16(d1, 0x00E0u);
        } else {
            d1 = 0xFFFFFFFFu;
        }
        if ((uint16_t)d1 == (uint16_t)d3)
            goto finish;
    }

finish: /* 0x00F83A */
    r->a[0] = rd32(m, a5 - 0x5CA0u);
    wr16(m, r->a[0] - 2u, 0u);
    wr16(m, r->a[0] + 0x1C0u, 0u);
    r->a[4] = a4;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[7] += 4u;
    return 0;
}

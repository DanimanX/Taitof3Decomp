/* ROM 0x00636A: draw tile blocks from script list at SP+4 (map ptr, attr,
 * Stack fix: movem.l save at entry.
 * col, row; terminated by map ptr == 0) into 0x630000 and 0x61C000. */
#include "bb_auto.h"

int Bb_00636A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d[8], sv_a[5];
    uint32_t a0, a1, a2, a3, a4;
    uint32_t d0, d1, d2, d5;
    uint16_t d3, d4, d6, d7;
    int i;

    for (i = 0; i < 8; i++)
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];                      /* 0x00636A movem.l d0-d7/a0-a4,-(a7) */

    push_movem(m, r, 0x1FFFu);                  /* 0x00636A movem.l d0-d7/a0-a4,-(a7) */
    a0 = rd32(m, sp + 4u);                      /* 0x00636E movea.l $38(a7),a0 */
    d2 = r->d[2];
    d5 = r->d[5];
    for (;;) {
        a1 = rd32(m, a0);                       /* 0x006372 movea.l (a0)+,a1 */
        a0 += 4u;
        if (a1 == 0u)                           /* 0x006374-0x00637A cmpa.l #0,a1 ; beq */
            break;
        d7 = rd16(m, a0); a0 += 2u;             /* 0x00637E move.w (a0)+,d7 */
        wr16(m, a5 - 0x0B04u, rd16(m, a0));     /* 0x006380 move.w (a0)+,-$b04(a5) */
        a0 += 2u;
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);  /* 0x006384 move.w (a0)+,d2 */
        a0 += 2u;
        d6 = (uint8_t)(rd8(m, a1++) - 1u);      /* 0x006386-0x00638A width - 1 */
        d3 = (uint8_t)(rd8(m, a1++) - 1u);      /* 0x00638C-0x006390 height - 1 */
        for (;;) {
            d4 = d6;                            /* 0x006392 move.w d6,d4 */
            d5 = (d5 & 0xFFFF0000u) | rd16(m, a5 - 0x0B04u); /* 0x006394 */
            for (;;) {
                d0 = (uint32_t)rd16(m, a1) << 5; /* 0x006398-0x0063A0 */
                a1 += 2u;
                a4 = 0x00021254u + d0;          /* 0x0063A2-0x0063A8 */
                d0 = d5 & 0x3Fu;                /* 0x0063AA bfextu d5{26:6},d0 */
                d0 = (uint16_t)(d0 << 5);       /* 0x0063AE lsl.w #5,d0 */
                d1 = d2 & 0x1Fu;                /* 0x0063B0 bfextu d2{27:5},d1 */
                d0 = (uint16_t)(d0 + d1);       /* 0x0063B4 add.w d1,d0 */
                d0 = (uint16_t)(d0 << 5);       /* 0x0063B6 lsl.w #5,d0 */
                a2 = 0x00630000u + d0;          /* 0x0063B8-0x0063BE */
                for (i = 0; i < 8; i++) {       /* 0x0063C0-0x0063CE */
                    wr32(m, a2, rd32(m, a4));
                    a4 += 4u;
                    a2 += 4u;
                }
                d0 = d5 & 0x3Fu;                /* 0x0063D0 bfextu d5{26:6},d0 */
                d0 = (uint16_t)(d0 << 1);       /* 0x0063D4 lsl.w #1,d0 */
                d1 = d2 & 0x3Fu;                /* 0x0063D6 bfextu d2{26:6},d1 */
                d1 = (uint16_t)(d1 << 7);       /* 0x0063DA lsl.w #7,d1 */
                d0 = (uint16_t)(d0 + d1);       /* 0x0063DC add.w d1,d0 */
                a3 = 0x0061C000u + d0;          /* 0x0063DE-0x0063E4 */
                wr16(m, a3, d7);                /* 0x0063E6 move.w d7,(a3) */
                d5 += 1u;                       /* 0x0063E8 addq.l #1,d5 */
                if (d4-- == 0u)                 /* 0x0063EA dbra d4,$6398 */
                    break;
            }
            d2 += 1u;                           /* 0x0063EE addq.l #1,d2 */
            if (d3-- == 0u)                     /* 0x0063F0 dbra d3,$6392 */
                break;
        }
    }

    for (i = 0; i < 8; i++)                     /* 0x0063F8 movem.l (a7)+,d0-d7/a0-a4 */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    r->a[7] = sp + 4u;                          /* 0x0063FC rts */
    return 0;
}

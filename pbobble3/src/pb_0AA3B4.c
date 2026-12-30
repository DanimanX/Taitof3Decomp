/* ROM 0x0AA3B4: draw 1P/2P character-portrait/HUD sprite entries from table 0x0AA844 indexed by A0+0x3F via Pb_002A70. */
#include "pb_auto.h"

int Pb_0AA3B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = 0x000AA844u;                      /* 0x0AA3B4 lea.l $aa844.l, a2 */
    uint32_t d0 = (uint32_t)rd8(m, r->a[0] + 0x3Fu); /* 0x0AA3BA..0x0AA3BC moveq #0, d0; move.b $3f(a0), d0 */
    uint16_t d0w, d3w, d4w, d5w;

    r->a[2] = a2;
    r->d[0] = d0;
    if ((uint8_t)d0 >= 8u) {                        /* 0x0AA3C0..0x0AA3C4 cmpi.b #$8, d0; bcc.w $aa4e6 */
        r->a[7] = sp + 4u;                          /* 0x0AA4E6 rts */
        return 0;
    }

    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0AA3C8 movea.l (a2, d0.w * 4), a2 */
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AA3CC..0x0AA3D4 btst.b #$7, $41f83e.l; bne.b $aa3e8 */
        d0w = rd16(m, a2);                          /* 0x0AA3D6 move.w (a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3D8 (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 2u);                     /* 0x0AA3DC move.w $2(a2), d3 */
        d4w = 0u;                                   /* 0x0AA3E0 move.w #$0, d4 */
    } else {
        d0w = rd16(m, a2);                          /* 0x0AA3E8 move.w (a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3EA (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 4u);                     /* 0x0AA3EE move.w $4(a2), d3 */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0AA3F2..0x0AA3FA cmpi.w #$3, $41f76c.l; bne.w $aa42e */
            uint16_t w772 = rd16(m, 0x0041F772u);
            if (w772 == 0x001Au || w772 == 0x000Au) { /* 0x0AA3FE..0x0AA410 */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AA412..0x0AA41A */
                    d3w = rd16(m, a2 + 2u);         /* 0x0AA42A move.w $2(a2), d3 */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AA41E..0x0AA426 */
                d3w = rd16(m, a2 + 2u);             /* 0x0AA42A move.w $2(a2), d3 */
            }
        }
        d4w = 2u;                                   /* 0x0AA42E move.w #$2, d4 */
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    a2 += 8u;                                       /* 0x0AA432 adda.l #$8, a2 */
    r->a[2] = a2;

    for (;;) {
        uint16_t d1w, d2w;
        uint32_t a1;
        uint8_t flip = (rd8(m, 0x0041F83Eu) & 0x80u) ? 1u : 0u;
        uint16_t arg_d3;
        uint32_t ret_pc;

        push_long(m, r, r->d[0]);                   /* 0x0AA438 movem.l d0, -(a7) */
        push_long(m, r, a2);                        /* 0x0AA43C movem.l a2, -(a7) */
        a2 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x0AA440 adda.w d4, a2 */
        d1w = rd16(m, a2);                          /* 0x0AA442 move.w (a2), d1 */
        a2 = rd32(m, r->a[7]);                      /* 0x0AA444 movem.l (a7)+, a2 */
        r->a[7] += 4u;

        d2w = rd16(m, a2 + 4u);                     /* 0x0AA448 move.w $4(a2), d2 */
        a1 = rd32(m, a2 + 8u);                      /* 0x0AA44C movea.l $8(a2), a1 */
        d5w = rd16(m, a2 + 6u);                     /* 0x0AA450 move.w $6(a2), d5 */

        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[2] = a2;

        if (d5w != 0u) {                            /* 0x0AA454 beq.b $aa498 */
            arg_d3 = d5w;
            ret_pc = flip ? 0x000AA492u : 0x000AA476u;
        } else {
            arg_d3 = d3w;
            ret_pc = flip ? 0x000AA4D4u : 0x000AA4B8u;
        }

        push_word(m, r, (uint16_t)flip);            /* 0x0AA460/7C/A2/BE */
        push_word(m, r, arg_d3);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0x0000u);
        push_long(m, r, a1);
        push_long(m, r, ret_pc);                    /* jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) {
            return -1;
        }
        r->a[7] += 14u;                             /* lea.l $e(a7), a7 */

        a2 += 0x0Cu;                                /* 0x0AA4D8 adda.l #$c, a2 */
        r->a[2] = a2;
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0AA4DE movem.l (a7)+, d0 */
        r->a[7] += 4u;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        if (d0w == 0u) {                            /* 0x0AA4E2 dbra d0, $aa438 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

    r->a[7] = sp + 4u;                              /* 0x0AA4E6 rts */
    return 0;
}

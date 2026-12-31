/* ROM 0x007210: debug/menu number editor (1..65) for field +0x0E/+0x0C of *(A5-0x4B4) with bar gauge and trap #5 loop. */
#include "pb_auto.h"

int Pb_007210(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x007210u: goto L_007210;
    case 0x007228u: goto L_007228;
    case 0x007316u: goto L_007316;
    default: return -1;
    }

L_007210:
    {
        uint32_t a0 = rd32(m, a5 - 0x4B4u);          /* 0x007210 movea.l -$4b4(a5), a0 */
        uint16_t v = (uint16_t)(rd16(m, a0 + 0x0Eu) - 1u); /* 0x007214..0x00721A */
        r->a[0] = a0;
        if ((int16_t)v < 0) {                       /* 0x00721E bpl.w $7226 */
            v = 0u;                                 /* 0x007222 clr.w -$4b0(a5) */
        }
        wr16(m, a5 - 0x4B0u, v);
        r->pc = 0x00007226u;                        /* 0x007226 trap #$5 */
        return 0;
    }

L_007228:
    {
        uint32_t a0 = rd32(m, a5 - 0x562u);          /* 0x007228 movea.l -$562(a5), a0 */
        uint16_t d0w, d1w, d2w;
        uint32_t d3, d4, save_d0, save_a0, save_loop;

        r->a[0] = a0;
        push_long(m, r, a0);                        /* 0x00722C move.l a0, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x00722E move.w #$6, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x007232 move.w #$3, -(a7) */
        push_word(m, r, 0x000Eu);                   /* 0x007236 move.w #$e, -(a7) */
        push_long(m, r, 0x00007240u);               /* 0x00723A jsr $5f96.l */
        if (Pb_005F96(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x007240 lea.l $a(a7), a7 */

        save_d0 = r->a[7] - 4u;                     /* 0x007244 movem.l d0, -(a7) */
        r->a[7] = save_d0;
        wr32(m, save_d0, r->d[0]);
        save_a0 = r->a[7] - 4u;                     /* 0x007248 movem.l a0, -(a7) */
        r->a[7] = save_a0;
        wr32(m, save_a0, r->a[0]);

        push_word(m, r, 0x0001u);                   /* 0x00724C move.w #$1, -(a7) */
        push_word(m, r, 0x0040u);                   /* 0x007250 move.w #$40, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x007254 move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a5 - 0x4B0u));      /* 0x007258 move.w -$4b0(a5), -(a7) */
        d0w = (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x6ACu); /* 0x00725C..0x007260 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);                       /* 0x007262 move.w d0, -(a7) */
        push_long(m, r, 0x0000726Au);               /* 0x007264 jsr $a154.l */
        if (Pb_00A154(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x00726A lea.l $a(a7), a7 */

        r->a[0] = rd32(m, save_a0);                 /* 0x00726E movem.l (a7)+, a0 */
        r->a[7] = save_a0 + 4u;
        wr16(m, a5 - 0x4B0u, (uint16_t)r->d[0]);    /* 0x007272 move.w d0, -$4b0(a5) */
        r->d[0] = rd32(m, save_d0);                 /* 0x007276 movem.l (a7)+, d0 */
        r->a[7] = save_d0 + 4u;

        a0 = rd32(m, a5 - 0x562u);                  /* 0x00727A movea.l -$562(a5), a0 */
        d1w = (uint16_t)(rd16(m, a0) + 1u);         /* 0x00727E,0x007282 */
        d2w = (uint16_t)(rd16(m, a0 + 2u) + 1u);    /* 0x007280,0x007284 */
        a0 += 4u;
        r->a[0] = a0;

        d3 = (uint32_t)d1w * 2u;                    /* 0x007286,0x00728A */
        d4 = (uint32_t)d2w * 0x80u;                 /* 0x007288,0x00728E */
        d3 = set_word(d3, (uint16_t)(d3 + d4));     /* 0x007292 add.w d4, d3 */
        d3 += 0x0061C000u;                          /* 0x007294 addi.l #$61c000, d3 */

        d1w = (uint16_t)(rd16(m, a5 - 0x4B0u) + 1u); /* 0x00729A..0x0072A0 */
        r->d[1] = (uint32_t)d1w;
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = d3;
        r->d[4] = d4;

        save_loop = r->a[7] - 20u;                  /* 0x0072A2 movem.l d0-d2/a0-a1, -(a7) */
        r->a[7] = save_loop;
        wr32(m, save_loop + 0u, r->d[0]);
        wr32(m, save_loop + 4u, r->d[1]);
        wr32(m, save_loop + 8u, r->d[2]);
        wr32(m, save_loop + 12u, r->a[0]);
        wr32(m, save_loop + 16u, r->a[1]);

        push_word(m, r, 0x0008u);                   /* 0x0072A6 move.w #$8, -(a7) */
        push_long(m, r, 0x00000008u);               /* 0x0072AA move.l #$8, -(a7) */
        push_long(m, r, r->d[1]);                   /* 0x0072B0 move.l d1, -(a7) */
        push_long(m, r, d3);                        /* 0x0072B2 move.l d3, -(a7) */
        push_long(m, r, 0x000072BAu);               /* 0x0072B4 jsr $a1e0.l */
        if (Pb_00A1E0(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0072BA lea.l $e(a7), a7 */

        r->d[0] = rd32(m, save_loop + 0u);          /* 0x0072BE movem.l (a7)+, d0-d2/a0-a1 */
        r->d[1] = rd32(m, save_loop + 4u);
        r->d[2] = rd32(m, save_loop + 8u);
        r->a[0] = rd32(m, save_loop + 12u);
        r->a[1] = rd32(m, save_loop + 16u);
        r->a[7] = save_loop + 20u;

        d3 = set_word(r->d[3], (uint16_t)(r->d[3] + 0x12u)); /* 0x0072C2 addi.w #$12, d3 */
        r->d[3] = d3;

        push_word(m, r, 0x0008u);                   /* 0x0072C6 move.w #$8, -(a7) */
        push_long(m, r, d3);                        /* 0x0072CA move.l d3, -(a7) */
        push_word(m, r, 0x0002u);                   /* 0x0072CC move.w #$2, -(a7) */
        push_long(m, r, r->d[1]);                   /* 0x0072D0 move.l d1, -(a7) */
        push_long(m, r, 0x000072D8u);               /* 0x0072D2 jsr $573c.l */
        if (Pb_00573C(m, r) < 0) return -1;
        r->a[7] += 12u;                             /* 0x0072D8 lea.l $c(a7), a7 */

        a0 = rd32(m, a5 - 0x4B4u);                  /* 0x0072DC movea.l -$4b4(a5), a0 */
        r->a[0] = a0;
        wr16(m, a0 + 0x0Eu, (uint16_t)r->d[1]);     /* 0x0072E0 move.w d1, $e(a0) */
        wr16(m, a0 + 0x0Cu, (uint16_t)r->d[1]);     /* 0x0072E4 move.w d1, $c(a0) */

        if ((rd8(m, a5 - 0x6ABu) & 0x30u) == 0u) {  /* 0x0072E8..0x0072F8 */
            r->pc = 0x00007226u;                    /* 0x007226 trap #$5 */
            return 0;
        }

        a0 = rd32(m, a5 - 0x562u);                  /* 0x0072FC movea.l -$562(a5), a0 */
        r->a[0] = a0;
        push_long(m, r, a0);                        /* 0x007300 move.l a0, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x007302 move.w #$3, -(a7) */
        push_word(m, r, 0x000Eu);                   /* 0x007306 move.w #$e, -(a7) */
        push_long(m, r, 0x00007310u);               /* 0x00730A jsr $604a.l */
        if (Pb_00604A(m, r) < 0) return -1;
        r->a[7] += 8u;                              /* 0x007310 lea.l $8(a7), a7 */

        r->pc = 0x00007314u;                        /* 0x007314 trap #$5 */
        return 0;
    }

L_007316:
    r->pc = 0x00007316u;                            /* 0x007316 rts (no capture reaches it yet, not counted) */
    return 0;
}

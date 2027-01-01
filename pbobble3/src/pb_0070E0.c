/* ROM 0x0070E0: debug/menu number editor (0..64) for field +0x0A/+0x08 of *(A5-0x4B4) with bar gauge and trap #5 loop. */
#include "pb_auto.h"

int Pb_0070E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0070E0u: goto L_0070E0;
    case 0x0070F0u: goto L_0070F0;
    case 0x007200u: goto L_007200;
    default: return -1;
    }

L_0070E0:
    {
        uint32_t a0 = rd32(m, a5 - 0x4B4u);          /* 0x0070E0 movea.l -$4b4(a5), a0 */
        uint16_t v = (uint16_t)(rd16(m, a0 + 0x0Au) + 1u); /* 0x0070E4..0x0070EA */
        r->a[0] = a0;
        wr16(m, a5 - 0x4B0u, v);
        r->pc = 0x000070EEu;                        /* 0x0070EE trap #$5 */
        return 0;
    }

L_0070F0:
    {
        uint32_t a0 = rd32(m, a5 - 0x562u);          /* 0x0070F0 movea.l -$562(a5), a0 */
        uint16_t d0w, d1w, d2w;
        uint32_t d3, d4, save_d0, save_a0, save_loop;

        r->a[0] = a0;
        push_long(m, r, a0);                        /* 0x0070F4 move.l a0, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x0070F6 move.w #$6, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x0070FA move.w #$3, -(a7) */
        push_word(m, r, 0x000Eu);                   /* 0x0070FE move.w #$e, -(a7) */
        push_long(m, r, 0x00007108u);               /* 0x007102 jsr $5f96.l */
        if (Pb_005F96(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x007108 lea.l $a(a7), a7 */

        save_d0 = r->a[7] - 4u;                     /* 0x00710C movem.l d0, -(a7) */
        r->a[7] = save_d0;
        wr32(m, save_d0, r->d[0]);
        save_a0 = r->a[7] - 4u;                     /* 0x007110 movem.l a0, -(a7) */
        r->a[7] = save_a0;
        wr32(m, save_a0, r->a[0]);

        push_word(m, r, 0x0001u);                   /* 0x007114 move.w #$1, -(a7) */
        push_word(m, r, 0x0040u);                   /* 0x007118 move.w #$40, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x00711C move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a5 - 0x4B0u));      /* 0x007120 move.w -$4b0(a5), -(a7) */
        d0w = (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x6ACu); /* 0x007124..0x007128 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);                       /* 0x00712A move.w d0, -(a7) */
        push_long(m, r, 0x00007132u);               /* 0x00712C jsr $a154.l */
        if (Pb_00A154(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x007132 lea.l $a(a7), a7 */

        r->a[0] = rd32(m, save_a0);                 /* 0x007136 movem.l (a7)+, a0 */
        r->a[7] = save_a0 + 4u;
        wr16(m, a5 - 0x4B0u, (uint16_t)r->d[0]);    /* 0x00713A move.w d0, -$4b0(a5) */
        r->d[0] = rd32(m, save_d0);                 /* 0x00713E movem.l (a7)+, d0 */
        r->a[7] = save_d0 + 4u;

        a0 = rd32(m, a5 - 0x562u);                  /* 0x007142 movea.l -$562(a5), a0 */
        d1w = (uint16_t)(rd16(m, a0) + 1u);         /* 0x007146,0x00714A */
        d2w = (uint16_t)(rd16(m, a0 + 2u) + 1u);    /* 0x007148,0x00714C */
        a0 += 4u;
        r->a[0] = a0;

        d3 = (uint32_t)d1w * 2u;                    /* 0x00714E,0x007152 */
        d4 = (uint32_t)d2w * 0x80u;                 /* 0x007150,0x007156 */
        d3 = set_word(d3, (uint16_t)(d3 + d4));     /* 0x00715A add.w d4, d3 */
        d3 += 0x0061C000u;                          /* 0x00715C addi.l #$61c000, d3 */

        d1w = (uint16_t)(rd16(m, a5 - 0x4B0u) - 1u); /* 0x007162..0x007168 */
        r->d[1] = (uint32_t)d1w;
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = d3;
        r->d[4] = d4;

        if ((int16_t)d1w >= 0) {                    /* 0x00716A bmi.w $71b0 */
            save_loop = r->a[7] - 20u;              /* 0x00716E movem.l d0-d2/a0-a1, -(a7) */
            r->a[7] = save_loop;
            wr32(m, save_loop + 0u, r->d[0]);
            wr32(m, save_loop + 4u, r->d[1]);
            wr32(m, save_loop + 8u, r->d[2]);
            wr32(m, save_loop + 12u, r->a[0]);
            wr32(m, save_loop + 16u, r->a[1]);

            push_word(m, r, 0x0008u);               /* 0x007172 move.w #$8, -(a7) */
            push_long(m, r, 0x00000008u);           /* 0x007176 move.l #$8, -(a7) */
            push_long(m, r, r->d[1]);               /* 0x00717C move.l d1, -(a7) */
            push_long(m, r, d3);                    /* 0x00717E move.l d3, -(a7) */
            push_long(m, r, 0x00007186u);           /* 0x007180 jsr $a1e0.l */
            if (Pb_00A1E0(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* 0x007186 lea.l $e(a7), a7 */

            r->d[0] = rd32(m, save_loop + 0u);      /* 0x00718A movem.l (a7)+, d0-d2/a0-a1 */
            r->d[1] = rd32(m, save_loop + 4u);
            r->d[2] = rd32(m, save_loop + 8u);
            r->a[0] = rd32(m, save_loop + 12u);
            r->a[1] = rd32(m, save_loop + 16u);
            r->a[7] = save_loop + 20u;

            d3 = set_word(r->d[3], (uint16_t)(r->d[3] + 0x12u)); /* 0x00718E addi.w #$12, d3 */
            d2w = (uint16_t)(r->d[1] + 1u);         /* 0x007192..0x007194 */
            r->d[3] = d3;
            r->d[2] = set_word(r->d[2], d2w);

            push_word(m, r, 0x0008u);               /* 0x007196 move.w #$8, -(a7) */
            push_long(m, r, d3);                    /* 0x00719A move.l d3, -(a7) */
            push_word(m, r, 0x0002u);               /* 0x00719C move.w #$2, -(a7) */
            push_long(m, r, r->d[2]);               /* 0x0071A0 move.l d2, -(a7) */
            push_long(m, r, 0x000071A8u);           /* 0x0071A2 jsr $573c.l */
            if (Pb_00573C(m, r) < 0) return -1;
            r->a[7] += 12u;                         /* 0x0071A8 lea.l $c(a7), a7 */
            goto L_0071C6;                          /* 0x0071AC bra.w $71c6 */
        } else {
            push_word(m, r, 0x0003u);               /* 0x0071B0 move.w #$3, -(a7) */
            push_long(m, r, d3);                    /* 0x0071B4 move.l d3, -(a7) */
            push_long(m, r, 0x00007202u);           /* 0x0071B6 move.l #$7202, -(a7) */
            push_long(m, r, 0x000071C2u);           /* 0x0071BC jsr $5688.l */
            if (Pb_005688(m, r) < 0) return -1;
            r->a[7] += 10u;                         /* 0x0071C2 lea.l $a(a7), a7 */
        }

L_0071C6:
        a0 = rd32(m, a5 - 0x4B4u);                  /* 0x0071C6 movea.l -$4b4(a5), a0 */
        r->a[0] = a0;
        wr16(m, a0 + 0x0Au, (uint16_t)r->d[1]);     /* 0x0071CA move.w d1, $a(a0) */
        wr16(m, a0 + 0x08u, (uint16_t)r->d[1]);     /* 0x0071CE move.w d1, $8(a0) */

        if ((rd8(m, a5 - 0x6ABu) & 0x30u) == 0u) {  /* 0x0071D2..0x0071E2 */
            r->pc = 0x000070EEu;                    /* 0x0070EE trap #$5 */
            return 0;
        }

        a0 = rd32(m, a5 - 0x562u);                  /* 0x0071E6 movea.l -$562(a5), a0 */
        r->a[0] = a0;
        push_long(m, r, a0);                        /* 0x0071EA move.l a0, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x0071EC move.w #$3, -(a7) */
        push_word(m, r, 0x000Eu);                   /* 0x0071F0 move.w #$e, -(a7) */
        push_long(m, r, 0x000071FAu);               /* 0x0071F4 jsr $604a.l */
        if (Pb_00604A(m, r) < 0) return -1;
        r->a[7] += 8u;                              /* 0x0071FA lea.l $8(a7), a7 */

        r->pc = 0x000071FEu;                        /* 0x0071FE trap #$5 */
        return 0;
    }

L_007200:
    r->pc = rd32(m, r->a[7]);                       /* 0x007200 rts */
    r->a[7] += 4u;
    return 0;
}

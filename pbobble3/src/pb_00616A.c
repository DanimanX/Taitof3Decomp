/* ROM 0x00616A: YES/NO confirmation dialog box task; draws 12x3 window at (A0), polls directional/confirm/cancel input via Pb_00A154 and yields via trap #5. */
#include "pb_auto.h"

int Pb_00616A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00616Au: goto L_00616A;
    case 0x00618Cu: goto L_00618C;
    default: return -1;
    }

L_00616A:
    {
        /* 0x00616A btst.l d5, d0 (2-byte constant "\x0b\x00" falling into 0x00616C) */
        r->a[7] -= 16u;                             /* 0x00616C movem.l d1-d3/a0, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);
        wr32(m, r->a[7] + 8u, r->d[3]);
        wr32(m, r->a[7] + 12u, r->a[0]);

        push_long(m, r, r->a[0]);                   /* 0x006170 move.l a0, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x006172 move.w d1, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x006174 move.w #$3, -(a7) */
        push_word(m, r, 0x000Cu);                   /* 0x006178 move.w #$c, -(a7) */
        push_long(m, r, 0x00006182u);               /* 0x00617C jsr $5f96.l */
        if (Pb_005F96(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x006182 lea.l $a(a7), a7 */
        r->d[1] = set_word(r->d[1], 0x0001u);       /* 0x006186 move.w #$1, d1 */
        r->pc = 0x0000618Au;                        /* 0x00618A trap #$5 */
        return 0;
    }

L_00618C:
    {
        uint16_t d0w, d2w, d3w;
        uint32_t d0, d2;

        push_long(m, r, r->d[0]);                   /* 0x00618C movem.l d0, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x006190 movem.l a0, -(a7) */
        push_word(m, r, 0x0001u);                   /* 0x006194 move.w #$1, -(a7) */
        push_word(m, r, 0x0001u);                   /* 0x006198 move.w #$1, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x00619C move.w #$0, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0061A0 move.w d1, -(a7) */
        d0w = (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x06ACu); /* 0x0061A2..0x0061A6 move.b -$6ac(a5), d0 ; ext.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);                       /* 0x0061A8 move.w d0, -(a7) */
        push_long(m, r, 0x000061B0u);               /* 0x0061AA jsr $a154.l */
        if (Pb_00A154(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x0061B0 lea.l $a(a7), a7 */
        r->a[0] = rd32(m, r->a[7]);                 /* 0x0061B4 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x0061B8 move.w d0, d1 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0061BA movem.l (a7)+, d0 */
        r->a[7] += 4u;

        d2w = (uint16_t)(rd16(m, r->a[0]) + 1u);    /* 0x0061BE..0x0061C0 move.w (a0), d2 ; addq.w #$1, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        d3w = (uint16_t)(rd16(m, r->a[0] + 2u) + 1u); /* 0x0061C2..0x0061C6 move.w $2(a0), d3 ; addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        r->a[7] -= 8u;                              /* 0x0061C8 movem.l d2-d3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);

        push_word(m, r, 0x0008u);                   /* 0x0061CC move.w #$8, -(a7) */
        d3w = (uint16_t)(d3w << 7);                 /* 0x0061D0 lsl.w #$7, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        d2w = (uint16_t)(d2w + d2w);                /* 0x0061D2 add.w d2, d2 */
        d2w = (uint16_t)(d2w + d3w);                /* 0x0061D4 add.w d3, d2 */
        d2 = (uint32_t)(int32_t)(int16_t)d2w + 0x0061C000u; /* 0x0061D6..0x0061D8 ext.l d2 ; addi.l #$61c000, d2 */
        r->d[2] = d2;
        push_long(m, r, d2);                        /* 0x0061DE move.l d2, -(a7) */
        push_long(m, r, 0x0000626Au);               /* 0x0061E0 move.l #$626a, -(a7) */
        push_long(m, r, 0x000061ECu);               /* 0x0061E6 jsr $5688.l */
        if (Pb_005688(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x0061EC lea.l $a(a7), a7 */
        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x0061F0 movem.l (a7)+, d2-d3 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d0 = (uint32_t)((int32_t)(int16_t)r->d[1] * 5); /* 0x0061F4..0x0061F6 move.w d1, d0 ; muls.w #$5, d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0061FA addq.w #$1, d0 */
        r->d[0] = d0;
        d2w = (uint16_t)((uint16_t)r->d[2] + (uint16_t)d0); /* 0x0061FC add.w d0, d2 */
        r->d[2] = set_word(r->d[2], d2w);

        r->a[7] -= 8u;                              /* 0x0061FE movem.l d2-d3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);

        push_word(m, r, 0x0005u);                   /* 0x006202 move.w #$5, -(a7) */
        d3w = (uint16_t)((uint16_t)r->d[3] << 7);   /* 0x006206 lsl.w #$7, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        d2w = (uint16_t)(d2w + d2w);                /* 0x006208 add.w d2, d2 */
        d2w = (uint16_t)(d2w + d3w);                /* 0x00620A add.w d3, d2 */
        d2 = (uint32_t)(int32_t)(int16_t)d2w + 0x0061C000u; /* 0x00620C..0x00620E ext.l d2 ; addi.l #$61c000, d2 */
        r->d[2] = d2;
        push_long(m, r, d2);                        /* 0x006214 move.l d2, -(a7) */
        push_long(m, r, 0x00006168u);               /* 0x006216 move.l #$6168, -(a7) */
        push_long(m, r, 0x00006222u);               /* 0x00621C jsr $5688.l */
        if (Pb_005688(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x006222 lea.l $a(a7), a7 */
        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x006226 movem.l (a7)+, d2-d3 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if ((rd8(m, a5 - 0x06ABu) & 0x20u) != 0u) { /* 0x00622A..0x006230 btst.b #$5, -$6ab(a5) ; beq.w $623c */
            r->d[1] = set_word(r->d[1], 0xFFFFu);   /* 0x006234..0x006238 move.w #$ffff, d1 ; bra.w $6246 */
        } else if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u) { /* 0x00623C..0x006242 btst.b #$4, -$6ab(a5) ; beq.w $618a */
            r->pc = 0x0000618Au;                    /* 0x00618A trap #$5 */
            return 0;
        }

        push_long(m, r, r->d[1]);                   /* 0x006246 movem.l d1, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x00624A move.l a0, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x00624C move.w #$3, -(a7) */
        push_word(m, r, 0x000Cu);                   /* 0x006250 move.w #$c, -(a7) */
        push_long(m, r, 0x0000625Au);               /* 0x006254 jsr $604a.l */
        if (Pb_00604A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 8u;                              /* 0x00625A lea.l $8(a7), a7 */
        r->d[1] = rd32(m, r->a[7]);                 /* 0x00625E movem.l (a7)+, d1 */
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x006262 move.w d1, d0 */
        r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x006264 movem.l (a7)+, d1-d3/a0 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->d[3] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
        r->pc = 0x00006268u;                        /* 0x006268 rts */
        return 0;
    }
}

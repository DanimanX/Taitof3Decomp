/* ROM 0x00629C: menu yes/no or off/on toggle loop (continuation of 0x006278 after trap #$5); polls auto-repeat input via Pb_00A154, draws label/cursor to fix VRAM via Pb_005688, clears via Pb_00604A on confirm/cancel, and yields via trap #$5. */
#include "pb_auto.h"

int Pb_00629C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x00629Cu: goto L_00629C;
    case 0x00629Eu: goto L_00629E;
    default: return -1;
    }

L_00629C:
    r->pc = 0x0000629Cu;                            /* 0x00629C trap #$5 */
    return 0;

L_00629E:
    push_long(m, r, r->d[0]);                       /* 0x00629E movem.l d0, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x0062A2 movem.l a0, -(a7) */
    push_word(m, r, 1u);                            /* 0x0062A6 move.w #$1, -(a7) */
    push_word(m, r, 1u);                            /* 0x0062AA move.w #$1, -(a7) */
    push_word(m, r, 0u);                            /* 0x0062AE move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0062B2 move.w d1, -(a7) */
    {
        int16_t inp = (int8_t)rd8(m, a5 - 0x06ACu); /* 0x0062B4..0x0062B8 move.b -$6ac(a5), d0 ; ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)inp);
        push_word(m, r, (uint16_t)inp);             /* 0x0062BA move.w d0, -(a7) */
    }
    push_long(m, r, 0x000062C2u);                   /* 0x0062BC jsr $a154.l */
    if ((rc = Pb_00A154(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x0062C2 lea.l $a(a7), a7 */

    r->a[0] = rd32(m, r->a[7]);                     /* 0x0062C6 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x0062CA move.w d0, d1 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0062CC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    {
        uint16_t d2w = (uint16_t)(rd16(m, r->a[0]) + 1u); /* 0x0062D0..0x0062D2 move.w (a0), d2 ; addq.w #$1, d2 */
        uint16_t d3w = (uint16_t)(rd16(m, r->a[0] + 2u) + 1u); /* 0x0062D4..0x0062D8 move.w $2(a0), d3 ; addq.w #$1, d3 */
        uint32_t save_sp = r->a[7] - 8u;
        uint32_t vram;

        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] = save_sp;                          /* 0x0062DA movem.l d2-d3, -(a7) */
        wr32(m, save_sp + 0u, r->d[2]);
        wr32(m, save_sp + 4u, r->d[3]);

        push_word(m, r, 8u);                        /* 0x0062DE move.w #$8, -(a7) */
        d3w = (uint16_t)(d3w << 7);                 /* 0x0062E2 lsl.w #$7, d3 */
        d2w = (uint16_t)(d2w + d2w);                /* 0x0062E4 add.w d2, d2 */
        d2w = (uint16_t)(d2w + d3w);                /* 0x0062E6 add.w d3, d2 */
        vram = (uint32_t)(int32_t)(int16_t)d2w + 0x0061C000u; /* 0x0062E8..0x0062EA ext.l d2 ; addi.l #$61c000, d2 */
        r->d[2] = vram;
        r->d[3] = set_word(r->d[3], d3w);
        push_long(m, r, vram);                      /* 0x0062F0 move.l d2, -(a7) */
        push_long(m, r, 0x0000637Cu);               /* 0x0062F2 move.l #$637c, -(a7) */
        push_long(m, r, 0x000062FEu);               /* 0x0062F8 jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x0062FE lea.l $a(a7), a7 */

        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x006302 movem.l (a7)+, d2-d3 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        {
            int32_t prod = (int32_t)(int16_t)(uint16_t)r->d[1] * 5; /* 0x006306..0x006308 move.w d1, d0 ; muls.w #$5, d0 */
            uint16_t off = (uint16_t)((uint16_t)prod + 1u); /* 0x00630C addq.w #$1, d0 */
            r->d[0] = set_word((uint32_t)prod, off);
            d2w = (uint16_t)((uint16_t)r->d[2] + off); /* 0x00630E add.w d0, d2 */
            r->d[2] = set_word(r->d[2], d2w);
        }

        save_sp = r->a[7] - 8u;                     /* 0x006310 movem.l d2-d3, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[2]);
        wr32(m, save_sp + 4u, r->d[3]);

        push_word(m, r, 5u);                        /* 0x006314 move.w #$5, -(a7) */
        d3w = (uint16_t)((uint16_t)r->d[3] << 7);   /* 0x006318 lsl.w #$7, d3 */
        d2w = (uint16_t)(d2w + d2w);                /* 0x00631A add.w d2, d2 */
        d2w = (uint16_t)(d2w + d3w);                /* 0x00631C add.w d3, d2 */
        vram = (uint32_t)(int32_t)(int16_t)d2w + 0x0061C000u; /* 0x00631E..0x006320 ext.l d2 ; addi.l #$61c000, d2 */
        r->d[2] = vram;
        r->d[3] = set_word(r->d[3], d3w);
        push_long(m, r, vram);                      /* 0x006326 move.l d2, -(a7) */
        push_long(m, r, 0x00006168u);               /* 0x006328 move.l #$6168, -(a7) */
        push_long(m, r, 0x00006334u);               /* 0x00632E jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x006334 lea.l $a(a7), a7 */

        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x006338 movem.l (a7)+, d2-d3 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) != 0u) {     /* 0x00633C..0x006342 btst.b #$5, -$6ab(a5) ; beq.w $634e */
        r->d[1] = set_word(r->d[1], 0xFFFFu);       /* 0x006346 move.w #$ffff, d1 */
    } else if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u) { /* 0x00634E..0x006354 btst.b #$4, -$6ab(a5) ; beq.w $629c */
        goto L_00629C;
    }

    push_long(m, r, r->d[1]);                       /* 0x006358 movem.l d1, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x00635C move.l a0, -(a7) */
    push_word(m, r, 3u);                            /* 0x00635E move.w #$3, -(a7) */
    push_word(m, r, 0x000Cu);                       /* 0x006362 move.w #$c, -(a7) */
    push_long(m, r, 0x0000636Cu);                   /* 0x006366 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x00636C lea.l $8(a7), a7 */

    r->d[1] = rd32(m, r->a[7]);                     /* 0x006370 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x006374 move.w d1, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x006376 movem.l (a7)+, d1-d3/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->pc = 0x0000637Au;                            /* 0x00637A rts */
    return 0;
}

/* ROM 0x007318: service menu coin/counter editor task; yields via trap #$5 and edits A5-0x4B0 using Pb_00A154, displaying via Pb_00A1E0/Pb_00573C or "NO COUNT" via Pb_005688. */
#include "pb_auto.h"

int Pb_007318(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x007318u: goto L_007318;
    case 0x007328u: goto L_007328;
    case 0x007434u: goto L_007434;
    default: return -1;
    }

L_007318:
    r->a[0] = rd32(m, a5 - 0x04B4u);                /* 0x007318 movea.l -$4b4(a5), a0 */
    wr16(m, a5 - 0x04B0u, rd16(m, r->a[0] + 4u));   /* 0x00731C move.w $4(a0), -$4b0(a5) */
    wr16(m, a5 - 0x04B0u, (uint16_t)(rd16(m, a5 - 0x04B0u) + 1u)); /* 0x007322 addq.w #$1, -$4b0(a5) */
L_007326:
    r->pc = 0x007326u;                              /* 0x007326 trap #$5 */
    return 0;

L_007328:
    r->a[0] = rd32(m, a5 - 0x0562u);                /* 0x007328 movea.l -$562(a5), a0 */
    push_long(m, r, r->a[0]);                       /* 0x00732C move.l a0, -(a7) */
    push_word(m, r, 6u);                            /* 0x00732E move.w #$6, -(a7) */
    push_word(m, r, 3u);                            /* 0x007332 move.w #$3, -(a7) */
    push_word(m, r, 0x0Eu);                         /* 0x007336 move.w #$e, -(a7) */
    push_long(m, r, 0x00007340u);                   /* 0x00733A jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x007340 lea.l $a(a7), a7 */

    push_long(m, r, r->d[0]);                       /* 0x007344 movem.l d0, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x007348 movem.l a0, -(a7) */
    push_word(m, r, 1u);                            /* 0x00734C move.w #$1, -(a7) */
    push_word(m, r, 0x0040u);                       /* 0x007350 move.w #$40, -(a7) */
    push_word(m, r, 0u);                            /* 0x007354 move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 - 0x04B0u));         /* 0x007358 move.w -$4b0(a5), -(a7) */
    {
        int16_t inp = (int8_t)rd8(m, a5 - 0x06ACu); /* 0x00735C..0x007360 move.b -$6ac(a5), d0 ; ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)inp);
        push_word(m, r, (uint16_t)inp);             /* 0x007362 move.w d0, -(a7) */
    }
    push_long(m, r, 0x0000736Au);                   /* 0x007364 jsr $a154.l */
    if ((rc = Pb_00A154(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x00736A lea.l $a(a7), a7 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x00736E movem.l (a7)+, a0 */
    r->a[7] += 4u;
    wr16(m, a5 - 0x04B0u, (uint16_t)r->d[0]);       /* 0x007372 move.w d0, -$4b0(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x007376 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    {
        uint32_t a0 = rd32(m, a5 - 0x0562u);        /* 0x00737A movea.l -$562(a5), a0 */
        uint16_t d1w = rd16(m, a0);                 /* 0x00737E move.w (a0)+, d1 */
        uint16_t d2w = rd16(m, a0 + 2u);            /* 0x007380 move.w (a0)+, d2 */
        uint32_t d3, d4;

        a0 += 4u;
        r->a[0] = a0;
        d1w = (uint16_t)(d1w + 1u);                 /* 0x007382 addq.w #$1, d1 */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x007384 addq.w #$1, d2 */
        d3 = (uint32_t)d1w * 2u;                    /* 0x007386..0x00738A move.w d1, d3 ; mulu.w #$2, d3 */
        d4 = (uint32_t)d2w * 0x80u;                 /* 0x007388..0x00738E move.w d2, d4 ; mulu.w #$80, d4 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d4)); /* 0x007392 add.w d4, d3 */
        d3 += 0x0061C000u;                          /* 0x007394 addi.l #$61c000, d3 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = d3;
        r->d[4] = d4;

        d1w = rd16(m, a5 - 0x04B0u);                /* 0x00739A..0x00739C moveq #$0, d1 ; move.w -$4b0(a5), d1 */
        d1w = (uint16_t)(d1w - 1u);                 /* 0x0073A0 subq.w #$1, d1 */
        r->d[1] = (uint32_t)d1w;
        if ((int16_t)d1w >= 0) {                    /* 0x0073A2 bmi.w $73e8 */
            r->a[7] -= 20u;                         /* 0x0073A6 movem.l d0-d2/a0-a1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->a[0]);
            wr32(m, r->a[7] + 16u, r->a[1]);
            push_word(m, r, 8u);                    /* 0x0073AA move.w #$8, -(a7) */
            push_long(m, r, 8u);                    /* 0x0073AE move.l #$8, -(a7) */
            push_long(m, r, r->d[1]);               /* 0x0073B4 move.l d1, -(a7) */
            push_long(m, r, d3);                    /* 0x0073B6 move.l d3, -(a7) */
            push_long(m, r, 0x000073BEu);           /* 0x0073B8 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x0073BE lea.l $e(a7), a7 */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0073C2 movem.l (a7)+, d0-d2/a0-a1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[1] = rd32(m, r->a[7] + 16u);
            r->a[7] += 20u;

            d3 = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x12u)); /* 0x0073C6 addi.w #$12, d3 */
            r->d[3] = d3;
            d2w = (uint16_t)((uint16_t)r->d[1] + 1u); /* 0x0073CA..0x0073CC move.w d1, d2 ; addq.w #$1, d2 */
            r->d[2] = set_word(r->d[2], d2w);
            push_word(m, r, 8u);                    /* 0x0073CE move.w #$8, -(a7) */
            push_long(m, r, d3);                    /* 0x0073D2 move.l d3, -(a7) */
            push_word(m, r, 2u);                    /* 0x0073D4 move.w #$2, -(a7) */
            push_long(m, r, r->d[2]);               /* 0x0073D8 move.l d2, -(a7) */
            push_long(m, r, 0x000073E0u);           /* 0x0073DA jsr $573c.l */
            if ((rc = Pb_00573C(m, r)) < 0) return rc;
            r->a[7] += 12u;                         /* 0x0073E0..0x0073E4 lea.l $c(a7), a7 ; bra.w $73fe */
        } else {
            push_word(m, r, 3u);                    /* 0x0073E8 move.w #$3, -(a7) */
            push_long(m, r, d3);                    /* 0x0073EC move.l d3, -(a7) */
            push_long(m, r, 0x00007436u);           /* 0x0073EE move.l #$7436, -(a7) */
            push_long(m, r, 0x000073FAu);           /* 0x0073F4 jsr $5688.l */
            if ((rc = Pb_005688(m, r)) < 0) return rc;
            r->a[7] += 10u;                         /* 0x0073FA lea.l $a(a7), a7 */
        }
    }

    r->a[0] = rd32(m, a5 - 0x04B4u);                /* 0x0073FE movea.l -$4b4(a5), a0 */
    wr16(m, r->a[0] + 4u, (uint16_t)r->d[1]);       /* 0x007402 move.w d1, $4(a0) */
    if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u &&     /* 0x007406..0x00740C btst.b #$4, -$6ab(a5) ; bne.w $741a */
        (rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x007410..0x007416 btst.b #$5, -$6ab(a5) ; beq.w $7326 */
        goto L_007326;
    }

    r->a[0] = rd32(m, a5 - 0x0562u);                /* 0x00741A movea.l -$562(a5), a0 */
    push_long(m, r, r->a[0]);                       /* 0x00741E move.l a0, -(a7) */
    push_word(m, r, 3u);                            /* 0x007420 move.w #$3, -(a7) */
    push_word(m, r, 0x0Eu);                         /* 0x007424 move.w #$e, -(a7) */
    push_long(m, r, 0x0000742Eu);                   /* 0x007428 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x00742E lea.l $8(a7), a7 */
    r->pc = 0x007432u;                              /* 0x007432 trap #$5 */
    return 0;

L_007434:
    r->pc = 0x007434u;                              /* 0x007434 rts */
    return 0;
}

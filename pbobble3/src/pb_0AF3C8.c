/* ROM 0x0AF3C8: Animate and draw up to 8 floating star/particle sprites when object state matches. */
#include "pb_auto.h"

/* Helper for ROM 0x0ADFDE (already covered in pb_0A8F18.c et al.): adjust and draw sprite. */
static int pb_0ADFDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ADFE2u);
    if (Pb_0ADF38(m, r) < 0) return -1;

    push_long(m, r, r->d[3]);
    r->d[3] &= 0xFFFFFF00u;
    push_long(m, r, 0x000ADFEAu);
    if (Pb_0AE008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0AF3C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t cnt;

    r->a[7] -= 24u;                                 /* 0x0AF3C8 movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);

    if (rd8(m, a0 + 0x3Fu) != 6u) {                 /* 0x0AF3CC cmpi.b #$6, $3f(a0) */
        goto done;                                  /* 0x0AF3D2 bne.w $af51a */
    }
    if (rd8(m, a0 + 0x56u) != 8u) {                 /* 0x0AF3D6 cmpi.b #$8, $56(a0) */
        goto done;                                  /* 0x0AF3DC bne.w $af51a */
    }
    if (rd8(m, a0 + 0x58u) < 0x18u) {               /* 0x0AF3E0 cmpi.b #$18, $58(a0) */
        goto done;                                  /* 0x0AF3E6 bcs.w $af51a */
    }

    r->a[2] = 0x0041F510u;                          /* 0x0AF3EA lea.l $41f510.l, a2 */
    cnt = 7u;                                       /* 0x0AF3F0 move.w #$7, d0 */
    r->d[0] = set_word(r->d[0], cnt);

    for (;;) {
        uint32_t a2 = r->a[2];
        uint8_t state;

        r->a[7] -= 8u;                              /* 0x0AF3F4 movem.l d0/a2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a2);

        state = rd8(m, a2);                         /* 0x0AF3F8 tst.b (a2) */
        if (state == 0u) {
            goto next_slot;                         /* 0x0AF3FA beq.w $af50c */
        }
        if (state == 1u) {                          /* 0x0AF3FE cmpi.b #$1, (a2) */
            uint8_t timer = rd8(m, a2 + 3u);        /* 0x0AF402 beq.w $af4b2 ; 0x0AF4B2 tst.b $3(a2) */
            if (timer != 0u) {
                wr8(m, a2 + 3u, (uint8_t)(timer - 1u)); /* 0x0AF4B8 subi.b #$1, $3(a2) */
                goto next_slot;                     /* 0x0AF4BE bra.b $af50c */
            }
            wr8(m, a2, 2u);                         /* 0x0AF4B6 beq.b $af4c0 ; 0x0AF4C0 move.b #$2, (a2) */
            uint32_t tbl = 0x000AF594u;             /* 0x0AF4C4 lea.l $af594.l, a1 */
            uint32_t d2 = (uint32_t)rd8(m, a0 + 0x3Fu); /* 0x0AF4CA..0x0AF4CC moveq #0, d2 ; move.b $3f(a0), d2 */
            uint32_t a1 = rd32(m, tbl + d2 * 4u);   /* 0x0AF4D0 movea.l (a1, d2.w * 4), a1 */
            uint16_t d1 = rd16(m, a1 + 8u);         /* 0x0AF4D4 move.w $8(a1), d1 */
            uint16_t d0 = rd16(m, a1 + 10u);        /* 0x0AF4D8 move.w $a(a1), d0 */
            if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0AF4DC btst.b #$7, $41f83e.l */
                d0 = rd16(m, a1 + 12u);             /* 0x0AF4E6 move.w $c(a1), d0 */
            } else {
                r->d[0] = set_word(r->d[0], d0);    /* 0x0AF4E4 beq.b $af4ea */
            }
            d2 = rd16(m, 0x0041F84Cu) & 7u;         /* 0x0AF4EA..0x0AF4F0 move.w $41f84c.l, d2 ; andi.w #7, d2 */
            a1 = 0x000AF574u + (d2 << 2);           /* 0x0AF4F4..0x0AF4FC lea $af574.l, a1 ; lsl.w #2, d2 ; adda.w d2, a1 */
            d0 = (uint16_t)(d0 + rd16(m, a1));      /* 0x0AF4FE add.w (a1), d0 */
            wr16(m, a2 + 4u, d0);                   /* 0x0AF500 move.w d0, $4(a2) */
            d1 = (uint16_t)(d1 + rd16(m, a1 + 2u)); /* 0x0AF504 add.w $2(a1), d1 */
            wr16(m, a2 + 6u, d1);                   /* 0x0AF508 move.w d1, $6(a2) */
            r->d[2] = d2;
            r->d[1] = set_word(r->d[1], d1);
            r->d[0] = set_word(r->d[0], d0);
            r->a[1] = a1;
            goto next_slot;
        }

        {
            uint16_t dx;
            if (rd8(m, a2 + 1u) != 0u) {            /* 0x0AF40A tst.b $1(a2) */
                dx = 0xFFFFu;                       /* 0x0AF410 move.w #$ffff, d0 */
            } else {
                dx = 1u;                            /* 0x0AF406 move.w #$1, d0 ; 0x0AF40E beq.b $af414 */
            }
            wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + dx)); /* 0x0AF414 add.w d0, $4(a2) */

            uint8_t step;
            r->d[0] = 0u;                           /* 0x0AF41E moveq #$0, d0 */
            for (;;) {                              /* 0x0AF418 lea.l $af558.l, a1 */
                uint8_t idx = rd8(m, a2 + 3u);      /* 0x0AF420 move.b $3(a2), d0 */
                wr8(m, a2 + 3u, (uint8_t)(idx + 1u)); /* 0x0AF424 addi.b #$1, $3(a2) */
                step = rd8(m, 0x000AF558u + (uint32_t)idx); /* 0x0AF42A move.b (a1, d0.w), d0 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)step;
                if (step != 0x40u) {                /* 0x0AF42E cmpi.b #$40, d0 */
                    break;                          /* 0x0AF432 bne.b $af440 */
                }
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) ^ 1u)); /* 0x0AF434 bchg.b #$0, $1(a2) */
                wr8(m, a2 + 3u, 0u);                /* 0x0AF43A clr.b $3(a2) */
                continue;                           /* 0x0AF43E bra.b $af418 */
            }
            wr16(m, a2 + 6u, (uint16_t)(rd16(m, a2 + 6u) + (uint16_t)(int16_t)(int8_t)step)); /* 0x0AF440..0x0AF442 ext.w d0 ; add.w d0, $6(a2) */

            uint8_t kind = rd8(m, a2 + 2u);         /* 0x0AF446 cmpi.b #$0, $2(a2) */
            if (kind == 0u) {
                r->a[1] = 0x00021A44u;              /* 0x0AF44E movea.l #$21a44, a1 ; 0x0AF454 bra.b $af46c */
            } else if (kind == 1u) {                /* 0x0AF44C bne.b $af456 ; 0x0AF456 cmpi.b #$1, $2(a2) */
                r->a[1] = 0x00021A4Au;              /* 0x0AF45E movea.l #$21a4a, a1 ; 0x0AF464 bra.b $af46c */
            } else {
                r->a[1] = 0x00021A50u;              /* 0x0AF45C bne.b $af466 ; 0x0AF466 movea.l #$21a50, a1 */
            }
            r->d[2] = set_word(r->d[2], 0x0136u);   /* 0x0AF46C move.w #$136, d2 */
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - 0x10u); /* 0x0AF470..0x0AF474 move.w $4(a2), d0 ; subi.w #$10, d0 */
            uint16_t y = rd16(m, a2 + 6u);          /* 0x0AF478 move.w $6(a2), d1 */
            r->d[0] = set_word(r->d[0], x);
            r->d[1] = set_word(r->d[1], y);
            if (y >= 0x00E0u) {                     /* 0x0AF47C cmpi.w #$e0, d1 */
                wr8(m, a2 + 3u, 0u);                /* 0x0AF482 clr.b $3(a2) */
                wr8(m, a2 + 1u, 0u);                /* 0x0AF486 clr.b $1(a2) */
                wr8(m, a2, 1u);                     /* 0x0AF48A move.b #$1, (a2) */
                goto next_slot;                     /* 0x0AF48E bra.w $af50c */
            }

            r->a[7] -= 20u;                         /* 0x0AF480 bcs.b $af492 ; 0x0AF492 movem.l a0-a4, -(a7) */
            wr32(m, r->a[7] + 0u, r->a[0]);
            wr32(m, r->a[7] + 4u, r->a[1]);
            wr32(m, r->a[7] + 8u, r->a[2]);
            wr32(m, r->a[7] + 12u, r->a[3]);
            wr32(m, r->a[7] + 16u, r->a[4]);
            if (rd16(m, 0x0041F76Eu) == 1u) {       /* 0x0AF496 cmpi.w #$1, $41f76e.l */
                x = (uint16_t)(x + 0x48u);          /* 0x0AF4A0 addi.w #$48, d0 */
                r->d[0] = set_word(r->d[0], x);
            } else {
                r->d[0] = set_word(r->d[0], x);     /* 0x0AF49E bne.b $af4a4 */
            }
            push_long(m, r, 0x000AF4AAu);           /* 0x0AF4A4 jsr $adfde.l */
            if (pb_0ADFDE(m, r) < 0) return -1;
            r->a[0] = rd32(m, r->a[7] + 0u);        /* 0x0AF4AA movem.l (a7)+, a0-a4 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[3] = rd32(m, r->a[7] + 12u);
            r->a[4] = rd32(m, r->a[7] + 16u);
            r->a[7] += 20u;
            goto next_slot;                         /* 0x0AF4AE bra.w $af50c */
        }

next_slot:
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0AF50C movem.l (a7)+, d0/a2 */
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[2] += 8u;                              /* 0x0AF510 adda.l #$8, a2 */
        cnt = (uint16_t)((r->d[0] & 0xFFFFu) - 1u); /* 0x0AF516 dbra d0, $af3f4 */
        r->d[0] = set_word(r->d[0], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AF51A movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0AF51E rts */
    return 0;
}

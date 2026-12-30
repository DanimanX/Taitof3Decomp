/* ROM 0x0AF3C8: Animate and draw up to 8 floating star/particle sprites when object state matches. */
#include "pb_auto.h"

/* 0x0ADF38 (no capture reaches it yet, not counted) */
static int pb_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d2, d3;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ADF38 cmpi.w #$2, $41f76e.l */
        r->a[7] -= 16u;                             /* 0x0ADF42 movem.l d2-d3/a1-a2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);
        wr32(m, r->a[7] + 8u, r->a[1]);
        wr32(m, r->a[7] + 12u, r->a[2]);

        a2 = 0x000ADF8Eu;                           /* 0x0ADF46 lea.l $adf8e.l, a2 */
        d2 = (uint16_t)rd8(m, a0 + 0x3Fu);          /* 0x0ADF4C..0x0ADF4E */
        a2 += (uint32_t)(int32_t)(int16_t)(d2 << 3); /* 0x0ADF52..0x0ADF54 */
        d2 = (uint16_t)(rd16(m, 0x0041F802u) + rd16(m, a2 + 4u)); /* 0x0ADF56..0x0ADF5C */
        a1 = 0x000AF594u;                           /* 0x0ADF60 lea.l $af594.l, a1 */
        d3 = (uint16_t)rd8(m, a0 + 0x3Fu);          /* 0x0ADF66..0x0ADF68 */
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x0ADF6C */
        d2 = (uint16_t)(d2 - rd16(m, a1 + 8u));     /* 0x0ADF70 sub.w $8(a1), d2 */
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + d2)); /* 0x0ADF74 add.w d2, d1 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0ADF76 btst.b #$7, $41f83e.l */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2))); /* 0x0ADF80 */
        } else {
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2 + 2u))); /* 0x0ADF84 */
        }

        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x0ADF88 movem.l (a7)+, d2-d3/a1-a2 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[2] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;                                  /* 0x0ADF8C rts */
    return 0;
}

/* 0x0AE008 (no capture reaches it yet, not counted) */
static int pb_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                 /* 0x0AE008 movem.l d0-d3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu)); /* 0x0AE018 */
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AE01A */
    push_word(m, r, d1);                            /* 0x0AE01C */
    push_word(m, r, d0);                            /* 0x0AE01E */
    push_word(m, r, 0u);                            /* 0x0AE020 */
    push_long(m, r, r->a[1]);                       /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x0AE02C lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE030 movem.l (a7)+, d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

/* 0x0ADFDE (no capture reaches it yet, not counted) */
static int pb_0ADFDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ADFE2u);                   /* 0x0ADFDE bsr.w $adf38 */
    if (pb_0ADF38(m, r) < 0) return -1;

    push_long(m, r, r->d[3]);                       /* 0x0ADFE2 movem.l d3, -(a7) */
    r->d[3] &= 0xFFFFFF00u;                         /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                   /* 0x0ADFE8 bsr.b $ae008 */
    if (pb_0AE008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFEA movem.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ADFEE rts */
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

    if (rd8(m, a0 + 0x3Fu) == 6u &&                 /* 0x0AF3CC cmpi.b #$6, $3f(a0) */
        rd8(m, a0 + 0x56u) == 8u &&                 /* 0x0AF3D6 cmpi.b #$8, $56(a0) */
        rd8(m, a0 + 0x58u) >= 0x18u) {              /* 0x0AF3E0 cmpi.b #$18, $58(a0) */
        r->a[2] = 0x0041F510u;                      /* 0x0AF3EA lea.l $41f510.l, a2 */
        cnt = 7u;                                   /* 0x0AF3F0 move.w #$7, d0 */
        r->d[0] = set_word(r->d[0], cnt);

        for (;;) {
            uint32_t a2 = r->a[2];
            uint8_t state;

            r->a[7] -= 8u;                          /* 0x0AF3F4 movem.l d0/a2, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, a2);

            state = rd8(m, a2);                     /* 0x0AF3F8 tst.b (a2) */
            if (state == 0u) {
                goto next_slot;                     /* 0x0AF3FA beq.w $af50c */
            }
            if (state == 1u) {                      /* 0x0AF3FE cmpi.b #$1, (a2) */
                uint8_t timer = rd8(m, a2 + 3u);    /* 0x0AF4B2 tst.b $3(a2) */
                if (timer != 0u) {
                    wr8(m, a2 + 3u, (uint8_t)(timer - 1u)); /* 0x0AF4B8 subi.b #$1, $3(a2) */
                    goto next_slot;                 /* 0x0AF4BE bra.b $af50c */
                }
                wr8(m, a2, 2u);                     /* 0x0AF4C0 move.b #$2, (a2) */
                uint32_t tbl = 0x000AF594u;         /* 0x0AF4C4 lea.l $af594.l, a1 */
                uint32_t d2 = (uint32_t)rd8(m, a0 + 0x3Fu); /* 0x0AF4CA..0x0AF4CC */
                uint32_t a1 = rd32(m, tbl + d2 * 4u); /* 0x0AF4D0 movea.l (a1, d2.w * 4), a1 */
                uint16_t d1 = rd16(m, a1 + 8u);     /* 0x0AF4D4 move.w $8(a1), d1 */
                uint16_t d0 = rd16(m, a1 + 10u);    /* 0x0AF4D8 move.w $a(a1), d0 */
                if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0AF4DC btst.b #$7, $41f83e.l */
                    d0 = rd16(m, a1 + 12u);         /* 0x0AF4E6 move.w $c(a1), d0 */
                }
                d2 = rd16(m, 0x0041F84Cu) & 7u;     /* 0x0AF4EA..0x0AF4F0 */
                a1 = 0x000AF574u + (d2 << 2);       /* 0x0AF4F4..0x0AF4FC */
                d0 = (uint16_t)(d0 + rd16(m, a1));  /* 0x0AF4FE add.w (a1), d0 */
                wr16(m, a2 + 4u, d0);               /* 0x0AF500 move.w d0, $4(a2) */
                d1 = (uint16_t)(d1 + rd16(m, a1 + 2u)); /* 0x0AF504 add.w $2(a1), d1 */
                wr16(m, a2 + 6u, d1);               /* 0x0AF508 move.w d1, $6(a2) */
                r->d[2] = d2;
                r->d[1] = set_word(r->d[1], d1);
                r->d[0] = set_word(r->d[0], d0);
                r->a[1] = a1;
                goto next_slot;
            }

            {
                uint16_t dx = 1u;                   /* 0x0AF406 move.w #$1, d0 */
                if (rd8(m, a2 + 1u) != 0u) {        /* 0x0AF40A tst.b $1(a2) */
                    dx = 0xFFFFu;                   /* 0x0AF410 move.w #$ffff, d0 */
                }
                wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + dx)); /* 0x0AF414 add.w d0, $4(a2) */

                uint8_t step;
                for (;;) {                          /* 0x0AF418..0x0AF43E */
                    uint8_t idx = rd8(m, a2 + 3u);  /* 0x0AF420 move.b $3(a2), d0 */
                    wr8(m, a2 + 3u, (uint8_t)(idx + 1u)); /* 0x0AF424 addi.b #$1, $3(a2) */
                    step = rd8(m, 0x000AF558u + (uint32_t)idx); /* 0x0AF42A move.b (a1, d0.w), d0 */
                    if (step != 0x40u) {            /* 0x0AF42E cmpi.b #$40, d0 */
                        break;
                    }
                    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) ^ 1u)); /* 0x0AF434 bchg.b #$0, $1(a2) */
                    wr8(m, a2 + 3u, 0u);            /* 0x0AF43A clr.b $3(a2) */
                }
                wr16(m, a2 + 6u, (uint16_t)(rd16(m, a2 + 6u) + (uint16_t)(int16_t)(int8_t)step)); /* 0x0AF440..0x0AF442 */

                uint8_t kind = rd8(m, a2 + 2u);     /* 0x0AF446 cmpi.b #$0, $2(a2) */
                uint32_t spr;
                if (kind == 0u) {
                    spr = 0x00021A44u;              /* 0x0AF44E movea.l #$21a44, a1 */
                } else if (kind == 1u) {            /* 0x0AF456 cmpi.b #$1, $2(a2) */
                    spr = 0x00021A4Au;              /* 0x0AF45E movea.l #$21a4a, a1 */
                } else {
                    spr = 0x00021A50u;              /* 0x0AF466 movea.l #$21a50, a1 */
                }
                r->a[1] = spr;
                r->d[2] = set_word(r->d[2], 0x0136u); /* 0x0AF46C move.w #$136, d2 */
                uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - 0x10u); /* 0x0AF470..0x0AF474 */
                uint16_t y = rd16(m, a2 + 6u);      /* 0x0AF478 move.w $6(a2), d1 */
                r->d[0] = set_word(r->d[0], x);
                r->d[1] = set_word(r->d[1], y);
                if (y >= 0x00E0u) {                 /* 0x0AF47C cmpi.w #$e0, d1 ; bcs.b $af492 */
                    wr8(m, a2 + 3u, 0u);            /* 0x0AF482 clr.b $3(a2) */
                    wr8(m, a2 + 1u, 0u);            /* 0x0AF486 clr.b $1(a2) */
                    wr8(m, a2, 1u);                 /* 0x0AF48A move.b #$1, (a2) */
                    goto next_slot;                 /* 0x0AF48E bra.w $af50c */
                }

                r->a[7] -= 20u;                     /* 0x0AF492 movem.l a0-a4, -(a7) */
                wr32(m, r->a[7] + 0u, r->a[0]);
                wr32(m, r->a[7] + 4u, r->a[1]);
                wr32(m, r->a[7] + 8u, r->a[2]);
                wr32(m, r->a[7] + 12u, r->a[3]);
                wr32(m, r->a[7] + 16u, r->a[4]);
                if (rd16(m, 0x0041F76Eu) == 1u) {   /* 0x0AF496 cmpi.w #$1, $41f76e.l */
                    x = (uint16_t)(x + 0x48u);      /* 0x0AF4A0 addi.w #$48, d0 */
                    r->d[0] = set_word(r->d[0], x);
                }
                push_long(m, r, 0x000AF4AAu);       /* 0x0AF4A4 jsr $adfde.l */
                if (pb_0ADFDE(m, r) < 0) return -1;
                r->a[0] = rd32(m, r->a[7] + 0u);    /* 0x0AF4AA movem.l (a7)+, a0-a4 */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[2] = rd32(m, r->a[7] + 8u);
                r->a[3] = rd32(m, r->a[7] + 12u);
                r->a[4] = rd32(m, r->a[7] + 16u);
                r->a[7] += 20u;
            }

next_slot:
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AF50C movem.l (a7)+, d0/a2 */
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[2] += 8u;                          /* 0x0AF510 adda.l #$8, a2 */
            cnt = (uint16_t)((r->d[0] & 0xFFFFu) - 1u); /* 0x0AF516 dbra d0, $af3f4 */
            r->d[0] = set_word(r->d[0], cnt);
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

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

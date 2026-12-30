/* ROM 0x0AA1EC: phase-9 branch of 0x0AA012; draw player character sprites via 0x0AA226 when 0x41F76C == 2, then restore A0-A4 and return. */
#include "pb_auto.h"

/* ROM 0x0AA3B4: draw alternate player character sprites from table 0x0AA844 for character A0+0x3F. */
static void draw_char_list(const f3mem_t *m, f3regs_t *r, uint32_t tbl)
{
    uint32_t a2 = tbl;
    uint8_t idx = rd8(m, r->a[0] + 0x3Fu);          /* 0x0AA3BA..0x0AA3BC moveq #0,d0 ; move.b $3f(a0),d0 */
    int16_t cnt;
    uint16_t d3w, d4w;

    r->a[2] = a2;
    r->d[0] = (uint32_t)idx;
    if (idx >= 8u) {                                /* 0x0AA3C0..0x0AA3C4 cmpi.b #$8,d0 ; bcc.w $aa4e6 */
        r->a[7] += 4u;                              /* 0x0AA4E6 rts */
        return;
    }

    a2 = rd32(m, a2 + (uint32_t)idx * 4u);          /* 0x0AA3C8 movea.l (a2, d0.w * 4), a2 */
    r->a[2] = a2;
    cnt = (int16_t)rd16(m, a2);                     /* 0x0AA3D6/0x0AA3E8 move.w (a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)cnt);
    if (cnt < 0) {                                  /* 0x0AA3D8/0x0AA3EA bmi.w $aa4e6 */
        r->a[7] += 4u;                              /* 0x0AA4E6 rts */
        return;
    }

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AA3CC..0x0AA3D4 btst.b #$7, $41f83e.l ; bne.b $aa3e8 */
        d3w = rd16(m, a2 + 2u);                     /* 0x0AA3DC move.w $2(a2), d3 */
        d4w = 0u;                                   /* 0x0AA3E0 move.w #$0, d4 */
    } else {
        d3w = rd16(m, a2 + 4u);                     /* 0x0AA3EE move.w $4(a2), d3 */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0AA3F2..0x0AA3FA */
            uint16_t w772 = rd16(m, 0x0041F772u);   /* 0x0AA3FE..0x0AA410 */
            if (w772 == 0x1Au || w772 == 0x0Au) {
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AA412..0x0AA41A */
                    d3w = rd16(m, a2 + 2u);         /* 0x0AA42A */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AA41E..0x0AA426 */
                d3w = rd16(m, a2 + 2u);             /* 0x0AA42A */
            }
        }
        d4w = 2u;                                   /* 0x0AA42E move.w #$2, d4 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);

    a2 += 8u;                                       /* 0x0AA432 adda.l #$8, a2 */
    r->a[2] = a2;
    for (;;) {
        uint16_t d1w, d2w, d5w;
        int is_p2;
        uint32_t ret_pc;

        push_long(m, r, r->d[0]);                   /* 0x0AA438 movem.l d0, -(a7) */
        push_long(m, r, r->a[2]);                   /* 0x0AA43C movem.l a2, -(a7) */
        r->a[2] += (uint32_t)(int32_t)(int16_t)d4w; /* 0x0AA440 adda.w d4, a2 */
        d1w = rd16(m, r->a[2]);                     /* 0x0AA442 move.w (a2), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[2] = rd32(m, r->a[7]);                 /* 0x0AA444 movem.l (a7)+, a2 */
        r->a[7] += 4u;

        d2w = rd16(m, r->a[2] + 4u);                /* 0x0AA448 move.w $4(a2), d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = rd32(m, r->a[2] + 8u);            /* 0x0AA44C movea.l $8(a2), a1 */
        d5w = rd16(m, r->a[2] + 6u);                /* 0x0AA450 move.w $6(a2), d5 */
        r->d[5] = set_word(r->d[5], d5w);

        is_p2 = (rd8(m, 0x0041F83Eu) & 0x80u) != 0u; /* 0x0AA456 / 0x0AA498 */
        if (d5w != 0u) {
            ret_pc = is_p2 ? 0x000AA492u : 0x000AA476u;
        } else {
            ret_pc = is_p2 ? 0x000AA4D4u : 0x000AA4B8u;
        }

        push_word(m, r, is_p2 ? 0x0001u : 0x0000u); /* 0x0AA460/0x0AA47C/0x0AA4A2/0x0AA4BE */
        push_word(m, r, (d5w != 0u) ? d5w : d3w);   /* 0x0AA464/0x0AA480/0x0AA4A6/0x0AA4C2 */
        push_word(m, r, d2w);                       /* 0x0AA466/0x0AA482/0x0AA4A8/0x0AA4C4 */
        push_word(m, r, d1w);                       /* 0x0AA468/0x0AA484/0x0AA4AA/0x0AA4C6 */
        push_word(m, r, 0x0000u);                   /* 0x0AA46A/0x0AA486/0x0AA4AC/0x0AA4C8 */
        push_long(m, r, r->a[1]);                   /* 0x0AA46E/0x0AA48A/0x0AA4B0/0x0AA4CC */
        push_long(m, r, ret_pc);                    /* 0x0AA470/0x0AA48C/0x0AA4B2/0x0AA4CE jsr $2a70.l */
        Pb_002A70(m, r);
        r->a[7] += 14u;                             /* 0x0AA476/0x0AA492/0x0AA4B8/0x0AA4D4 lea.l $e(a7), a7 */

        r->a[2] += 0x0Cu;                           /* 0x0AA4D8 adda.l #$c, a2 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0AA4DE movem.l (a7)+, d0 */
        r->a[7] += 4u;
        {
            uint16_t cw = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0AA4E2 dbra d0, $aa438 */
            r->d[0] = set_word(r->d[0], cw);
            if (cw == 0xFFFFu) {
                break;
            }
        }
    }
    r->a[7] += 4u;                                  /* 0x0AA4E6 rts */
}

/* ROM 0x0AA390: select character sprite table 0x0AA640 or 0x0AA718 and draw player character sprites. */
static int sub_0AA390(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl;
    if (rd16(m, 0x0041F76Cu) != 2u && rd8(m, 0x0041F875u) != 0u) { /* 0x0AA390..0x0AA3A2 */
        tbl = 0x000AA718u;                          /* 0x0AA3A4 lea.l $aa718.l, a2 */
    } else {
        tbl = 0x000AA640u;                          /* 0x0AA3AC lea.l $aa640.l, a2 */
    }
    draw_char_list(m, r, tbl);
    return 0;
}

/* ROM 0x0AA3B4: draw alternate character sprites from table 0x0AA844. */
static int sub_0AA3B4(const f3mem_t *m, f3regs_t *r)
{
    draw_char_list(m, r, 0x000AA844u);              /* 0x0AA3B4 lea.l $aa844.l, a2 */
    return 0;
}

/* ROM 0x0AA226: select P1 (0x413410) or P2 (0x413510) slot by 0x41F83E bit 7 and draw character sprites via 0x0AA390 or 0x0AA3B4. */
static int sub_0AA226(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b83e = rd8(m, 0x0041F83Eu);

    if ((b83e & 0x80u) == 0u) {                     /* 0x0AA226..0x0AA22E btst.b #$7, $41f83e.l ; bne.b $aa242 */
        r->a[0] = 0x00413410u;                      /* 0x0AA230 lea.l $413410.l, a0 */
    } else {
        r->a[0] = 0x00413510u;                      /* 0x0AA242 lea.l $413510.l, a0 */
    }

    if ((b83e & 0x10u) == 0u) {                     /* 0x0AA236..0x0AA240 btst.b #$4, $41f83e.l */
        push_long(m, r, 0x000AA24Eu);               /* 0x0AA24A bsr.w $aa390 */
        sub_0AA390(m, r);
    } else {
        push_long(m, r, 0x000AA254u);               /* 0x0AA250 bsr.w $aa3b4 */
        sub_0AA3B4(m, r);
    }

    r->a[7] += 4u;                                  /* 0x0AA254 rts */
    return 0;
}

int Pb_0AA1EC(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Cu) == 2u) {               /* 0x0AA1EC..0x0AA1F4 cmpi.w #$2, $41f76c.l ; bne.w $aa00c */
        push_long(m, r, 0x000AA1FCu);               /* 0x0AA1F8 bsr.w $aa226 */
        sub_0AA226(m, r);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AA010 rts */
    return 0;
}

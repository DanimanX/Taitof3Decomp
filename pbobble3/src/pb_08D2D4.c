/* ROM 0x08D2D4: format credit/continue prompt into A5+0x2F9E via sub_08D396 and draw centered at Y=A5+0x2F9C via Pb_08A8A8. */
#include "pb_auto.h"

/* ROM 0x00280C: check credit/coin requirement against A5-0x240E, A5-0x241E, and A5-0x2420; return remaining count or 0xFF/0 in D0. */
static int sub_00280C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x240Eu);            /* 0x00280C move.w -$240e(a5), d0 */

    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {                                 /* 0x002810 beq.b $2822 */
        uint8_t flg = (rd16(m, a5 - 0x2420u) == 0u) ? 0xFFu : 0x00u; /* 0x002822..0x002826 tst.w -$2420(a5) ; seq.b d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | flg;
        r->a[7] += 4u;                              /* 0x002828 rts */
        return 0;
    }

    uint16_t sub_v = rd16(m, a5 - 0x241Eu);         /* 0x002812 sub.w -$241e(a5), d0 */
    uint16_t diff = (uint16_t)(d0 - sub_v);
    r->d[0] = set_word(r->d[0], diff);
    if ((int16_t)d0 <= (int16_t)sub_v) {            /* 0x002816 ble.b $281e */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    } else if (rd16(m, a5 - 0x2420u) != 0u) {       /* 0x002818..0x00281C tst.w -$2420(a5) ; beq.b $2820 */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    }

    r->a[7] += 4u;                                  /* 0x002828 rts */
    return 0;
}

/* ROM 0x08D3C0: append "ADD/INSERT COIN(S) TO " or "PUSH START BUTTON TO " to A0, updating D3.w length. */
static int sub_08D3C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d4 = (uint16_t)r->d[5];
    uint16_t d6 = (uint16_t)r->d[6];

    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x08D3C0..0x08D3C4 tst.b -$690(a5) ; bne.w $8d406 */
        goto push_start;
    }

    r->d[4] = set_word(r->d[4], d4);                /* 0x08D3C8 move.w d5, d4 */
    if (d4 == 0u) {                                 /* 0x08D3CA beq.w $8d406 */
        goto push_start;
    }
    if ((int16_t)d4 < 0) {                          /* 0x08D3CE bpl.w $8d3d4 */
        d4 = d6;                                    /* 0x08D3D2 move.w d6, d4 */
        r->d[4] = set_word(r->d[4], d4);
    }

    r->a[2] = 0x00080890u;                          /* 0x08D3D4 lea.l $80890.l, a2 */
    if (d4 == d6) {                                 /* 0x08D3DA..0x08D3DC cmp.w d4, d6 ; bne.w $8d3e6 */
        r->a[2] = 0x000808B4u;                      /* 0x08D3E0 lea.l $808b4.l, a2 */
    }
    d4 = (uint16_t)(d4 - 1u);                       /* 0x08D3E6 subq.w #$1, d4 */
    r->d[4] = set_word(r->d[4], d4);

    push_word(m, r, 0u);                            /* 0x08D3E8 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x08D3EA move.l a0, -(a7) */
    push_long(m, r, rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d4 * 4))); /* 0x08D3EC */
    push_long(m, r, 0x0008D3F6u);                   /* 0x08D3F0 jsr $5a16.l */
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x08D3F6 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x08D3FA add.w d0, d3 */

    wr8(m, r->a[0], 0x20u);                         /* 0x08D3FC move.b #$20, (a0)+ */
    r->a[0] += 1u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u)); /* 0x08D400 addq.w #$1, d3 */
    goto append_to;                                 /* 0x08D402 bra.w $8d44c */

push_start:
    wr8(m, a5 - 0x0470u, 0xFFu);                    /* 0x08D406 st.b -$470(a5) */

    {
        static const struct { uint32_t str, ret; } parts[3] = {
            { 0x0008D494u, 0x0008D41Au },           /* 0x08D40A..0x08D41A "PUSH " */
            { 0x0008D49Au, 0x0008D430u },           /* 0x08D420..0x08D430 "START " */
            { 0x0008D4A1u, 0x0008D446u },           /* 0x08D436..0x08D446 "BUTTON " */
        };
        int i;
        for (i = 0; i < 3; i++) {
            push_word(m, r, 0u);
            push_long(m, r, r->a[0]);
            push_long(m, r, parts[i].str);
            push_long(m, r, parts[i].ret);
            if (Pb_005A16(m, r) != 0) {
                return -1;
            }
            r->a[7] += 10u;
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));
        }
    }

append_to:
    push_word(m, r, 0u);                            /* 0x08D44C clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x08D44E move.l a0, -(a7) */
    push_long(m, r, 0x0008D4A9u);                   /* 0x08D450 "TO " */
    push_long(m, r, 0x0008D45Cu);                   /* 0x08D456 jsr $5a16.l */
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x08D45C lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x08D460 add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x08D462 rts */
    return 0;
}

/* ROM 0x08D396: query credit state via sub_00280C, format prefix via sub_08D3C0, and append "CONTINUE ". */
static int sub_08D396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D39Cu);                   /* 0x08D396 jsr $280c.l */
    if (sub_00280C(m, r) != 0) {
        return -1;
    }

    {
        uint16_t d5 = (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]; /* 0x08D39C..0x08D39E move.b d0, d5 ; ext.w d5 */
        r->d[5] = set_word(r->d[5], d5);
    }
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x2408u)); /* 0x08D3A0 move.w -$2408(a5), d6 */

    push_long(m, r, 0x0008D3A8u);                   /* 0x08D3A4 bsr.w $8d3c0 */
    if (sub_08D3C0(m, r) != 0) {
        return -1;
    }

    push_word(m, r, 0u);                            /* 0x08D3A8 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x08D3AA move.l a0, -(a7) */
    push_long(m, r, 0x0008D473u);                   /* 0x08D3AC "CONTINUE " */
    push_long(m, r, 0x0008D3B8u);                   /* 0x08D3B2 jsr $5a16.l */
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x08D3B8 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x08D3BC add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x08D3BE rts */
    return 0;
}

int Pb_08D2D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2 = rd16(m, a5 + 0x2F9Cu);            /* 0x08D2D4 move.w $2f9c(a5), d2 */
    uint16_t d3;

    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = 0u;                                   /* 0x08D2D8 moveq #$0, d3 */
    r->a[0] = a5 + 0x2F9Eu;                         /* 0x08D2DA lea.l $2f9e(a5), a0 */

    push_long(m, r, 0x0008D2E2u);                   /* 0x08D2DE bsr.w $8d396 */
    if (sub_08D396(m, r) != 0) {
        return -1;
    }

    d3 = (uint16_t)(-(int16_t)(uint16_t)r->d[3]);   /* 0x08D2E2 neg.w d3 */
    d3 = (uint16_t)(d3 + 0x0028u);                  /* 0x08D2E4 addi.w #$28, d3 */
    d3 = (uint16_t)(d3 << 3);                       /* 0x08D2E8 lsl.w #$3, d3 */
    d3 = (uint16_t)(d3 >> 1);                       /* 0x08D2EA lsr.w #$1, d3 */
    r->d[3] = set_word(r->d[3], d3);

    r->a[0] = a5 + 0x2F9Eu;                         /* 0x08D2EC lea.l $2f9e(a5), a0 */
    r->d[0] = set_word(r->d[0], d3);                /* 0x08D2F0 move.w d3, d0 */
    r->d[1] = set_word(r->d[1], d2);                /* 0x08D2F2 move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x08D2F4 move.w #$126, d2 */

    push_long(m, r, 0x0008D2FEu);                   /* 0x08D2F8 jsr $8a8a8.l */
    if (Pb_08A8A8(m, r) != 0) {
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x08D2FE rts */
    return 0;
}

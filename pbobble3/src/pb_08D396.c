/* ROM 0x08D396: format continue prompt ("PUSH START BUTTON TO CONTINUE " or "ADD/INSERT n COIN(S) TO CONTINUE ") into buffer at A0, updating length in D3.w. */
#include "pb_auto.h"

/* ROM 0x00280C: check credit/coin availability for continue/start; returns >0 needed, 0 if insufficient, or 0xFF (via seq.b) if free/ready. */
static int sPb_00280C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = rd16(m, a5 - 0x240Eu);         /* 0x00280C move.w -$240e(a5),d0 */

    r->d[0] = set_word(r->d[0], d0_w);
    if (d0_w == 0u) {                              /* 0x002810 beq.b $2822 */
        uint16_t v = rd16(m, a5 - 0x2420u);        /* 0x002822 tst.w -$2420(a5) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (v == 0u ? 0xFFu : 0x00u); /* 0x002826 seq.b d0 */
    } else {
        uint16_t sub_v = rd16(m, a5 - 0x241Eu);    /* 0x002812 sub.w -$241e(a5),d0 */
        uint16_t diff = (uint16_t)(d0_w - sub_v);
        r->d[0] = set_word(r->d[0], diff);
        if ((int16_t)d0_w <= (int16_t)sub_v) {     /* 0x002816 ble.b $281e */
            r->d[0] = 0u;                          /* 0x00281E moveq #$0,d0 */
        } else if (rd16(m, a5 - 0x2420u) != 0u) {  /* 0x002818-0x00281C tst.w -$2420(a5) ; beq.b $2820 */
            r->d[0] = 0u;                          /* 0x00281E moveq #$0,d0 */
        }
    }

    r->a[7] += 4u;                                 /* 0x002828 rts */
    return 0;
}

static void call_005A16_add_len(const f3mem_t *m, f3regs_t *r, uint32_t str_addr, uint32_t ret_pc)
{
    push_word(m, r, 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, str_addr);
    push_long(m, r, ret_pc);
    Pb_005A16(m, r);
    r->a[7] += 10u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));
}

/* ROM 0x08D3C0: append "ADD/INSERT n COIN(S) TO " or "PUSH START BUTTON TO " to buffer A0, updating length in D3.w. */
static int sPb_08D3C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d4_w;

    if (rd8(m, a5 - 0x0690u) == 0u && (uint16_t)r->d[5] != 0u) {
        /* 0x08D3C0-0x08D3CE: credit/coin prompt ("ADD n COIN" or "INSERT n COIN") */
        d4_w = (uint16_t)r->d[5];
        r->d[4] = set_word(r->d[4], d4_w);
        if ((d4_w & 0x8000u) != 0u) {              /* 0x08D3CE bpl.w $8d3d4 */
            d4_w = (uint16_t)r->d[6];              /* 0x08D3D2 move.w d6,d4 */
            r->d[4] = set_word(r->d[4], d4_w);
        }
        r->a[2] = 0x00080890u;                     /* 0x08D3D4 lea.l $80890.l,a2 */
        if ((uint16_t)r->d[6] == d4_w) {           /* 0x08D3DA-0x08D3DC cmp.w d4,d6 ; bne.w $8d3e6 */
            r->a[2] = 0x000808B4u;                 /* 0x08D3E0 lea.l $808b4.l,a2 */
        }
        d4_w = (uint16_t)(d4_w - 1u);              /* 0x08D3E6 subq.w #$1,d4 */
        r->d[4] = set_word(r->d[4], d4_w);

        call_005A16_add_len(m, r,
            rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d4_w * 4)),
            0x0008D3F6u);                          /* 0x08D3E8-0x08D3FA */
        wr8(m, r->a[0], 0x20u);                    /* 0x08D3FC move.b #$20,(a0)+ */
        r->a[0] += 1u;
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u)); /* 0x08D400 addq.w #$1,d3 */
    } else {
        if (rd8(m, a5 - 0x0690u) == 0u) {          /* 0x08D3C8-0x08D3CA move.w d5,d4 ; beq.w $8d406 */
            r->d[4] = set_word(r->d[4], 0u);
        }
        wr8(m, a5 - 0x0470u, 0xFFu);               /* 0x08D406 st.b -$470(a5) */
        call_005A16_add_len(m, r, 0x0008D494u, 0x0008D41Au); /* 0x08D40A-0x08D41E "PUSH " */
        call_005A16_add_len(m, r, 0x0008D49Au, 0x0008D430u); /* 0x08D420-0x08D434 "START " */
        call_005A16_add_len(m, r, 0x0008D4A1u, 0x0008D446u); /* 0x08D436-0x08D44A "BUTTON " */
    }

    call_005A16_add_len(m, r, 0x0008D4A9u, 0x0008D45Cu); /* 0x08D44C-0x08D460 "TO " */

    r->a[7] += 4u;                                 /* 0x08D462 rts */
    return 0;
}

int Pb_08D396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D39Cu);                  /* 0x08D396 jsr $280c.l */
    sPb_00280C(m, r);

    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu)); /* 0x08D39C-0x08D39E move.b d0,d5 ; ext.w d5 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x2408u)); /* 0x08D3A0 move.w -$2408(a5),d6 */

    push_long(m, r, 0x0008D3A8u);                  /* 0x08D3A4 bsr.w $8d3c0 */
    sPb_08D3C0(m, r);

    call_005A16_add_len(m, r, 0x0008D473u, 0x0008D3B8u); /* 0x08D3A8-0x08D3BC "CONTINUE " */

    r->a[7] += 4u;                                 /* 0x08D3BE rts */
    return 0;
}

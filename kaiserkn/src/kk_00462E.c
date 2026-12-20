/* ROM 0x00462E: play round-end/VS-transition voice calls, wait for both players to confirm, and transition to next scene. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy a length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;                                    /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);                                    /* 0x096C62 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);/* 0x096C64 move.b d0,(a1,d1.w) */
    cnt = (uint16_t)(cnt - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);                /* 0x096C70..0x096C72 */
        if (cnt == 0u) {                                           /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

/* ROM 0x096D0A: play/enqueue sound effect from A5+0x761C table by word arg. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u) {                    /* 0x096D0A..0x096D0E */
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                /* 0x096D10..0x096D16 */
            /* 0x096D18 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E */
        /* 0x096D20 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    r->a[7] = sp - 24u;                                            /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {                              /* 0x096D26..0x096D2A */
        goto done;
    }
    arg_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);                    /* 0x096D2C move.w $1c(a7),d0 */
    if (arg_id < 0 || arg_id > (int16_t)rd16(m, 0x0010DCB8u)) {    /* 0x096D30..0x096D3A */
        goto done;
    }

    a1 = 0x00C00000u;                                              /* 0x096D3C lea.l $c00000.l,a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);                 /* 0x096D42..0x096D46 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096D48 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)arg_id * 4));            /* 0x096D4C movea.l (a0,d0.w*4),a0 */
    kind = rd8(m, a0);                                             /* 0x096D52 move.b (a0)+,d0 */
    a0 += 1u;
    disp = rd16(m, 0x00096D6Cu + (uint32_t)kind * 2u);             /* 0x096D54 move.w $96d6c(pc,d0.w*2),d0 */

    push_long(m, r, 0x00096D60u);                                  /* 0x096D5C jsr $96d6c(pc,d0.w) */
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {
            uint8_t val = rd8(m, ptr_v);
            if (val != 0u) {
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);
        if (dur >= 0) {
            if (dur == 0) {
                dur = 1;
            }
            dur = (int16_t)(dur * 0x3C);
        }
        wr16(m, a2, (uint16_t)dur);
        break;
    }
    default:
        /* 0x096D76 / 0x096DE8 / 0x096EBC / 0x096ED2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return -1;
    }
    r->a[7] += 4u;

    d1_w = (uint16_t)(d1_w + d1_w);                                /* 0x096D60 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1_w);                                   /* 0x096D62 move.w d1,$480(a1) */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096D66 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x096D6A rts */
    return 0;
}

static int yield_00462E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_00462E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00462Eu: goto L_00462E;
    case 0x004644u: goto L_004644;
    case 0x00465Cu: goto L_00465C;
    case 0x004674u: goto L_004674;
    case 0x00468Cu: goto L_00468C;
    case 0x0046A4u: goto L_0046A4;
    case 0x0046BEu: goto L_0046BE;
    case 0x0046D4u: goto L_0046D4;
    case 0x0046EAu: goto L_0046EA;
    case 0x004744u: goto L_004744;
    case 0x00495Eu: goto L_00495E;
    case 0x00499Cu: goto L_00499C;
    case 0x0049C2u: goto L_0049C2;
    default: return -1;
    }

L_00462E:
    if ((r->sr & 0x04u) != 0u) {                                   /* 0x00462E beq.b $4690 */
        /* 0x004690 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_word(m, r, 0x01E1u);                                      /* 0x004630 move.w #$1e1,-(a7) */
    push_long(m, r, 0x00463Au);                                    /* 0x004634 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* 0x00463A addq.l #$2,a7 */
    return yield_00462E(m, r, 0x0032u, 0x004644u);                 /* 0x00463C..0x004640 */

L_004644:
    r->a[7] += 2u;                                                 /* 0x004644 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x01DFu));    /* 0x004646 addi.w #$1df,d0 */
    push_word(m, r, (uint16_t)r->d[0]);                            /* 0x00464A move.w d0,-(a7) */
    push_long(m, r, 0x004652u);                                    /* 0x00464C jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* 0x004652 addq.l #$2,a7 */
    return yield_00462E(m, r, 0x0032u, 0x00465Cu);                 /* 0x004654..0x004658 */

L_00465C:
    r->a[7] += 2u;                                                 /* 0x00465C addq.l #$2,a7 */
    goto L_0046A6;                                                 /* 0x00465E bra.b $46a6 */

L_004674:
    /* 0x004674 (no capture reaches it yet, not counted) */
    return -1;

L_00468C:
    /* 0x00468C (no capture reaches it yet, not counted) */
    return -1;

L_0046A4:
    /* 0x0046A4 (no capture reaches it yet, not counted) */
    return -1;

L_0046A6:
    push_long(m, r, 0x000054C0u);                                  /* 0x0046A6 move.l #$54c0,-(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x0046AC move.w #$3,-(a7) */
    push_long(m, r, 0x0046B4u);                                    /* 0x0046B0 jsr $cdc.w */
    if (Kk_000CDC(m, r) != 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x0046B4 addq.l #$6,a7 */
    return yield_00462E(m, r, 0x0014u, 0x0046BEu);                 /* 0x0046B6..0x0046BA */

L_0046BE:
    r->a[7] += 2u;                                                 /* 0x0046BE addq.l #$2,a7 */
    push_word(m, r, 0x01E6u);                                      /* 0x0046C0 move.w #$1e6,-(a7) */
    push_long(m, r, 0x0046CAu);                                    /* 0x0046C4 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* 0x0046CA addq.l #$2,a7 */
    return yield_00462E(m, r, 0x0028u, 0x0046D4u);                 /* 0x0046CC..0x0046D0 */

L_0046D4:
    r->a[7] += 2u;                                                 /* 0x0046D4 addq.l #$2,a7 */
    wr8(m, a5 + 0x13A2u, 0xFFu);                                   /* 0x0046D6 st.b $13a2(a5) */
L_0046DA:
    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x0046DA..0x0046DE bne.w $480e */
        /* 0x00480E (no capture reaches it yet, not counted) */
        return -1;
    }
    return yield_00462E(m, r, 0x0001u, 0x0046EAu);                 /* 0x0046E2..0x0046E6 */

L_0046EA:
    r->a[7] += 2u;                                                 /* 0x0046EA addq.l #$2,a7 */
    {
        uint8_t v = (uint8_t)(rd8(m, a5 + 0x139Fu) + rd8(m, a5 + 0x13A1u)); /* 0x0046EC..0x0046F0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | v;
        if (v == 0u) {                                             /* 0x0046F4 beq.b $46da */
            goto L_0046DA;
        }
    }
    /* 0x0046F6 (no capture reaches it yet, not counted) */
    return -1;

L_004744:
    /* 0x004744 (no capture reaches it yet, not counted) */
    return -1;

L_00495E:
    /* 0x00495E (no capture reaches it yet, not counted) */
    return -1;

L_00499C:
    /* 0x00499C (no capture reaches it yet, not counted) */
    return -1;

L_0049C2:
    /* 0x0049C2 (no capture reaches it yet, not counted) */
    return -1;
}

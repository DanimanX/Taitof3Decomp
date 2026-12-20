/* ROM 0x05367A: character select/confirm screen task (waits for input, plays confirm sound 0x202) */
#include "kk_auto.h"

/* 0x096C5C helper: write length-prefixed command buffer at A5+0x76A2 into sound DPRAM ring (A1+D1) */
static int helper_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    /* 0x096C5C lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096C60 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x096C62 move.b (a2)+, d0 */
    d0w = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[0] = d0w;
    /* 0x096C64 move.b d0, (a1, d1.w) */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, (uint8_t)d0w);
    /* 0x096C68 subq.w #$1, d0 */
    d0w = (uint16_t)(d0w - 1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x096C6A bra.b $96c70 */
    for (;;) {
        /* 0x096C70 addq.w #$1, d1 */
        d1w = (uint16_t)(d1w + 1u);
        /* 0x096C72 andi.w #$3ff, d1 */
        d1w &= 0x03FFu;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        /* 0x096C76 dbra d0, $96c6c */
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0xFFFFu) break;
        /* 0x096C6C move.b (a2)+, (a1, d1.w) */
        wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, rd8(m, r->a[2]));
        r->a[2] += 1u;
    }
    /* 0x096C7A rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x096D76 helper: sound command handler type 0 */
static int helper_096D76(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b0 = rd8(m, r->a[0]);
    /* 0x096D76 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x096D78 move.b (a0), d0 */
    r->d[0] = b0;
    /* 0x096D7A bmi.b $96da6 */
    if ((b0 & 0x80u) != 0u) {
        /* 0x096DA6 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x096D7C lea.l $7622(a5), a2 */
    r->a[2] = r->a[5] + 0x7622u;
    /* 0x096D80 move.b (a0), (a2, d0.w) */
    wr8(m, r->a[2] + (uint32_t)b0, b0);
    /* 0x096D84 lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096D88 move.w #$381, (a2)+ */
    wr16(m, r->a[2], 0x0381u); r->a[2] += 2u;
    /* 0x096D8C move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;
    /* 0x096D8E bsr.w $96c5c */
    push_long(m, r, 0x00096D92u);
    if (helper_096C5C(m, r) != 0) return -1;
    /* 0x096D92 lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096D96 move.w #$486, (a2)+ */
    wr16(m, r->a[2], 0x0486u); r->a[2] += 2u;
    /* 0x096D9A move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;
    /* 0x096D9C move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 1u)); r->a[2] += 1u;
    /* 0x096DA0 bsr.w $96c5c */
    push_long(m, r, 0x00096DA4u);
    if (helper_096C5C(m, r) != 0) return -1;
    /* 0x096DA4 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x096D0A helper: enqueue sound command (word stack arg at SP+4) */
static int helper_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cmd, limit;
    uint16_t d0w, d1w, disp;

    /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0) {
        /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
            /* 0x096D18 rts */
            r->a[7] += 4u;
            return 0;
        }
    }
    /* 0x096D1A tst.b $13c6(a5) ; 0x096D1E beq.b $96d22 */
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        /* 0x096D20 rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x096D22 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x096D26 tst.b $7620(a5) ; 0x096D2A bne.b $96d66 */
    if (rd8(m, a5 + 0x7620u) == 0u) {
        /* 0x096D2C move.w $1c(a7), d0 */
        d0w = rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = set_word(r->d[0], d0w);
        cmd = (int16_t)d0w;
        /* 0x096D30 bmi.b $96d66 */
        if (cmd >= 0) {
            /* 0x096D32 move.w $10dcb8.l, d2 */
            limit = (int16_t)rd16(m, 0x0010DCB8u);
            r->d[2] = set_word(r->d[2], (uint16_t)limit);
            /* 0x096D38 cmp.w d2, d0 ; 0x096D3A bgt.b $96d66 */
            if (cmd <= limit) {
                /* 0x096D3C lea.l $c00000.l, a1 */
                r->a[1] = 0x00C00000u;
                /* 0x096D42 move.w $480(a1), d1 */
                d1w = rd16(m, r->a[1] + 0x480u);
                /* 0x096D46 lsr.w #$1, d1 */
                d1w >>= 1;
                r->d[1] = set_word(r->d[1], d1w);
                /* 0x096D48 movea.l $761c(a5), a0 */
                r->a[0] = rd32(m, a5 + 0x761Cu);
                /* 0x096D4C movea.l (a0, d0.w * 4), a0 */
                r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)cmd * 4));
                /* 0x096D50 moveq #$0, d0 */
                r->d[0] = 0u;
                /* 0x096D52 move.b (a0)+, d0 */
                d0w = rd8(m, r->a[0]);
                r->a[0] += 1u;
                r->d[0] = d0w;
                /* 0x096D54 move.w $96d6c(pc, d0.w * 2), d0 */
                disp = rd16(m, 0x00096D6Cu + (uint32_t)d0w * 2u);
                r->d[0] = set_word(r->d[0], disp);
                /* 0x096D5C jsr $96d6c(pc, d0.w) */
                push_long(m, r, 0x00096D60u);
                if ((0x00096D6Cu + (uint32_t)(int16_t)disp) == 0x00096D76u) {
                    if (helper_096D76(m, r) != 0) return -1;
                } else {
                    return -1;
                }
                /* 0x096D60 add.w d1, d1 */
                d1w = (uint16_t)((r->d[1] & 0xFFFFu) << 1);
                r->d[1] = set_word(r->d[1], d1w);
                /* 0x096D62 move.w d1, $480(a1) */
                wr16(m, r->a[1] + 0x480u, d1w);
            }
        }
    }
    /* 0x096D66 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x096D6A rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_05367A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x053896u: goto L_053896;
    case 0x0538FCu: goto L_0538FC;
    default: return -1;
    }

L_053896:
    /* 0x053896 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x053898 move.w #$202, $6364(a5) */
    wr16(m, a5 + 0x6364u, 0x0202u);
    /* 0x05389E move.w $6364(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x6364u));
    /* 0x0538A2 jsr $96d0a.l */
    push_long(m, r, 0x000538A8u);
    if (helper_096D0A(m, r) != 0) return -1;
    /* 0x0538A8 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x0538AA lea.l $138a(a5), a0 */
    r->a[0] = a5 + 0x138Au;
    /* 0x0538AE lea.l $138e(a5), a1 */
    r->a[1] = a5 + 0x138Eu;
    /* 0x0538B2 lea.l $138c(a5), a2 */
    r->a[2] = a5 + 0x138Cu;
    /* 0x0538B6 lea.l $1390(a5), a3 */
    r->a[3] = a5 + 0x1390u;
    /* 0x0538BA bra.w $538f4 */
    goto L_0538F4;

L_0538FC:
    /* 0x0538FC addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x0538FE btst.b #$2, $6316(a5) ; 0x053904 bne.w $538f4 */
    if ((rd8(m, a5 + 0x6316u) & 0x04u) != 0u) goto L_0538F4;
    /* 0x053908 (no capture reaches it yet, not counted) */
    return -1;

L_0538F4:
    /* 0x0538F4 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x0538F8 jsr $a86.w */
    push_long(m, r, 0x000538FCu);
    r->pc = 0x000A86u;
    return 0;
}

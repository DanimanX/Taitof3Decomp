/* ROM 0x08D65C: credits/staff roll or high-score scrolling screen task coroutine with fade in/out, leaderboard drawing, and trap #4/#5 yields. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x002FF4: C-callable palette fade-in wrapper from 0x0031FA via Pb_002F00; returns slot pointer in D0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);               /* 0x002FFC movea.l $8(a6), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6_frame + 0x0Cu) << 6)); /* 0x003000,0x003010 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) return -1;

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00301E rts */
    return 0;
}

/* ROM 0x08A85A: tile a (D4+1)x(D3+1) grid of RLE blocks A0 into 0x613000 with strides D6.w/hi(D6). */
static int sub_08A85A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d0;

    d0 = ((uint32_t)d3w << 16) | d1w;               /* 0x08A85A..0x08A860 */
    r->d[0] = d0;

    for (;;) {                                      /* 0x08A862 */
        d1w = (uint16_t)d0;
        d3w = (uint16_t)(d0 >> 16);                 /* 0x08A864..0x08A868 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[3] = set_word(r->d[3], d3w);

        for (;;) {                                  /* 0x08A86A */
            uint32_t save_sp = r->a[7] - 8u;
            uint16_t off;
            uint32_t dst;

            r->a[7] = save_sp;                      /* 0x08A86A movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                    /* 0x08A86E clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A870 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A872 clr.w -(a7) */
            push_word(m, r, d5w);                   /* 0x08A874 move.w d5, -(a7) */
            off = (uint16_t)((uint16_t)(d1w << 2) + (uint16_t)(d2w << 7)); /* 0x08A876..0x08A87A */
            dst = (uint32_t)(0x00613000 + (int32_t)(int16_t)off); /* 0x08A87C..0x08A87E */
            r->d[1] = dst;
            r->d[2] = set_word(r->d[2], (uint16_t)(d2w << 7));
            push_long(m, r, dst);                   /* 0x08A884 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x08A886 move.l a0, -(a7) */
            push_long(m, r, 0x0008A88Eu);           /* 0x08A888 jsr $53a0.l */
            if (Pb_0053A0(m, r) < 0) return -1;
            r->a[7] += 16u;                         /* 0x08A88E lea.l $10(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);        /* 0x08A892 movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] = save_sp + 8u;

            d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)d6); /* 0x08A896 add.w d6, d1 */
            r->d[1] = set_word(r->d[1], d1w);
            d3w = (uint16_t)(d3w - 1u);             /* 0x08A898 dbra d3, $8a86a */
            r->d[3] = set_word(r->d[3], d3w);
            if (d3w == 0xFFFFu) {
                break;
            }
        }

        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A89C swap d6 */
        d2w = (uint16_t)(d2w + (uint16_t)d6);       /* 0x08A89E add.w d6, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A8A0 swap d6 */
        r->d[6] = d6;
        d4w = (uint16_t)(d4w - 1u);                 /* 0x08A8A2 dbra d4, $8a862 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x08A8A6 rts */
    return 0;
}

/* partial 0x08A73E: compute tile strides D6 from header at A0 and dispatch on D0.w (handler 3 = 0x08A85A). */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 6u;
    uint32_t a0 = r->a[0];
    uint32_t d6;
    uint32_t target;

    wr32(m, sp - 4u, r->a[6]);                      /* 0x08A73E link.w a6, #$fffe */
    r->a[6] = sp - 4u;
    r->a[7] = a6_frame;

    d6 = (uint32_t)(uint16_t)(rd8(m, a0 + 1u) + 1u) << 16; /* 0x08A742..0x08A74A */
    d6 |= (uint16_t)(rd8(m, a0) + 1u);              /* 0x08A74C..0x08A74E */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A750 swap d6 */
    r->d[6] = d6;

    target = rd32(m, 0x0008A760u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x08A752 */
    push_long(m, r, 0x0008A758u);
    if (target == 0x0008A85Au) {
        if (sub_08A85A(m, r) < 0) return -1;
    } else {
        return -1;
    }

    r->a[6] = rd32(m, sp - 4u);                     /* 0x08A75A unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08A75C rts */
    return 0;
}

static int pb_0B662E_draw_spr(const f3mem_t *m, f3regs_t *r, uint32_t ptr, uint16_t x, uint16_t y, uint16_t pal, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    rc = Pb_002A70(m, r);
    r->a[7] += 14u;
    return rc;
}

static int pb_0B662E_glyph(const f3mem_t *m, f3regs_t *r, uint8_t ch, uint32_t ret_pc)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
    push_long(m, r, ret_pc);
    return Pb_0A9326(m, r);
}

/* ROM 0x0B662E: draw 1P leaderboard entries (shares body 0x0B6658 with Pb_0B6644). */
static int sub_0B662E(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t glyph_ret[3] = { 0x000B6942u, 0x000B69A2u, 0x000B6A02u };
    static const uint32_t spr_ret0[3]  = { 0x000B6962u, 0x000B69C2u, 0x000B6A22u };
    static const uint32_t spr_ret1[3]  = { 0x000B6980u, 0x000B69E0u, 0x000B6A40u };
    uint32_t entry_sp = r->a[7];
    int rc;

    wr16(m, 0x0041F76Cu, 1u);                      /* 0x0B662E move.w #$1, $41f76c.l */
    r->a[0] = 0x0041EFF0u;                          /* 0x0B6636 lea.l $41eff0.l, a0 */
    r->a[2] = 0x000B6A92u;                          /* 0x0B663C lea.l $b6a92.l, a2 */
    r->d[0] = set_word(r->d[0], 0u);                /* 0x0B6642..0x0B6658 bra.b $b6658 ; clr.w d0 */

    do {
        uint8_t kind;

        push_long(m, r, r->a[2]);
        push_long(m, r, r->d[0]);                   /* 0x0B665A movem.l d0/a2, -(a7) */
        r->a[1] = rd32(m, r->a[2] + (uint32_t)(int16_t)r->d[0] * 4u); /* 0x0B665E */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[1])); /* 0x0B6662 */
        r->a[1] += 2u;
        r->d[2] = set_word(r->d[2], rd16(m, r->a[1])); /* 0x0B6664 */
        r->a[1] += 2u;
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + rd16(m, 0x0041F816u)); /* 0x0B6666 */
        kind = rd8(m, r->a[1]);                     /* 0x0B666C */
        r->a[1] += 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | kind;
        push_long(m, r, 0x000B6690u);
        if (kind == 0u) {
            rc = Pb_0A9BF8(m, r);                   /* 0x0B6682 */
        } else if (kind == 1u) {
            rc = Pb_0A9D4E(m, r);                   /* 0x0B668A */
        } else {
            rc = Pb_0A9DAA(m, r);                   /* 0x0B667A */
        }
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7]);
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                              /* 0x0B6690 movem.l (a7)+, d0/a2 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 1u); /* 0x0B6694 */
    } while ((uint16_t)r->d[0] < 0x16u);

    r->a[2] = 0x000B6C08u;                          /* 0x0B669E */
    r->d[0] = set_word(r->d[0], 4u);                /* 0x0B66A4 */
    wr8(m, 0x0041F871u, 1u);                        /* 0x0B66A8 */

    do {
        uint8_t val, icon;
        uint16_t init_pal;

        push_long(m, r, r->d[0]);                   /* 0x0B66B0 movem.l d0, -(a7) */
        val = rd8(m, r->a[0] + 4u);                 /* 0x0B66B4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
        if (val < 0x1Fu) {
            r->d[3] = set_word(r->d[3], 0u);
            while ((uint8_t)r->d[0] >= 0x0Au) {
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x0Au);
                r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] + 1u);
            }
            r->d[1] = set_word(r->d[1], rd16(m, r->a[2]));
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 2u) + rd16(m, 0x0041F816u));
            if ((uint16_t)r->d[3] != 0u) {
                push_long(m, r, r->d[2]);
                push_long(m, r, r->d[1]);
                push_long(m, r, r->d[0]);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x30u);
                rc = pb_0B662E_glyph(m, r, (uint8_t)r->d[3], 0x000B67EEu);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7]);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;
                rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B680Au);
                if (rc < 0) return rc;
            }
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u);
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            rc = pb_0B662E_glyph(m, r, (uint8_t)((uint8_t)r->d[0] + 0x30u), 0x000B6824u);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6840u);
            if (rc < 0) return rc;
        } else {
            r->d[1] = set_word(r->d[1], rd16(m, r->a[2]));
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 2u) + rd16(m, 0x0041F816u));
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
            r->a[1] = 0x00015402u;
            rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6704u);
            if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u);
            r->a[1] = 0x00015470u;
            rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B672Au);
            if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u);
            r->a[1] = 0x00015470u;
            rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x0130u, 0x000B6750u);
            if (rc < 0) return rc;
        }

        icon = rd8(m, r->a[0] + 8u);
        r->d[0] = (uint32_t)icon;
        r->d[2] = set_word(r->d[2], rd16(m, 0x000B6A82u + (uint32_t)(int16_t)r->d[0] * 2u));
        r->a[1] = rd32(m, 0x000B6A62u + (uint32_t)(int16_t)r->d[0] * 4u);
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 6u));
        push_long(m, r, r->d[2]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 8u);
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 8u + rd16(m, 0x0041F816u));
        rc = pb_0B662E_draw_spr(m, r, 0x0001F06Au, (uint16_t)r->d[0], (uint16_t)r->d[1], 0x0166u, 0x000B6894u);
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + rd16(m, 0x0041F816u));
        rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[0], (uint16_t)r->d[1], (uint16_t)r->d[2], 0x000B68B8u);
        if (rc < 0) return rc;

        push_long(m, r, r->a[2]);
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));
        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 10u) + rd16(m, 0x0041F816u));
        r->a[2] = r->a[0];
        push_long(m, r, 0x000B68D6u);
        push_long(m, r, 0x000AB2CEu);
        rc = Pb_0AB2D2(m, r);
        if (rc < 0) return rc;
        rc = Pb_0AB596(m, r);
        if (rc < 0) return rc;
        r->a[2] = rd32(m, r->a[7]);
        r->a[7] += 4u;

        r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u));
        r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 14u) + rd16(m, 0x0041F816u));
        r->d[3] = set_word(r->d[3], 0u);
        if (rd16(m, 0x0041F772u) == 0x000Bu && rd16(m, 0x0041F774u) == 1u) {
            uint8_t rank_idx = rd8(m, 0x0041F871u);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rank_idx;
            if (rank_idx == rd8(m, 0x0041F870u)) {
                goto draw_initials;
            }
        }
        if (rd8(m, r->a[0] + 5u) == 0x4Eu && rd8(m, r->a[0] + 6u) == 0x41u && rd8(m, r->a[0] + 7u) == 0x4Bu) {
            r->d[3] = set_word(r->d[3], 1u);
        }
    draw_initials:
        init_pal = ((uint16_t)r->d[3] != 0u) ? 0x012Eu : 0x0130u;
        for (int i = 0; i < 3; i++) {
            uint8_t c = rd8(m, r->a[0] + 5u + (uint32_t)i);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
            if (c != 0u && c != 0x20u) {
                push_long(m, r, r->d[3]);
                push_long(m, r, r->d[2]);
                push_long(m, r, r->d[1]);
                push_long(m, r, r->d[0]);
                rc = pb_0B662E_glyph(m, r, c, glyph_ret[i]);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7]);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                rc = pb_0B662E_draw_spr(m, r, r->a[1], (uint16_t)r->d[1], (uint16_t)r->d[2], init_pal,
                                        ((uint16_t)r->d[3] != 0u) ? spr_ret1[i] : spr_ret0[i]);
                if (rc < 0) return rc;
            }
            if (i < 2) {
                r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x10u);
            }
        }

        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u));
        r->a[0] += 0x10u;
        r->a[2] += 0x10u;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 1u);
    } while ((uint16_t)r->d[0] != 0xFFFFu);

    r->a[7] = entry_sp + 4u;                        /* 0x0B6A60 rts */
    return 0;
}

int Pb_08D65C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x08D65Cu: goto L_08D65C;
    case 0x08D65Eu: goto L_08D65E;
    case 0x08D666u: goto L_08D666;
    case 0x08D684u: goto L_08D684;
    case 0x08D6AEu: goto L_08D6AE;
    case 0x08D6BEu: goto L_08D6BE;
    case 0x08D710u: goto L_08D710;
    case 0x08D734u: goto L_08D734;
    case 0x08D738u: goto L_08D738;
    case 0x08D740u: goto L_08D740;
    default: return -1;
    }

L_08D65C:
    {
        uint32_t sp = r->a[7];                      /* 0x08D65C trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008D65Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08D65E:
    push_long(m, r, 0x0008D664u);                   /* 0x08D65E jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    r->pc = 0x0008D664u;                            /* 0x08D664 trap #$5 */
    return 0;

L_08D666:
    push_word(m, r, 0x0010u);                       /* 0x08D666 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x08D66A move.w #$6, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08D66E move.w #$20, -(a7) */
    push_long(m, r, 0x00083334u);                   /* 0x08D672 move.l #$83334, -(a7) */
    push_long(m, r, 0x0008D67Eu);                   /* 0x08D678 jsr $2ff4.l */
    if (sub_002FF4(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08D67E lea.l $a(a7), a7 */
    r->pc = 0x0008D682u;                            /* 0x08D682 trap #$5 */
    return 0;

L_08D684:
    r->a[0] = 0x000265DCu;                          /* 0x08D684 lea.l $265dc.l, a0 */
    r->d[0] = 3u;                                   /* 0x08D68A moveq #$3, d0 */
    r->d[1] = set_word(r->d[1], 0u);                /* 0x08D68C move.w #$0, d1 */
    r->d[2] = set_word(r->d[2], 0u);                /* 0x08D690 move.w #$0, d2 */
    r->d[3] = set_word(r->d[3], 9u);                /* 0x08D694 move.w #$9, d3 */
    r->d[4] = set_word(r->d[4], 7u);                /* 0x08D698 move.w #$7, d4 */
    r->d[5] = set_word(r->d[5], 0x20u);             /* 0x08D69C move.w #$20, d5 */
    push_long(m, r, 0x0008D6A6u);                   /* 0x08D6A0 jsr $8a73e.l */
    if (sub_08A73E(m, r) < 0) return -1;
    push_long(m, r, 0x00000040u);                   /* 0x08D6A6 move.l #$40, -(a7) */
    r->pc = 0x0008D6ACu;                            /* 0x08D6AC trap #$4 */
    return 0;

L_08D6AE:
    r->a[7] += 4u;                                  /* 0x08D6AE addq.l #$4, a7 */
    wr16(m, 0x0041F816u, 0x00E8u);                  /* 0x08D6B0 move.w #$e8, $41f816.l */
    r->d[7] = set_word(r->d[7], 0x0337u);           /* 0x08D6B8 move.w #$337, d7 */
    r->pc = 0x0008D6BCu;                            /* 0x08D6BC trap #$5 */
    return 0;

L_08D6BE:
    {
        uint32_t save_sp = r->a[7] - 4u;            /* 0x08D6BE movem.l d7, -(a7) */
        int16_t y = (int16_t)rd16(m, 0x0041F816u);  /* 0x08D6C2 */
        uint16_t cnt;

        r->a[7] = save_sp;
        wr32(m, save_sp, r->d[7]);

        if (y < 0x00E8) {                           /* 0x08D6C2..0x08D6CA */
            if (y > (int16_t)0xFF18) {              /* 0x08D6CC..0x08D6D4 */
                push_long(m, r, 0x0008D6DCu);       /* 0x08D6D6 jsr $b662e.l */
                if (sub_0B662E(m, r) < 0) return -1;
            }
            if ((int16_t)rd16(m, 0x0041F816u) < (int16_t)0xFF80) { /* 0x08D6DC..0x08D6E4 */
                push_word(m, r, rd16(m, 0x0041F816u)); /* 0x08D6E6 */
                wr16(m, 0x0041F816u, (uint16_t)(rd16(m, 0x0041F816u) + 0x0168u)); /* 0x08D6EC */
                push_long(m, r, 0x0008D6FAu);       /* 0x08D6F4 jsr $b6644.l */
                if (Pb_0B6644(m, r) < 0) return -1;
                wr16(m, 0x0041F816u, rd16(m, r->a[7])); /* 0x08D6FA move.w (a7)+, $41f816.l */
                r->a[7] += 2u;
            }
        }

        r->d[7] = rd32(m, save_sp);                 /* 0x08D700 movem.l (a7)+, d7 */
        r->a[7] = save_sp + 4u;
        wr16(m, 0x0041F816u, (uint16_t)(rd16(m, 0x0041F816u) - 1u)); /* 0x08D704 subq.w #$1, $41f816.l */
        cnt = (uint16_t)((uint16_t)r->d[7] - 1u);   /* 0x08D70A dbra d7, $8d6bc */
        r->d[7] = set_word(r->d[7], cnt);
        if (cnt != 0xFFFFu) {
            r->pc = 0x0008D6BCu;
            return 0;
        }
        r->pc = 0x0008D70Eu;                        /* 0x08D70E trap #$5 */
        return 0;
    }

L_08D710:
    push_word(m, r, 0x0010u);                       /* 0x08D710 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x08D714 move.w #$6, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08D718 move.w #$20, -(a7) */
    push_long(m, r, 0x00083334u);                   /* 0x08D71C move.l #$83334, -(a7) */
    push_long(m, r, 0x0008D728u);                   /* 0x08D722 jsr $3020.l */
    if (Pb_003020(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08D728 lea.l $a(a7), a7 */
    push_long(m, r, 0x00000040u);                   /* 0x08D72C move.l #$40, -(a7) */
    r->pc = 0x0008D732u;                            /* 0x08D732 trap #$4 */
    return 0;

L_08D734:
    r->a[7] += 4u;                                  /* 0x08D734 addq.l #$4, a7 */
    r->pc = 0x0008D736u;                            /* 0x08D736 trap #$5 */
    return 0;

L_08D738:
    push_long(m, r, 0x0008D73Eu);                   /* 0x08D738 jsr $58da.l */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->pc = 0x0008D73Eu;                            /* 0x08D73E trap #$5 */
    return 0;

L_08D740:
    r->pc = 0x0008D740u;                            /* 0x08D740 rts (no capture reaches it yet, not counted) */
    return 0;
}

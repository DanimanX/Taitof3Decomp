/* ROM 0x028A78: update 24 laser/beam segments at A4 and emit sprite words below A0 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

static void emit_seg(const f3mem_t *m, f3regs_t *r, uint16_t code, uint16_t attr)
{
    uint16_t d2w = (uint16_t)(r->d[2] & 0x0FFFu);

    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] -= 8u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], d2w);
    r->a[0] -= 2u;
    wr16(m, r->a[0], (uint16_t)r->d[3]);
    r->a[0] -= 2u;
    wr16(m, r->a[0], code);
    r->a[0] -= 2u;
    wr16(m, r->a[0], attr);
}

int Gl_028A78(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    /* 0x028A78 movea.l $6204(a5),a1 ; lea.l $50(a1),a1 */
    r->a[1] = rd32(m, r->a[5] + 0x6204u) + 0x50u;
    /* 0x028A80 moveq #$17,d7 */
    d7w = 0x17u;
    r->d[7] = d7w;

    do {
        uint16_t d5w;
        uint8_t flag2;
        uint16_t d1w;
        uint16_t d6w;

        /* 0x028A82 move.w (a4),d5 ; bpl.b $28a90 */
        d5w = rd16(m, r->a[4]);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w < 0) {
            goto next;
        }

        /* 0x028A90 subq.w #$1,d5 ; move.w d5,(a4) ; bmi.b $28a86 */
        d5w = (uint16_t)(d5w - 1u);
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[4], d5w);
        if ((int16_t)d5w < 0) {
            goto next;
        }

        /* 0x028A96 tst.b $2(a4) */
        flag2 = rd8(m, r->a[4] + 2u);
        if (flag2 != 0u) {
            /* 0x028A9C move.l -$2bbc(a5),d0 ; add.l d0,$8(a4) */
            r->d[0] = rd32(m, r->a[5] - 0x2BBCu);
            wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
            /* 0x028AA4 cmpi.w #$4e,d5 ; bcc.b $28a86 */
            if (d5w >= 0x4Eu) {
                goto next;
            }
        } else {
            /* 0x028AAC cmpi.w #$4e,d5 ; bcc.b $28a86 */
            if (d5w >= 0x4Eu) {
                goto next;
            }
            /* 0x028AB2 move.l -$2bbc(a5),d0 ; add.l d0,$8(a4) */
            r->d[0] = rd32(m, r->a[5] - 0x2BBCu);
            wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
        }

        /* 0x028ABA cmpi.w #$f,d5 ; bls.b $28aec */
        if (d5w <= 0x0Fu) {
            /* 0x028AEC lea.l $e8(pc,d5.w*4),a2 -> 0x028BD6 + d5w*4 */
            r->a[2] = 0x00028BD6u + (uint32_t)(int32_t)(int16_t)d5w * 4u;
            goto read_tbl;
        }
        /* 0x028AC0 subi.w #$46,d5 ; bpl.b $28ae4 */
        d5w = (uint16_t)(d5w - 0x46u);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w >= 0) {
            /* 0x028AE4 lea.l $d0(pc,d5.w*4),a2 -> 0x028BB6 + d5w*4 */
            r->a[2] = 0x00028BB6u + (uint32_t)(int32_t)(int16_t)d5w * 4u;
            goto read_tbl;
        }

        /* 0x028AC6 andi.w #$1,d5 ; beq.b $28ad8 */
        d5w &= 1u;
        r->d[5] = set_word(r->d[5], d5w);
        r->d[4] = 0u;
        r->d[5] = 0u;
        r->d[6] = (d5w != 0u) ? 4u : 0x10u;
        /* 0x028AD2 / 0x028ADE add.b $3(a4),d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + rd8(m, r->a[4] + 3u));
        goto check_flag2;

    read_tbl:
        /* 0x028AF2..0x028B00 */
        r->d[5] = rd8(m, r->a[2]);
        r->a[2] += 1u;
        r->d[4] = set_word(r->d[4], (uint16_t)(int16_t)(int8_t)rd8(m, r->a[2]));
        r->a[2] += 1u;
        r->d[6] = (uint8_t)(rd8(m, r->a[4] + 3u) + rd8(m, r->a[2]));
        r->a[2] += 1u;

    check_flag2:
        /* 0x028B02 tst.b $2(a4) ; bne.b $28b22 */
        if (flag2 == 0u) {
            /* 0x028B08 move.w (a4),d6 ; cmpi.w #$f,d6 ; bhi.b $28b18 */
            d6w = rd16(m, r->a[4]);
            if (d6w <= 0x0Fu) {
                /* 0x028B10 move.w $104(pc,d6.w*2),d6 -> 0x028C16 + d6w*2 */
                d6w = rd16(m, 0x00028C16u + (uint32_t)d6w * 2u);
            } else {
                /* 0x028B18 andi.w #$1,d6 ; add.w d6,d6 ; addi.w #$34,d6 */
                d6w = (uint16_t)(((d6w & 1u) * 2u) + 0x34u);
            }
            r->d[6] = set_word(r->d[6], d6w);
        }

        /* 0x028B22 move.w $c(a4),d1 */
        d1w = rd16(m, r->a[4] + 0x0Cu);
        r->d[1] = set_word(r->d[1], d1w);
        /* 0x028B26..0x028B30 */
        r->d[2] = divs_w((int32_t)(rd32(m, r->a[4] + 4u) - rd32(m, r->a[5] - 0x2968u)), (int16_t)d1w);
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 0x11u));
        /* 0x028B34..0x028B40 */
        r->d[3] = divs_w((int32_t)rd32(m, r->a[4] + 8u), (int16_t)d1w);
        r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] + r->d[4] + rd16(m, r->a[4] + 0x0Eu)) & 0x0FFFu));

        /* 0x028B44 cmpa.l a1,a0 ; bls.b $28bac */
        if (r->a[0] <= r->a[1]) {
            goto next;
        }

        /* 0x028B48 move.w $12(a4),d1 ; beq.b $28b5e */
        d1w = rd16(m, r->a[4] + 0x12u);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w != 0u) {
            emit_seg(m, r, (uint16_t)r->d[5], d1w);
        }

        /* 0x028B5E move.w $14(a4),d1 ; beq.b $28b76 */
        d1w = rd16(m, r->a[4] + 0x14u);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w != 0u) {
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
            emit_seg(m, r, (uint16_t)r->d[5], d1w);
        }

        /* 0x028B76..0x028B86 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
        emit_seg(m, r, (uint16_t)r->d[5], rd16(m, r->a[4] + 0x16u));

        /* 0x028B8A..0x028BAA */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 6u));
        r->d[1] = flag2 ? 0x15u : 0x0Au;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, 0x000C71CEu)));
        emit_seg(m, r, (uint16_t)r->d[5], (uint16_t)r->d[1]);

    next:
        /* 0x028BAC lea.l $18(a4),a4 ; dbra d7,$28a82 */
        r->a[4] += 0x18u;
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    /* 0x028BB4 rts */
    r->a[7] += 4u;
    return 0;
}

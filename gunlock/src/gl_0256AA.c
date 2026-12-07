/* ROM 0x0256AA: check active hitboxes in A5-0x3CF0 table against bounds D2-D5 and accumulate score/flags into D1 */
#include "gl_auto.h"

static void accum_d1_and_check_p1(f3regs_t *r, uint16_t word, int advance_a0)
{
    uint16_t d0w, d2w;

    /* 0x025712..0x02572C / 0x025762..0x02577C / 0x0257AA..0x0257C4 */
    d2w = word & 0x3FFFu;
    d0w = (uint16_t)r->d[1] & 0x3FFFu;
    d0w = (uint16_t)(d0w + d2w);
    if (d0w >= 0x3FFFu) {
        d0w = 0x3FFFu;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], 0x3FFFu);
    if (advance_a0) {
        r->a[0] += 2u;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((((uint16_t)r->d[1] | word) & 0xC000u) + d0w));
}

int Gl_0256AA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    /* 0x0256AA move.l d7,-(a7) */
    push_long(m, r, r->d[7]);
    /* 0x0256AC clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    /* 0x0256AE move.w -$3cf8(a5),d7 */
    cnt = rd16(m, r->a[5] - 0x3CF8u);
    r->d[7] = set_word(r->d[7], cnt);
    /* 0x0256B2 bpl.b $256b8 */
    if (cnt & 0x8000u) {
        /* 0x0256B4 move.l (a7)+,d7 ; rts */
        r->d[7] = rd32(m, r->a[7]);
        r->a[7] += 8u;
        return 0;
    }

    /* 0x0256B8 lea.l -$3cf0(a5),a0 */
    r->a[0] = r->a[5] - 0x3CF0u;

    for (;;) {
        int32_t v;
        uint16_t flag;

        /* 0x0256BC cmp.l (a0)+,d5 ; ble.b $256d8 */
        v = (int32_t)rd32(m, r->a[0]);
        r->a[0] += 4u;
        if ((int32_t)r->d[5] <= v) {
            r->a[0] += 0x1Cu; /* 0x0256D8 */
            goto next_iter;
        }
        /* 0x0256C0 cmp.l (a0)+,d4 ; bgt.b $256e4 */
        v = (int32_t)rd32(m, r->a[0]);
        r->a[0] += 4u;
        if ((int32_t)r->d[4] > v) {
            r->a[0] += 0x18u; /* 0x0256E4 */
            goto next_iter;
        }
        /* 0x0256C4 cmp.l (a0)+,d3 ; ble.b $256f0 */
        v = (int32_t)rd32(m, r->a[0]);
        r->a[0] += 4u;
        if ((int32_t)r->d[3] <= v) {
            r->a[0] += 0x14u; /* 0x0256F0 */
            goto next_iter;
        }
        /* 0x0256C8 cmp.l (a0)+,d2 ; ble.b $256fc */
        v = (int32_t)rd32(m, r->a[0]);
        r->a[0] += 4u;
        if ((int32_t)r->d[2] > v) {
            r->a[0] += 0x10u; /* 0x0256CC */
            goto next_iter;
        }

        /* 0x0256FC tst.w (a0)+ ; bne.b $2574e */
        flag = rd16(m, r->a[0]);
        r->a[0] += 2u;
        if (flag == 0u) {
            uint8_t b;
            /* 0x025700 move.b ([$a,a0]),d0 ; andi.w #$3,d0 ; beq.w $257de */
            b = rd8(m, rd32(m, r->a[0] + 0x0Au));
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));
            if ((r->d[0] & 0xFFFFu) == 0u) {
                r->a[0] += 0x0Eu; /* 0x0257DE */
                goto next_iter;
            }
            /* 0x02570E movem.l d2-d3,-(a7) */
            push_long(m, r, r->d[3]);
            push_long(m, r, r->d[2]);
            accum_d1_and_check_p1(r, rd16(m, r->a[0]), 1);
            /* 0x02572E tst.b -$34ee(a5) ; bne.b $25736 ; clr.w d1 */
            if (rd8(m, r->a[5] - 0x34EEu) == 0u) {
                r->d[1] = set_word(r->d[1], 0u);
            }
            /* 0x025736 movem.l (a7)+,d2-d3 */
            r->d[2] = rd32(m, r->a[7]);
            r->d[3] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            /* 0x02573A addq.l #$8,a0 ; movea.l (a0)+,a1 */
            r->a[0] += 8u;
            r->a[1] = rd32(m, r->a[0]);
            r->a[0] += 4u;
            /* 0x02573E andi.b #$fc,(a1) ; ori.b #$c,(a1) */
            wr8(m, r->a[1], (uint8_t)((rd8(m, r->a[1]) & 0xFCu) | 0x0Cu));
            goto next_iter;
        }

        /* 0x02574E cmp.l $2(a0),d2 ; bgt.b $25796 */
        if ((int32_t)r->d[2] <= (int32_t)rd32(m, r->a[0] + 2u)) {
            /* 0x025754 btst.b #$0,([$a,a0]) ; beq.b $25796 */
            if ((rd8(m, rd32(m, r->a[0] + 0x0Au)) & 1u) != 0u) {
                /* 0x02575E movem.l d2-d3,-(a7) */
                push_long(m, r, r->d[3]);
                push_long(m, r, r->d[2]);
                accum_d1_and_check_p1(r, rd16(m, r->a[0]), 0);
                /* 0x02577E movea.l $a(a0),a1 ; andi.b #$fe,(a1) ; ori.b #$4,(a1) */
                r->a[1] = rd32(m, r->a[0] + 0x0Au);
                wr8(m, r->a[1], (uint8_t)((rd8(m, r->a[1]) & 0xFEu) | 0x04u));
                /* 0x02578A tst.b -$34ee(a5) ; bne.b $25792 ; clr.w d1 */
                if (rd8(m, r->a[5] - 0x34EEu) == 0u) {
                    r->d[1] = set_word(r->d[1], 0u);
                }
                /* 0x025792 movem.l (a7)+,d2-d3 */
                r->d[2] = rd32(m, r->a[7]);
                r->d[3] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
            }
        }

        /* 0x025796 cmp.l $6(a0),d3 ; ble.b $257de */
        if ((int32_t)r->d[3] > (int32_t)rd32(m, r->a[0] + 6u)) {
            /* 0x02579C btst.b #$1,([$a,a0]) ; beq.b $257de */
            if ((rd8(m, rd32(m, r->a[0] + 0x0Au)) & 2u) != 0u) {
                /* 0x0257A6 movem.l d2-d3,-(a7) */
                push_long(m, r, r->d[3]);
                push_long(m, r, r->d[2]);
                accum_d1_and_check_p1(r, rd16(m, r->a[0]), 0);
                /* 0x0257C6 movea.l $a(a0),a1 ; andi.b #$fd,(a1) ; ori.b #$8,(a1) */
                r->a[1] = rd32(m, r->a[0] + 0x0Au);
                wr8(m, r->a[1], (uint8_t)((rd8(m, r->a[1]) & 0xFDu) | 0x08u));
                /* 0x0257D2 tst.b -$34ee(a5) ; bne.b $257da ; clr.w d1 */
                if (rd8(m, r->a[5] - 0x34EEu) == 0u) {
                    r->d[1] = set_word(r->d[1], 0u);
                }
                /* 0x0257DA movem.l (a7)+,d2-d3 */
                r->d[2] = rd32(m, r->a[7]);
                r->d[3] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
            }
        }

        /* 0x0257DE lea.l $e(a0),a0 */
        r->a[0] += 0x0Eu;

    next_iter:
        /* 0x0257E2 dbra d7,$256bc */
        cnt = (uint16_t)(r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    /* 0x0257E6 move.l (a7)+,d7 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

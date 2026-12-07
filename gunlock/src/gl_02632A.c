/* ROM 0x02632A: update shield/health bar tiles when values at A4+0x8E / A4+0xC4 change */
#include "gl_auto.h"

int Gl_02632A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w;
    uint32_t a0, a3;

    /* 0x02632A move.w $c8(a4),d0 ; move.w $8e(a4),$c8(a4) */
    d0w = rd16(m, r->a[4] + 0xC8u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[4] + 0xC8u, rd16(m, r->a[4] + 0x8Eu));
    /* 0x026334 move.w $ca(a4),d1 ; move.w $c4(a4),$ca(a4) */
    d1w = rd16(m, r->a[4] + 0xCAu);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, r->a[4] + 0xCAu, rd16(m, r->a[4] + 0xC4u));
    /* 0x02633E cmp.w $8e(a4),d0 ; bne.b $2634c */
    /* 0x026344 cmp.w $c4(a4),d1 ; bne.b $2634c */
    if (d0w == rd16(m, r->a[4] + 0x8Eu) && d1w == rd16(m, r->a[4] + 0xC4u)) {
        /* 0x02634A rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02634C lea.l $61cb82.l,a0 ; lea.l -$400(a0),a3 */
    a0 = 0x61CB82u;
    a3 = a0 - 0x400u;
    /* 0x026356 tst.b -$5d1a(a5) ; beq.b $26376 */
    /* 0x02635C tst.b -$5d18(a5) ; beq.b $26376 */
    if (rd8(m, r->a[5] - 0x5D1Au) != 0u && rd8(m, r->a[5] - 0x5D18u) != 0u) {
        /* 0x026362 lea.l -$200(a0),a3 */
        a3 = a0 - 0x200u;
        /* 0x026366..026372 clr.l -$2(a3), -$82(a3), -$102(a3), -$182(a3) */
        wr32(m, a3 - 0x002u, 0u);
        wr32(m, a3 - 0x082u, 0u);
        wr32(m, a3 - 0x102u, 0u);
        wr32(m, a3 - 0x182u, 0u);
    }

    /* 0x026376 tst.b -$5d18(a5) ; beq.b $26384 ; cmpi.b #$1,$29(a4) ; bne.b $26388 */
    if (rd8(m, r->a[5] - 0x5D18u) == 0u || rd8(m, r->a[4] + 0x29u) == 1u) {
        /* 0x026384 moveq #$7,d2 ; bra.b $263e2 */
        d2w = 7u;
        r->d[2] = 7u;
        goto draw_e2e4;
    }

    /* 0x026388 move.w $8e(a4),d2 ; sub.w $c4(a4),d2 ; subq.w #$1,d2 ; bmi.b $263ae */
    d2w = (uint16_t)(rd16(m, r->a[4] + 0x8Eu) - rd16(m, r->a[4] + 0xC4u) - 1u);
    r->d[2] = set_word(r->d[2], d2w);
    if ((d2w & 0x8000u) == 0u) {
        /* 0x026394 move.w #$e2e0,d0 ; move.w d0,d1 ; addq.b #$1,d1 */
        d0w = 0xE2E0u;
        d1w = 0xE2E1u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        for (;;) {
            /* 0x02639C cmpa.l a3,a0 ; bls.b $263fc */
            if (a0 <= a3) {
                goto done;
            }
            /* 0x0263A0 move.w d0,(a0) ; move.w d1,-$2(a0) ; lea.l -$80(a0),a0 */
            wr16(m, a0, d0w);
            wr16(m, a0 - 2u, d1w);
            a0 -= 0x80u;
            /* 0x0263AA dbra d2,$2639c */
            d2w = (uint16_t)(d2w - 1u);
            r->d[2] = set_word(r->d[2], d2w);
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x0263AE move.w $c4(a4),d2 ; cmp.w $8e(a4),d2 ; bls.b $263bc ; move.w $8e(a4),d2 */
    d2w = rd16(m, r->a[4] + 0xC4u);
    if (d2w > rd16(m, r->a[4] + 0x8Eu)) {
        d2w = rd16(m, r->a[4] + 0x8Eu);
    }
    /* 0x0263BC subq.w #$1,d2 ; bmi.b $263da */
    d2w = (uint16_t)(d2w - 1u);
    r->d[2] = set_word(r->d[2], d2w);
    if ((d2w & 0x8000u) == 0u) {
        /* 0x0263C0 move.w #$e2e2,d0 ; move.w d0,d1 ; addq.b #$1,d1 */
        d0w = 0xE2E2u;
        d1w = 0xE2E3u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        for (;;) {
            /* 0x0263C8 cmpa.l a3,a0 ; bls.b $263fc */
            if (a0 <= a3) {
                goto done;
            }
            /* 0x0263CC move.w d0,(a0) ; move.w d1,-$2(a0) ; lea.l -$80(a0),a0 */
            wr16(m, a0, d0w);
            wr16(m, a0 - 2u, d1w);
            a0 -= 0x80u;
            /* 0x0263D6 dbra d2,$263c8 */
            d2w = (uint16_t)(d2w - 1u);
            r->d[2] = set_word(r->d[2], d2w);
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x0263DA moveq #$7,d2 ; sub.w $8e(a4),d2 ; bmi.b $263fc */
    d2w = (uint16_t)(7u - rd16(m, r->a[4] + 0x8Eu));
    r->d[2] = d2w;
    if ((d2w & 0x8000u) != 0u) {
        goto done;
    }

draw_e2e4:
    /* 0x0263E2 move.w #$e2e4,d0 ; move.w d0,d1 ; addq.b #$1,d1 */
    d0w = 0xE2E4u;
    d1w = 0xE2E5u;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        /* 0x0263EA cmpa.l a3,a0 ; bls.b $263fc */
        if (a0 <= a3) {
            break;
        }
        /* 0x0263EE move.w d0,(a0) ; move.w d1,-$2(a0) ; lea.l -$80(a0),a0 */
        wr16(m, a0, d0w);
        wr16(m, a0 - 2u, d1w);
        a0 -= 0x80u;
        /* 0x0263F8 dbra d2,$263ea */
        d2w = (uint16_t)(d2w - 1u);
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0xFFFFu) {
            break;
        }
    }

done:
    /* 0x0263FC rts */
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] += 4u;
    return 0;
}

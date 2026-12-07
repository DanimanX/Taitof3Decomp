/* ROM 0x026A04: update lock-on level via 0x026A70 and draw player lock-on HUD tiles */
#include "gl_auto.h"

/* ROM 0x026A70: update max lock-on count A4+0x8E from weapon level A4+0x9A */
static int sGl_026A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl;
    uint16_t d0w;

    /* 0x026A70 lea.l $26a98(pc),a0 */
    tbl = 0x026A98u;
    /* 0x026A74 cmpi.b #$3,-$34f0(a5) ; bne.b $26a80 */
    if (rd8(m, r->a[5] - 0x34F0u) == 3u) {
        /* 0x026A7C lea.l $26aa0(pc),a0 */
        tbl = 0x026AA0u;
    }
    r->a[0] = tbl;
    /* 0x026A80 move.w $9a(a4),d0 ; cmpi.w #$3,d0 ; bls.b $26a90 */
    d0w = rd16(m, r->a[4] + 0x9Au);
    if (d0w > 3u) {
        /* 0x026A8A moveq #$3,d0 ; move.w d0,$9a(a4) */
        r->d[0] = 3u;
        d0w = 3u;
        wr16(m, r->a[4] + 0x9Au, 3u);
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    /* 0x026A90 move.w (a0,d0.w*2),$8e(a4) */
    wr16(m, r->a[4] + 0x8Eu, rd16(m, tbl + (uint32_t)d0w * 2u));
    /* 0x026A96 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_026A04(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d3w, d7w;

    /* 0x026A04 jsr $26a70(pc) */
    push_long(m, r, 0x026A08u);
    if (sGl_026A70(m, r) < 0) {
        return -1;
    }

    /* 0x026A08 move.w $9c(a4),d7 ; bmi.b $26a6e */
    d7w = rd16(m, r->a[4] + 0x9Cu);
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w & 0x8000u) {
        /* 0x026A6E rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026A0E subq.w #$1,$9c(a4) */
    wr16(m, r->a[4] + 0x9Cu, (uint16_t)(d7w - 1u));
    /* 0x026A12 tst.w (a4) ; bne.b $26a24 */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x026A16 lea.l $26aa8(pc),a0 ; move.w #$4040,d0 ; move.w #$4458,d3 */
        r->a[0] = 0x026AA8u;
        d0w = 0x4040u;
        d3w = 0x4458u;
    } else {
        /* 0x026A24 lea.l $26ac8(pc),a0 ; move.w #$46c0,d0 ; move.w #$446c,d3 */
        r->a[0] = 0x026AC8u;
        d0w = 0x46C0u;
        d3w = 0x446Cu;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);

    /* 0x026A30 move.w $9a(a4),d1 ; add.w d1,d1 */
    d1w = rd16(m, r->a[4] + 0x9Au);
    d1w = (uint16_t)(d1w + d1w);
    r->d[1] = set_word(r->d[1], d1w);
    /* 0x026A36 lea.l (a0,d1.w*4),a0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)d1w * 4u;
    /* 0x026A3A movea.l $4(a0),a2 ; movea.l (a0),a0 */
    r->a[2] = rd32(m, r->a[0] + 4u);
    r->a[0] = rd32(m, r->a[0]);
    /* 0x026A40 andi.w #$3,d7 ; ror.w #$4,d7 */
    d7w &= 3u;
    d7w = (uint16_t)((d7w >> 4) | (d7w << 12));
    /* 0x026A46 add.w d7,d0 ; add.w d7,d3 */
    d0w = (uint16_t)(d0w + d7w);
    d3w = (uint16_t)(d3w + d7w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);

    /* 0x026A4A moveq #$c,d2 ; moveq #$0,d1 ; moveq #$c,d7 */
    r->d[2] = 0xCu;
    r->d[1] = 0u;
    d7w = 0xCu;
    r->d[7] = 0xCu;
    for (;;) {
        /* 0x026A50 jsr $2cca.l */
        push_long(m, r, 0x026A56u);
        if (Gl_002CCA(m, r) < 0) {
            return -1;
        }
        /* 0x026A56 addi.w #$80,d0 ; addq.l #$2,a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x80u));
        r->a[0] += 2u;
        /* 0x026A5C dbra d7,$26a50 */
        d7w = (uint16_t)(r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    /* 0x026A60 moveq #$c,d2 ; moveq #$4,d1 ; move.w d3,d0 ; lea.l (a2),a0 */
    r->d[2] = 0xCu;
    r->d[1] = 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
    r->a[0] = r->a[2];
    /* 0x026A68 jsr $2cca.l */
    push_long(m, r, 0x026A6Eu);
    if (Gl_002CCA(m, r) < 0) {
        return -1;
    }

    /* 0x026A6E rts */
    r->a[7] += 4u;
    return 0;
}

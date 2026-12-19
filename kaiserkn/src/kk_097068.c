/* ROM 0x097068: copy a sprite tile data block into the C00000 sprite buffer at a ring position */
#include "kk_auto.h"

static void sub_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    /* 096C5C  lea.l $76a2(a5), a2 */
    r->a[2] = a5 + 0x76A2u;
    a2 = r->a[2];

    /* 096C60  moveq #$0, d0 */
    r->d[0] = 0u;
    d0 = 0u;

    /* 096C62  move.b (a2)+, d0 */
    d0 = rd8(m, a2);
    r->d[0] = d0;
    r->a[2] = a2 + 1u;
    a2 = r->a[2];

    /* 096C64  move.b d0, (a1, d1.w) */
    wr8(m, a1 + (uint16_t)d1, (uint8_t)d0);

    /* 096C68  subq.w #$1, d0 */
    d0 = (uint32_t)(int32_t)(d0 - 1u);
    r->d[0] = d0;

    /* 096C6A  bra.b $96c70 */
    goto loop_body;

    /* 096C6C  move.b (a2)+, (a1, d1.w) */
loop_body:
    wr8(m, a1 + (uint16_t)d1, rd8(m, a2));
    r->a[2] = a2 + 1u;
    a2 = r->a[2];

    /* 096C70  addq.w #$1, d1 */
    d1 = (uint32_t)(int32_t)(d1 + 1u);
    r->d[1] = d1;

    /* 096C72  andi.w #$3ff, d1 */
    d1 = d1 & 0x3FFu;
    r->d[1] = d1;

    /* 096C76  dbra d0, $96c6c */
    d0 = (uint32_t)(int32_t)(d0 - 1u);
    r->d[0] = d0;
    if ((int16_t)d0 != -1) {
        goto loop_body;
    }

    /* 096C7A  rts */
}

int Kk_097068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a0, a1, a2;
    uint32_t base_sp;

    /* 097068  movem.l d0-d1/a0-a2, -(a7) */
    r->a[7] = sp - 20u;
    base_sp = r->a[7];
    wr32(m, base_sp + 0u, r->d[0]);
    wr32(m, base_sp + 4u, r->d[1]);
    wr32(m, base_sp + 8u, r->a[0]);
    wr32(m, base_sp + 12u, r->a[1]);
    wr32(m, base_sp + 16u, r->a[2]);

    /* 09706C  move.w $18(a7), d0 */
    d0 = rd16(m, base_sp + 18u);
    r->d[0] = d0;

    /* 097070  movea.l $761c(a5), a0 */
    a0 = rd32(m, a5 + 0x761Cu);
    r->a[0] = a0;

    /* 097074  movea.l (a0, d0.w * 4), a0 */
    a0 = rd32(m, a0 + (uint16_t)d0 * 4u);
    r->a[0] = a0;

    /* 097078  adda.w #$1, a0 */
    a0 = a0 + 1u;
    r->a[0] = a0;

    /* 09707C  moveq #$0, d0 */
    d0 = 0u;
    r->d[0] = 0u;

    /* 09707E  move.b (a0), d0 */
    d0 = rd8(m, a0);
    r->d[0] = d0;

    /* 097080  andi.w #$7f, d0 */
    d0 = d0 & 0x7Fu;
    r->d[0] = d0;

    /* 097084  lea.l $7622(a5), a1 */
    a1 = a5 + 0x7622u;
    r->a[1] = a1;

    /* 097088  tst.b (a1, d0.w) */
    {
        uint8_t v = rd8(m, a1 + (uint16_t)d0);
        /* 09708C  beq.b $970d6 */
        if (v == 0u) {
            goto epilogue;
        }
    }

    /* 09708E  lea.l $c00000.l, a1 */
    a1 = 0x00C00000u;
    r->a[1] = a1;

    /* 097094  move.w $480(a1), d1 */
    d1 = rd16(m, a1 + 0x480u);
    r->d[1] = d1;

    /* 097098  lsr.w #$1, d1 */
    d1 = (d1 >> 1) & 0x7FFFu;
    r->d[1] = d1;

    /* 09709A  tst.b $1d(a7) */
    {
        uint8_t v = rd8(m, base_sp + 0x1Du);
        /* 09709E  bpl.b $970a6 */
        if ((v & 0x80u) == 0u) {
            goto skip_970a0;
        }
    }
    /* 0970A0  move.b $1(a0), $1d(a7) */
    wr8(m, base_sp + 0x1Du, rd8(m, a0 + 1u));
skip_970a0:

    /* 0970A6  tst.b $1f(a7) */
    {
        uint8_t v = rd8(m, base_sp + 0x1Fu);
        /* 0970AA  bpl.b $970b2 */
        if ((v & 0x80u) == 0u) {
            goto skip_970ac;
        }
    }
    /* 0970AC  move.b $1(a0), $1f(a7) */
    wr8(m, base_sp + 0x1Fu, rd8(m, a0 + 1u));
skip_970ac:

    /* 0970B2  lea.l $76a2(a5), a2 */
    a2 = a5 + 0x76A2u;
    r->a[2] = a2;

    /* 0970B6  move.w #$789, (a2)+ */
    wr16(m, a2, 0x0789u);
    a2 += 2u;
    r->a[2] = a2;

    /* 0970BA  move.b (a0), (a2)+ */
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    r->a[2] = a2;

    /* 0970BC  move.b $1d(a7), (a2)+ */
    wr8(m, a2, rd8(m, base_sp + 0x1Du));
    a2 += 1u;
    r->a[2] = a2;

    /* 0970C0  move.b $1f(a7), (a2)+ */
    wr8(m, a2, rd8(m, base_sp + 0x1Fu));
    a2 += 1u;
    r->a[2] = a2;

    /* 0970C4  move.b $1b(a7), (a2)+ */
    wr8(m, a2, rd8(m, base_sp + 0x1Bu));
    a2 += 1u;
    r->a[2] = a2;

    /* 0970C8  move.b #$0, (a2)+ */
    wr8(m, a2, 0u);
    a2 += 1u;
    r->a[2] = a2;

    /* 0970CC  bsr.w $96c5c */
    push_long(m, r, 0x0970D0u);
    sub_096C5C(m, r);

    /* 0970D0  add.w d1, d1 */
    d1 = (uint32_t)(int32_t)(d1 + d1);
    r->d[1] = d1;

    /* 0970D2  move.w d1, $480(a1) */
    wr16(m, a1 + 0x480u, (uint16_t)d1);

epilogue:
    /* 0970D6  movem.l (a7)+, d0-d1/a0-a2 */
    r->d[0] = rd32(m, base_sp + 0u);
    r->d[1] = rd32(m, base_sp + 4u);
    r->a[0] = rd32(m, base_sp + 8u);
    r->a[1] = rd32(m, base_sp + 12u);
    r->a[2] = rd32(m, base_sp + 16u);
    r->a[7] = base_sp + 20u;

    /* 0970DA  rts */
    r->a[7] = sp + 4u;
    return 0;
}

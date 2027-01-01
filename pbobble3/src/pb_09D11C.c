/* ROM 0x09D11C: draw player HUD portraits, text tiles, and center emblem for 60 frames, then advance A6 to 09D18E (includes dead branch at 0x09D14E). */
#include "pb_auto.h"

/* partial 0x09D20C (not counted): draw player character portraits for bits in D1. */
static int sub_09D20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;
    int rc;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[4]);
    if (rd8(m, a5 + 0x3104u) != 0u) {
        goto done;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {
        d7w = (uint16_t)r->d[7];
        goto next_iter;
    }

    r->a[0] = 0x0009D272u;
    r->a[1] = 0x0009D26Eu;
    r->a[2] = 0x0009D27Au;
    r->a[3] = 0x0009D29Au;
    d7w = 0u;
    r->d[7] = 0u;

    for (;;) {
        uint32_t a4 = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->a[4] = a4;
        if ((r->d[1] & (1u << (d7w & 31u))) != 0u) {
            int16_t d0w = (int16_t)(int8_t)rd8(m, a4);
            r->d[0] = set_word(r->d[0], (uint16_t)d0w);
            push_word(m, r, 0u);
            push_word(m, r, rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)d7w * 2)));
            push_word(m, r, d7w);
            push_word(m, r, 0u);
            push_word(m, r, 0x0050u);
            push_word(m, r, rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)d7w * 2)));
            push_long(m, r, rd32(m, r->a[2] + (uint32_t)((int32_t)d0w * 4)));
            push_long(m, r, 0x0009D25Cu);
            if ((rc = Pb_08A5E2(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 16u;
        }
next_iter:
        d7w = (uint16_t)(d7w + 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= 2) {
            break;
        }
    }

done:
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x09D29E (not counted): draw 4-part banner row using D1/D2/D3 highlight. */
static int sub_09D29E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d7w;
    int rc;

    if (rd8(m, a5 + 0x3104u) != 0u || rd8(m, a5 + 0x30FEu) != 0u) {
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = (rd16(m, 0x001FFFFEu) == 1u) ? 0x0009D304u : 0x0009D314u;
    d0w = 0x005Bu;
    d7w = 0u;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = 0u;

    for (;;) {
        uint16_t d4w = (uint16_t)r->d[1];
        if (d7w == (uint16_t)r->d[3]) {
            d4w = (uint16_t)r->d[2];
        }
        r->d[4] = set_word(r->d[4], d4w);
        push_word(m, r, 0x0001u);
        push_word(m, r, d4w);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, d0w);
        push_word(m, r, 0x0060u);
        push_long(m, r, rd32(m, r->a[0]));
        r->a[0] += 4u;
        push_long(m, r, 0x0009D2F2u);
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;
        d0w = (uint16_t)(d0w + 0x0018u);
        d7w = (uint16_t)(d7w + 1u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= 4) {
            break;
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Pb_09D11C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, cnt;
    int rc;

    /* Dead-code entry behind cmpi.w #$1, $1ffffe.l (ROM 0x1FFFFE is 0x0003). */
    switch (r->pc) {
    case 0x0009D14Eu: goto L_09D14E;
    default: break;
    }

    r->d[1] = 3u;                                   /* 0x09D11C moveq #$3, d1 */
    push_long(m, r, 0x0009D122u);                   /* 0x09D11E bsr.w $9d20c */
    if ((rc = sub_09D20C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009D126u);                   /* 0x09D122 bsr.w $9d324 */
    if ((rc = Pb_09D324(m, r)) < 0) {
        return rc;
    }
    r->d[1] = set_word(r->d[1], 0x01A4u);           /* 0x09D126 move.w #$1a4, d1 */
    r->d[2] = set_word(r->d[2], 0x01A2u);           /* 0x09D12A move.w #$1a2, d2 */
    r->d[3] = set_word(r->d[3], 1u);                /* 0x09D12E move.w #$1, d3 */
    push_long(m, r, 0x0009D136u);                   /* 0x09D132 bsr.w $9d29e */
    if ((rc = sub_09D29E(m, r)) < 0) {
        return rc;
    }

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09D136..0x09D13A tst.b $3104(a5) ; bne.b $9d17a */
        goto L_09D17A;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09D13C..0x09D140 tst.b $30fe(a5) ; bne.b $9d17a */
        goto L_09D17A;
    }

    r->d[0] = 0u;                                   /* 0x09D142 moveq #$0, d0 */
    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x09D144..0x09D14C cmpi.w #$1, $1ffffe.l ; bne.b $9d150 */
L_09D14E:
        r->d[0] = 3u;                               /* 0x09D14E moveq #$3, d0 */
    }
    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0057u);  /* 0x09D150 addi.w #$57, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, 2u);                            /* 0x09D154 move.w #$2, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09D158 move.w #$1a2, -(a7) */
    push_word(m, r, 0u);                            /* 0x09D15C move.w #$0, -(a7) */
    push_word(m, r, 0u);                            /* 0x09D160 move.w #$0, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x09D164 move.w #$68, -(a7) */
    push_word(m, r, d0w);                           /* 0x09D168 move.w d0, -(a7) */
    push_long(m, r, 0x0001226Cu);                   /* 0x09D16A move.l #$1226c, -(a7) */
    push_long(m, r, 0x0009D176u);                   /* 0x09D170 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09D176 lea.l $10(a7), a7 */

L_09D17A:
    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u); /* 0x09D17A subq.w #$1, $28(a4) */
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09D17E bpl.b $9d114 */
        wr32(m, r->a[6], 0x0009D11Cu);              /* 0x09D114 move.l #$9d11c, (a6) (in 09D0DC, not counted) */
        goto done;                                  /* 0x09D11A rts */
    }

    wr16(m, a5 - 0x03F6u, 1u);                      /* 0x09D180 move.w #$1, -$3f6(a5) */
    wr32(m, r->a[6], 0x0009D18Eu);                  /* 0x09D186 move.l #$9d18e, (a6) */

done:
    r->pc = rd32(m, r->a[7]);                       /* 0x09D18C rts */
    r->a[7] += 4u;
    return 0;
}

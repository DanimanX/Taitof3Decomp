/* ROM 0x0ACBA2: animate and draw the queued next-bubble preview sprite at A0+0x11. */
#include "pb_auto.h"

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    push_long(m, r, r->d[3]);
    r->d[3] &= 0xFFFFFF00u;
    push_long(m, r, 0x000ADFEAu);

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;

    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    d2w = rd16(m, a1);
    a1 += 2u;
    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);
    if (d0b == 0u) {
        r->d[2] = set_word(r->d[2], 0xFFFFu);
    } else {
        d1b = rd8(m, a1++);
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u);
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0ACBA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint8_t next;
    uint16_t d0w;

    switch (entry_pc) {
    case 0x000ACD02u:
        d0w = (uint16_t)r->d[0];
        goto L_0ACD02;
    default:
        break;
    }

    next = rd8(m, a0 + 0x11u);
    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0ACBA2..0x0ACBAA */
        if (next == 0u || next == 0xFFu) {              /* 0x0ACCB2..0x0ACCC2 */
            r->a[7] += 4u;                              /* 0x0AC9C6 rts */
            return 0;
        }
        push_long(m, r, 0x000ACCCAu);                   /* 0x0ACCC6 bsr.w $ac604 */
        if (Pb_0AC604(m, r) < 0)
            return -1;
        if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0ACCCA..0x0ACCD2 */
            uint8_t sv2 = rd8(m, a0 + 2u);              /* 0x0ACCD4 move.b $2(a0),d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv2;
            push_long(m, r, r->d[0]);                   /* 0x0ACCD8 movem.l d0,-(a7) */
            wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));        /* 0x0ACCDC move.b $11(a0),$2(a0) */
            push_long(m, r, 0x000ACCE6u);               /* 0x0ACCE2 bsr.w $ac320 */
            if (Pb_0AC320(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);                 /* 0x0ACCE6 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            wr8(m, a0 + 2u, (uint8_t)r->d[0]);          /* 0x0ACCEA move.b d0,$2(a0) */
        }
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0ACCEE..0x0ACCF6 */
            d0w = 0x0060u;                              /* 0x0ACCF8..0x0ACCFC */
        } else {
            d0w = 0x0020u;                              /* 0x0ACCFE */
        }
L_0ACD02:
        /* Note: 0x0ACD0C is unreachable in normal play since 0x0ACBA2 branches here only when 41F76E == 2; tested via mid-routine injection. */
        if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0ACD02..0x0ACD0A */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0ACD0C */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00BEu);           /* 0x0ACD10 */
        push_long(m, r, 0x000AC9C6u);                   /* 0x0ACD14->0x0AC9C0 jsr $adfe2 */
        if (sub_0ADFE2(m, r) < 0)
            return -1;
        if (entry_pc == 0x000ACD02u) {
            r->pc = 0x000AC9C6u;
            return 0;
        }
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    if (next == 0u || next == 0xFFu) {                  /* 0x0ACBAE..0x0ACBBE */
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    r->d[2] = (uint32_t)next;                           /* 0x0ACBC2..0x0ACBC4 */
    if (next < 9u) {                                    /* 0x0ACBC8..0x0ACBCC */
        if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0ACBE4..0x0ACBEC */
            uint8_t sv6, sv7;
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)next + 0x008Fu); /* 0x0ACBEE */
            r->a[7] -= 8u;                              /* 0x0ACBF2 movem.l d0-d1,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            sv6 = rd8(m, a0 + 6u);                      /* 0x0ACBF6 move.b $6(a0),d0 */
            sv7 = rd8(m, a0 + 7u);                      /* 0x0ACBFA move.b $7(a0),d1 */
            wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));        /* 0x0ACBFE move.b $12(a0),$6(a0) */
            wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));        /* 0x0ACC04 move.b $13(a0),$7(a0) */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv6;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | sv7;
            push_long(m, r, 0x000ACC10u);               /* 0x0ACC0A jsr $ae0e8 */
            sub_0AE0E8(m, r);
            wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));        /* 0x0ACC10 move.b $6(a0),$12(a0) */
            wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));        /* 0x0ACC16 move.b $7(a0),$13(a0) */
            wr8(m, a0 + 6u, sv6);                       /* 0x0ACC1C move.b d0,$6(a0) */
            wr8(m, a0 + 7u, sv7);                       /* 0x0ACC20 move.b d1,$7(a0) */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0ACC24 movem.l (a7)+,d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            goto L_0ACC64;                              /* 0x0ACC28 bra.b $acc64 */
        }
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)next - 1u); /* 0x0ACC2A */
    } else if (next >= 0x25u) {                         /* 0x0ACBCE..0x0ACBD2 */
        r->d[2] = (uint32_t)(uint8_t)((uint8_t)(next - 0x25u) + 0xD8u); /* 0x0ACBD4..0x0ACBDC */
    } else {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)next - 0x0018u); /* 0x0ACBDE..0x0ACBE2 */
    }

    {
        uint8_t sv6, sv7;
        r->a[7] -= 8u;                                  /* 0x0ACC2E movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        sv6 = rd8(m, a0 + 6u);                          /* 0x0ACC32 move.b $6(a0),d0 */
        sv7 = rd8(m, a0 + 7u);                          /* 0x0ACC36 move.b $7(a0),d1 */
        wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));            /* 0x0ACC3A move.b $12(a0),$6(a0) */
        wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));            /* 0x0ACC40 move.b $13(a0),$7(a0) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv6;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | sv7;
        push_long(m, r, 0x000ACC4Cu);                   /* 0x0ACC46 jsr $ae0e8 */
        sub_0AE0E8(m, r);
        wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));            /* 0x0ACC4C move.b $6(a0),$12(a0) */
        wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));            /* 0x0ACC52 move.b $7(a0),$13(a0) */
        wr8(m, a0 + 6u, sv6);                           /* 0x0ACC58 move.b d0,$6(a0) */
        wr8(m, a0 + 7u, sv7);                           /* 0x0ACC5C move.b d1,$7(a0) */
        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACC60 movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }

L_0ACC64:
    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {          /* 0x0ACC64..0x0ACC6C */
        uint8_t sv2 = rd8(m, a0 + 2u);                  /* 0x0ACC6E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv2;
        push_long(m, r, r->d[0]);                       /* 0x0ACC72 movem.l d0,-(a7) */
        wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));            /* 0x0ACC76 */
        push_long(m, r, 0x000ACC80u);                   /* 0x0ACC7C bsr.w $ac320 */
        if (Pb_0AC320(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                     /* 0x0ACC80 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        wr8(m, a0 + 2u, (uint8_t)r->d[0]);              /* 0x0ACC84 */
    }

    d0w = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0020u : 0x0060u; /* 0x0ACC88..0x0ACC98 */
    if (rd16(m, 0x0041F76Eu) == 1u)                     /* 0x0ACC9C..0x0ACCA4 */
        d0w = (uint16_t)(d0w + 0x0048u);                /* 0x0ACCA6 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00BEu);               /* 0x0ACCAA */
    push_long(m, r, 0x000AC9C6u);                       /* 0x0ACCAE->0x0AC9C0 jsr $adfe2 */
    if (sub_0ADFE2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0AC9C6 rts */
    return 0;
}

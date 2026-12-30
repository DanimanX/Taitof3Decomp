/* ROM 0x0ACBA2: animate and draw the queued next-bubble preview sprite at A0+0x11. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AC320: select warning/hurry-up sprite palette/ID in D2.w from bubble type A0+0x02 and game mode. */
static int sub_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t type = rd8(m, r->a[0] + 2u);
    uint16_t d2;

    if (type >= 9u) {
        if (type == 0x21u) d2 = 0x019Bu;
        else if (type == 0x24u) d2 = 0x019Au;
        else if (type == 0x23u) d2 = 0x019Cu;
        else if (type == 0x22u) d2 = 0x019Bu;
        else d2 = 0x0190u;
    } else {
        if (rd16(m, 0x0041F76Cu) == 1u) {
            d2 = (rd16(m, 0x0041F76Eu) == 2u) ? 0x0176u : 0x0116u;
        } else {
            d2 = 0x0115u;
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;
    return 0;
}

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

/* partial 0x0AC604: animate next-bubble preview A0+0x11 in mode 2 using character pose tables. */
static int sub_0AC604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t next = rd8(m, a0 + 0x11u);                  /* 0x0AC604..0x0AC606 */
    uint16_t d0w, d2w, d4w;
    uint32_t a2;
    uint8_t sv6, sv7;

    if (next >= 9u) {                                   /* 0x0AC60A..0x0AC60E */
        if (next >= 0x25u) {                            /* 0x0AC6D2..0x0AC6D6 */
            d2w = (uint8_t)((uint8_t)(next - 0x25u) + 0xD8u);
        } else {
            d2w = (uint16_t)((uint16_t)next - 0x0018u);
        }
        r->d[2] = (uint32_t)d2w;
        r->a[7] -= 8u;                                  /* 0x0AC6E6 movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        sv6 = rd8(m, a0 + 6u);
        sv7 = rd8(m, a0 + 7u);
        wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
        wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv6;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | sv7;
        push_long(m, r, 0x000AC704u);                   /* 0x0AC6FE jsr $ae0e8 */
        sub_0AE0E8(m, r);
        wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
        wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
        wr8(m, a0 + 6u, sv6);
        wr8(m, a0 + 7u, sv7);
        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC718 movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;                                  /* 0x0AC71C rts */
        return 0;
    }

    a2 = 0x000AC720u;                                   /* 0x0AC612 */
    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0AC618..0x0AC620 */
        d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u);
    } else if (rd16(m, 0x0041F76Cu) == 1u) {
        d0w = 0u;
    } else {
        d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u);
    }
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0AC650 */
    d2w = (uint16_t)(((uint16_t)next - 1u) << 3);       /* 0x0AC654..0x0AC658 */
    a2 += (uint32_t)(int32_t)(int16_t)d2w;              /* 0x0AC65A */
    r->d[0] = set_word(r->d[0], d0w);

    if ((rd8(m, a0 + 0xDFu) & 0x08u) != 0u) {           /* 0x0AC65C..0x0AC662 */
        wr8(m, a0 + 0xDFu, (uint8_t)(rd8(m, a0 + 0xDFu) & ~0x08u)); /* 0x0AC664 */
        push_long(m, r, 0x000AC670u);                   /* 0x0AC66A jsr $f1e */
        sub_000F1E(m, r);
        d4w = (uint16_t)(r->d[0] & 3u);
        if (d4w == 3u)
            d4w = 2u;
        wr8(m, a0 + 0xDCu, (uint8_t)d4w);               /* 0x0AC680 */
    }
    d4w = rd8(m, a0 + 0xDCu);                           /* 0x0AC684..0x0AC686 */
    d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d4w * 2)); /* 0x0AC68A */
    r->d[4] = (uint32_t)d4w;
    r->d[2] = (uint32_t)d2w;
    push_long(m, r, a2);                                /* 0x0AC68E movem.l a2,-(a7) */
    r->a[7] -= 8u;                                      /* 0x0AC692 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    sv6 = rd8(m, a0 + 6u);
    sv7 = rd8(m, a0 + 7u);
    wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | sv7;
    push_long(m, r, 0x000AC6B0u);                       /* 0x0AC6AA jsr $ae0e8 */
    sub_0AE0E8(m, r);
    wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, sv6);
    wr8(m, a0 + 7u, sv7);
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AC6C4 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    a2 = rd32(m, r->a[7]);                              /* 0x0AC6C8 movem.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));     /* 0x0AC6CC move.w $6(a2),d2 */
    r->a[7] += 4u;                                      /* 0x0AC71C rts */
    return 0;
}

int Pb_0ACBA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t next = rd8(m, a0 + 0x11u);
    uint16_t d0w;

    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0ACBA2..0x0ACBAA */
        if (next == 0u || next == 0xFFu) {              /* 0x0ACCB2..0x0ACCC2 */
            r->a[7] += 4u;                              /* 0x0AC9C6 rts */
            return 0;
        }
        push_long(m, r, 0x000ACCCAu);                   /* 0x0ACCC6 bsr.w $ac604 */
        sub_0AC604(m, r);
        if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0ACCCA..0x0ACCD2 */
            uint8_t sv2 = rd8(m, a0 + 2u);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv2;
            push_long(m, r, r->d[0]);                   /* 0x0ACCD8 movem.l d0,-(a7) */
            wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));        /* 0x0ACCDC */
            push_long(m, r, 0x000ACCE6u);               /* 0x0ACCE2 bsr.w $ac320 */
            sub_0AC320(m, r);
            r->d[0] = rd32(m, r->a[7]);                 /* 0x0ACCE6 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            wr8(m, a0 + 2u, (uint8_t)r->d[0]);          /* 0x0ACCEA */
        }
        d0w = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0020u : 0x0060u; /* 0x0ACCEE..0x0ACCFE */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0ACD02..0x0ACD0A */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0ACD0C */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00BEu);           /* 0x0ACD10 */
        push_long(m, r, 0x000AC9C6u);                   /* 0x0ACD14->0x0AC9C0 jsr $adfe2 */
        if (sub_0ADFE2(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    if (next == 0u || next == 0xFFu) {                  /* 0x0ACBAE..0x0ACBBE */
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    {
        uint32_t ret_ae0e8 = 0x000ACC4Cu;
        uint8_t sv6, sv7;

        if (next < 9u) {                                /* 0x0ACBC2..0x0ACBCC */
            if (rd16(m, 0x0041F76Cu) == 1u) {           /* 0x0ACBE4..0x0ACBEC */
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)next + 0x008Fu); /* 0x0ACBEE */
                ret_ae0e8 = 0x000ACC10u;                /* 0x0ACC0A */
            } else {
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)next - 1u); /* 0x0ACC2A */
            }
        } else if (next >= 0x25u) {                     /* 0x0ACBCE..0x0ACBD2 */
            r->d[2] = (uint32_t)(uint8_t)((uint8_t)(next - 0x25u) + 0xD8u);
        } else {
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)next - 0x0018u);
        }

        r->a[7] -= 8u;                                  /* 0x0ACBF2 / 0x0ACC2E movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        sv6 = rd8(m, a0 + 6u);
        sv7 = rd8(m, a0 + 7u);
        wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
        wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv6;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | sv7;
        push_long(m, r, ret_ae0e8);                     /* 0x0ACC0A / 0x0ACC46 jsr $ae0e8 */
        sub_0AE0E8(m, r);
        wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
        wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
        wr8(m, a0 + 6u, sv6);
        wr8(m, a0 + 7u, sv7);
        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACC24 / 0x0ACC60 movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }

    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {          /* 0x0ACC64..0x0ACC6C */
        uint8_t sv2 = rd8(m, a0 + 2u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv2;
        push_long(m, r, r->d[0]);                       /* 0x0ACC72 movem.l d0,-(a7) */
        wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));            /* 0x0ACC76 */
        push_long(m, r, 0x000ACC80u);                   /* 0x0ACC7C bsr.w $ac320 */
        sub_0AC320(m, r);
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

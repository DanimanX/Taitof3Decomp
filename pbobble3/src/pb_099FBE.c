/* ROM 0x099FBE: draw portrait sprites via 099E0E, abort on A5+0x30E2, wait for bit 6 of A5-0x3EE, then fade in character palettes via 099E86 and advance to 09A006. */
#include "pb_auto.h"

/* Local helper for 0x099E0E (not counted here). */
static int sub_099E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);
    uint16_t d0w = rd16(m, a4 + 0x20u);

    a0 = rd32(m, a0 + 4u);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        uint32_t d1 = rd32(m, r->a[0]);
        uint16_t d2w, d3w, d4w, d5w;

        r->a[0] += 4u;
        r->d[1] = d1;
        if (d1 == 0u) {
            break;
        }

        d2w = rd16(m, r->a[0]);
        d3w = rd16(m, r->a[0] + 2u);
        d4w = rd16(m, r->a[0] + 4u);
        d5w = rd16(m, r->a[0] + 6u);
        r->a[0] += 8u;

        d5w ^= (uint16_t)r->d[0];
        if (d5w != 0u) {
            uint8_t d6b = (uint8_t)(1u + rd8(m, d1 + 1u));
            uint16_t d6w = (uint16_t)((uint16_t)d6b << 4);
            r->a[1] = d1;
            r->d[6] = set_word((r->d[6] & 0xFFFFFF00u) | d6b, d6w);
            d2w = (uint16_t)(d2w + d6w);
            d2w = (uint16_t)(-(int16_t)d2w);
            d2w = (uint16_t)(d2w + 0x00A0u);
        }

        d2w = (uint16_t)(d2w + rd16(m, a4 + 0x08u));
        d3w = (uint16_t)(d3w + rd16(m, a4 + 0x0Cu));
        d4w = (uint16_t)(d4w + rd16(m, a4 + 0x22u));

        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);

        push_word(m, r, d5w);
        push_word(m, r, d4w);
        push_word(m, r, d3w);
        push_word(m, r, d2w);
        push_word(m, r, 0x0000u);
        push_long(m, r, d1);
        push_long(m, r, 0x00099E5Eu);
        if (Pb_002A70(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x0Eu;
    }

    r->a[7] += 4u;
    return 0;
}

/* Local helper for 0x099E86 (not counted here). */
static int sub_099E86(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = rd16(m, r->a[4] + 0x22u);
    int rc;

    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        uint32_t d2 = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[2] = d2;
        if (d2 == 0u) {
            break;
        }
        push_long(m, r, r->d[0]);
        push_word(m, r, 0x0010u);
        push_word(m, r, (uint16_t)r->d[0]);
        push_word(m, r, d1w);
        push_long(m, r, d2);
        push_long(m, r, 0x00099EA2u);
        push_long(m, r, r->a[6]);
        r->a[6] = r->a[7];
        if ((rc = Pb_002FF8(m, r)) < 0) return rc;
        r->a[7] += 10u;
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        d1w = (uint16_t)(d1w + 1u);
        r->d[1] = set_word(r->d[1], d1w);
    }
    r->a[7] += 4u;
    return 0;
}

int Pb_099FBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0, a0;
    uint16_t d0w, d1w;
    int rc;

    push_long(m, r, 0x00099FC2u);                   /* 0x099FBE bsr.w $99e0e */
    if ((rc = sub_099E0E(m, r)) < 0) return rc;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099FC2..0x099FC6 tst.b $30e2(a5) ; bne.w $9a018 */
        if (rd16(m, a4 + 0x28u) != 0u) {
            wr16(m, a4 + 0x08u, 0x00A0u);
        } else {
            wr16(m, a4 + 0x08u, 0u);
        }

        push_long(m, r, 0x0009A030u);
        if ((rc = Pb_002EE4(m, r)) < 0) return rc;

        a0 = 0x0009A462u;
        d0w = rd16(m, a4 + 0x28u);
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
        d0w = rd16(m, a4 + 0x2Au);
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);

        push_long(m, r, 0x0009A048u);
        if ((rc = Pb_099E66(m, r)) < 0) return rc;

        wr16(m, a4 + 0x24u, 0u);
        wr16(m, a4 + 0x26u, 1u);

        d0w = rd16(m, a4 + 0x28u);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a5 + 0x30DEu)) {
            d1w = (uint16_t)(7u + rd16(m, a4 + 0x28u));
            r->d[1] = set_word(r->d[1], d1w);
            push_long(m, r, r->d[0]);
            d0 = rd32(m, a5 - 0x03EEu) | (1u << (d1w & 31u));
            wr32(m, a5 - 0x03EEu, d0);
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            wr32(m, a6, 0x0009A0E2u);
            r->a[7] += 4u;
            return 0;
        }

        a0 = 0x0009A53Au;
        d0w = (uint16_t)(((rd16(m, a4 + 0x2Au) << 1) + rd16(m, a4 + 0x28u)) << 1);
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w));
        push_long(m, r, 0x0009A078u);
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;

        a0 = 0x0009A55Au;
        d0w = rd16(m, a4 + 0x2Au);
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a5 + 0x30E0u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2));
        wr16(m, a4 + 0x2Cu, rd16(m, a5 + 0x30E0u));
        wr32(m, a6, 0x0009A098u);
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->d[0]);                       /* 0x099FCA movem.l d0, -(a7) */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x099FCE move.l -$3ee(a5), d0 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099FD6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if ((d0 & 0x40u) == 0u) {                       /* 0x099FD2, 0x099FDA btst.b #$6, d0 ; beq.b $99fb6 */
        wr32(m, a6, 0x00099FBEu);
        r->a[7] += 4u;
        return 0;
    }

    a0 = 0x0009A462u;                               /* 0x099FDC lea.l $9a462(pc), a0 */
    d0w = rd16(m, a4 + 0x28u);                      /* 0x099FE0 move.w $28(a4), d0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x099FE4 movea.l (a0, d0.w * 4), a0 */
    d0w = rd16(m, a4 + 0x2Au);                      /* 0x099FE8 move.w $2a(a4), d0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x099FEC movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0x0005u);           /* 0x099FF0 move.w #$5, d0 */
    push_long(m, r, 0x00099FF8u);                   /* 0x099FF4 bsr.w $99e86 */
    if ((rc = sub_099E86(m, r)) < 0) return rc;

    wr16(m, a4 + 0x2Cu, 0x001Fu);                   /* 0x099FF8 move.w #$1f, $2c(a4) */
    wr32(m, a6, 0x0009A006u);                       /* 0x099FFE move.l #$9a006, (a6) */
    r->a[7] += 4u;                                  /* 0x09A004 rts */
    return 0;
}

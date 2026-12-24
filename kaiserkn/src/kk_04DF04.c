/* ROM 0x04DF04: initialize stage object handler to 0x04DF16 via Kk_04DAC6 and step/draw at 0x04DF4A when A5+0x13A5 bit 0 is clear. */
#include "kk_auto.h"

/* ROM 0x04DC16: compute camera-relative screen (D2, D3) from object (A6+0, A6+2) with scroll layer or parallax. */
static int helper_04DC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1w, d2w, d3w;
    uint8_t idx;
    int32_t prod;

    r->d[1] &= 0xFFFF0000u;                                        /* 0x04DC16 clr.w d1 */
    idx = rd8(m, a6 + 5u);                                         /* 0x04DC18 move.b $5(a6), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6));           /* add.w (a6), d2 */
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a6 + 2u));      /* add.w $2(a6), d3 */

    if ((idx & 0x80u) != 0u) {                                     /* 0x04DC1C bpl.b $4dc58 */
        uint8_t layer = rd8(m, a6 + 4u);                           /* 0x04DC1E move.b $4(a6), d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | layer;
        switch (layer) {                                           /* 0x04DC22 jmp ([$5dc06, pc, d1.w * 4]) */
        case 0u:
        case 2u:
            /* 0x04DC28 (not run in this copy, not counted here: validated in another file) */
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));
            break;
        case 1u:
            /* 0x04DC38 (not run in this copy, not counted here: validated in another file) */
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7ED4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EDCu));
            break;
        case 3u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EB4u));         /* 0x04DC4E sub.w -$7eb4(a5), d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EBCu));         /* 0x04DC52 sub.w -$7ebc(a5), d3 */
            break;
        default:
            return -1;
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                                             /* 0x04DC56 rts */
        return 0;
    }

    /* 0x04DC58 (not run in this copy, not counted here: validated in another file) */
    d2w = (uint16_t)(d2w - 0x00A0u);
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2);
    prod <<= 4;
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04DBA4: transform stage object coords, check horizontal visibility, and draw frame via Kk_003E3C. */
static int helper_04DBA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w, d2w, d5w;
    uint32_t a0;
    int8_t w8;
    int rc;

    push_long(m, r, 0x0004DBA8u);                                  /* 0x04DBA4 jsr $4dc16(pc) */
    rc = helper_04DC16(m, r);
    if (rc < 0) {
        return rc;
    }

    d1w = rd16(m, a2 + 4u);                                        /* 0x04DBA8 move.w $4(a2), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE moveq #0, d0 ; move.b (a6, d1.w), d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6), d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0, -(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l, a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0, d0.w*8), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0, d0.w*8]), d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8, d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 lsl.w #4, d0 ; add.w d1, d0 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA cmp.w d0, d2 ; ble */
            /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 cmp.w d1, d2 ; bge */
            /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DBE6 move.w (a7)+, d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    /* 0x04DBEC (not run in this copy, not counted here: validated in another file) */
    if ((int16_t)d2w <= (int16_t)d1w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d2w >= (int16_t)d0w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    return Kk_003E3C(m, r);
}

/* 0x001FFA (not run in this copy, not counted here: validated in another file) */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);

    d0w ^= 0x9630u;
    d0w = (uint16_t)(d0w - 0x6553u);
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);
    r->a[7] += 4u;
}

/* 0x04DB6C (not run in this copy, not counted here: validated in another file) */
static void helper_04DB6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t prod;
    uint16_t d0w, d1w;

    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    push_long(m, r, 0x0004DB74u);
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = rd16(m, a4 + 4u);
    prod = (uint32_t)d0w * (uint32_t)d1w;
    prod = (prod >> 16) | (prod << 16);
    d1w = rd16(m, a4 + 6u);
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);
    r->d[0] = set_word(prod, d0w);
    wr16(m, a1 + 2u, d0w);

    push_long(m, r, 0x0004DB8Au);
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = (uint16_t)rd8(m, a4 + 8u);
    prod = (uint32_t)d0w * (uint32_t)d1w;
    prod = (prod >> 16) | (prod << 16);
    d1w = (uint16_t)rd8(m, a4 + 9u);
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);
    wr8(m, a1 + 5u, (uint8_t)d0w);

    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
}

/* ROM 0x04DB2C: step randomized animation frame timer at A2+4 (and advance/loop cursor). */
static void helper_04DB2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DB2C lea.l $4(a2), a1 */
    uint32_t a6 = r->a[6];
    uint16_t w, d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    w = rd16(m, a1 + 2u);                                          /* 0x04DB30 tst.w $2(a1) */
    if (w != 0u) {                                                 /* 0x04DB34 bne.b $4db64 */
        wr16(m, a1 + 2u, (uint16_t)(w - 1u));                      /* 0x04DB64 subq.w #1, $2(a1) */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x04DB68 moveq #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x04DB6A rts */
        return;
    }
    /* 0x04DB36 (not run in this copy, not counted here: validated in another file) */
    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);
    wr8(m, a1 + 4u, b);
    if (b != 0u) {
        r->a[7] += 4u;
        return;
    }
    d0w = rd16(m, a1);
    d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    if ((d1w & 0x8000u) != 0u) {
        d1w = (uint16_t)(d1w + d1w);
        d0w = (uint16_t)(d0w + d1w);
        d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
        b = (uint8_t)(rd8(m, a1 + 5u) - 1u);
        wr8(m, a1 + 5u, b);
        if ((int8_t)b < 0) {
            /* No capture tells this from the version without it: same instructions as in kk_04DF3E.c, where one does (gap_04DF3E_gn) */
            r->d[0] = set_word(r->d[0], d0w);                      /* 0x04DB46 add.w d1, d0: 0x04DB6C saves D0-D1 */
            r->d[1] = set_word(r->d[1], d1w);                      /* 0x04DB48 move.w $2(a6, d0.w), d1 */
            push_long(m, r, 0x0004DB56u);
            helper_04DB6C(m, r);
        }
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));
    d0w = (uint16_t)(d0w + 2u);
    wr16(m, a1, d0w);
    r->d[0] = 0u;
    r->a[7] += 4u;
}

int Kk_04DF04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    wr32(m, a2 - 0x0Cu, 0x0004DF16u);                              /* 0x04DF04 move.l #$4df16, -$c(a2) */
    r->a[0] += 6u;                                                 /* 0x04DF0C lea.l $6(a0), a0 */

    push_long(m, r, 0x0004DF14u);                                  /* 0x04DF10 jsr $4dac6(pc) */
    if (Kk_04DAC6(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a5 + 0x13A5u) & 1u) != 0u) {                       /* 0x04DF14..0x04DF28 bra $4df22 ; btst #0,$13a5(a5) ; beq $4df4a */
        /* 0x04DF2A */
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    r->d[2] = 0u;                                                  /* 0x04DF4A moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DF4C moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DF4E..0x04DF50 moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DF54 move.w $a(a6), d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DF58..0x04DF5E btst.b #0, $13a9(a5) ; bne */
        push_long(m, r, 0x0004DF66u);                              /* 0x04DF62 jsr $4db2c(pc) */
        helper_04DB2C(m, r);
    }
    return helper_04DBA4(m, r);                                    /* 0x04DF66 bra.w $4dba4 */
}

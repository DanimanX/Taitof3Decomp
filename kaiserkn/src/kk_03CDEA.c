/* ROM 0x03CDEA: compute randomized attack damage from move data (A0) and defender state/defense (A2), subtract from defender HP A2+0x60, and return D0.w = 0 (alive) or 0xFFFF (KO). */
#include "kk_auto.h"

/* ROM 0x001FFA: advance secondary RNG word at A5-0x1E40 and return it in D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

/* 0x04F388 (no capture reaches it yet, not counted) */
static int sKk_04F388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x5E9Eu) == 0u) {
        wr8(m, a5 + 0x5F08u, 0xFFu);
    }
    if (rd8(m, a5 + 0x5E9Eu) >= 2u) {
        push_long(m, r, 0x00050556u);
        push_word(m, r, 0x0059u);
        push_long(m, r, 0x0004F3A8u);
        push_word(m, r, rd16(m, r->a[7] + 4u));
        push_long(m, r, 0x00000CDAu);
        Kk_000B56(m, r);
        r->a[7] += 2u;
        Kk_000CDC(m, r);
        r->a[7] += 6u;
    }
    push_long(m, r, 0x0004F460u);
    push_word(m, r, 0x0058u);
    push_long(m, r, 0x0004F3B8u);
    Kk_000CDC(m, r);
    r->a[7] += 6u;

    push_word(m, r, 0x005Du);
    push_long(m, r, 0x0004F3C2u);
    push_word(m, r, rd16(m, r->a[7] + 4u));
    push_long(m, r, 0x00000CDAu);
    Kk_000B56(m, r);
    r->a[7] += 2u;
    Kk_000CDC(m, r);
    r->a[7] += 2u;

    wr16(m, a5 + 0x13A8u, 0x0032u);
    wr8(m, a5 + 0x5E9Fu, (uint8_t)(rd8(m, a5 + 0x5E9Fu) + 1u));
    wr8(m, a5 + 0x5E9Eu, (uint8_t)(rd8(m, a5 + 0x5E9Eu) + 1u));
    r->a[7] += 4u;
    return 0;
}

int Kk_03CDEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d0w, d1w, hp;
    uint32_t sum;

    push_word(m, r, 0u);                                           /* 0x03CDEA clr.w -(a7) */
    if ((rd8(m, a0 + 0x12u) & 0x80u) != 0u) {                      /* 0x03CDEC..0x03CDF2 btst.b #7,$12(a0) ; bne.b $3cdde */
        /* 0x03CDDE..0x03CDE8 (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x90u, rd16(m, a2 + 0x8Eu));
        r->d[0] = 0u;
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    d1w = (uint16_t)rd8(m, a0 + 0x15u);                            /* 0x03CDF4..0x03CDF6 clr.w d1 ; move.b $15(a0),d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x03CDFA add.w d1,d1 */
    r->d[1] = set_word(d1, d1w);

    push_long(m, r, 0x0003CE00u);                                  /* 0x03CDFC jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0 = r->d[0];
    d1 = r->d[1];

    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);  /* 0x03CE00 muls.w d1,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CE02 swap d0 */
    d1w = (uint16_t)rd8(m, a0 + 0x14u);                            /* 0x03CE04..0x03CE06 clr.w d1 ; move.b $14(a0),d1 */
    d1 = set_word(d1, d1w);
    d0w = (uint16_t)((uint16_t)d0 + d1w);                          /* 0x03CE0A add.w d1,d0 */
    d0w = (uint16_t)(d0w << 4);                                    /* 0x03CE0C lsl.w #4,d0 */
    d0 = set_word(d0, d0w);
    if (d0w == 0u) {                                               /* 0x03CE0E beq.b $3cdde */
        /* 0x03CDDE..0x03CDE8 (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x90u, rd16(m, a2 + 0x8Eu));
        r->d[0] = 0u;
        r->d[1] = d1;
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    if ((rd16(m, a0 + 0x10u) & 0x8000u) != 0u) {                   /* 0x03CE10..0x03CE14 tst.w $10(a0) ; bpl.b $3ce2e */
        /* 0x03CE16..0x03CE28 (no capture reaches it yet, not counted) */
        if (rd16(m, a1 + 0xECu) >= 0x00C8u) {
            d1w = (uint16_t)(d0w >> 1);
            d1 = set_word(d1, d1w);
            d0w = (uint16_t)(d0w + d1w);
            d0 = set_word(d0, d0w);
            wr16(m, a1 + 0xECu, 0u);
            r->d[0] = d0;
            r->d[1] = d1;
            push_long(m, r, 0x0003CE2Eu);
            sKk_04F388(m, r);
            d0 = r->d[0];
            d1 = r->d[1];
            d0w = (uint16_t)d0;
        }
    }

    if ((rd8(m, a2) & 0x20u) != 0u) {                              /* 0x03CE2E..0x03CE34 btst.b #5,(a2) ; beq.b $3ce40 */
        /* 0x03CE36..0x03CE3E (no capture reaches it yet, not counted) */
        uint32_t q = (uint32_t)d0w / 5u;
        uint32_t rem = (uint32_t)d0w % 5u;
        d1 = (rem << 16) | (uint16_t)q;
        d0w = (uint16_t)(d0w + (uint16_t)d1);
        d0 = set_word(d0, d0w);
    }

    if ((rd8(m, a0 + 0x12u) & 0x20u) == 0u && (rd8(m, a2 + 1u) & 0x04u) != 0u) { /* 0x03CE40..0x03CE4E */
        /* 0x03CE50..0x03CE5A (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(rd16(m, a2 + 0x90u) >> 2);
        d1 = set_word(d1, d1w);
        wr16(m, a2 + 0x90u, (uint16_t)(rd16(m, a2 + 0x90u) - d1w));
    } else {
        wr16(m, a2 + 0x90u, rd16(m, a2 + 0x8Eu));                  /* 0x03CE5C move.w $8e(a2),$90(a2) */
    }

    d1w = (uint16_t)~rd16(m, a2 + 0x92u);                          /* 0x03CE62..0x03CE66 move.w $92(a2),d1 ; not.w d1 */
    d1 = (uint32_t)d1w * (uint32_t)rd16(m, a2 + 0x60u);            /* 0x03CE68 mulu.w $60(a2),d1 */
    if (d1 / 100u <= 0xFFFFu) {                                    /* 0x03CE6C divu.w #$64,d1 */
        d1 = ((d1 % 100u) << 16) | (uint16_t)(d1 / 100u);
    }
    sum = (uint32_t)(uint16_t)d1 + (uint32_t)rd16(m, a2 + 0x92u);  /* 0x03CE70 add.w $92(a2),d1 */
    d1 = set_word(d1, (uint16_t)sum);
    if (sum <= 0xFFFFu) {                                          /* 0x03CE74 bcs.b $3ce80 */
        d1 = (uint32_t)(uint16_t)d1 * (uint32_t)rd16(m, a2 + 0x90u); /* 0x03CE76 mulu.w $90(a2),d1 */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03CE7A swap d1 */
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1;      /* 0x03CE7C mulu.w d1,d0 */
    } else {
        /* 0x03CE80 (no capture reaches it yet, not counted) */
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)rd16(m, a2 + 0x90u);
    }

    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CE84 swap d0 */
    if ((uint16_t)d0 == 0u) {                                      /* 0x03CE86..0x03CE88 tst.w d0 ; bne.b $3ce8c */
        /* 0x03CE8A (no capture reaches it yet, not counted) */
        d0 = 1u;
    }
    d0w = (uint16_t)((uint16_t)d0 + rd16(m, r->a[7]));             /* 0x03CE8C add.w (a7)+,d0 */
    r->a[7] += 2u;
    d0 = set_word(d0, d0w);

    hp = (uint16_t)(rd16(m, a2 + 0x60u) - d0w);                    /* 0x03CE8E sub.w d0,$60(a2) */
    wr16(m, a2 + 0x60u, hp);
    if ((hp & 0x8000u) == 0u) {                                    /* 0x03CE92 bmi.b $3ce98 */
        r->d[0] = 0u;                                              /* 0x03CE94 moveq #0,d0 */
        r->d[1] = d1;
        r->a[7] += 4u;                                             /* 0x03CE96 rts */
        return 0;
    }

    /* 0x03CE98..0x03CEA8 (no capture reaches it yet, not counted) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & (uint8_t)~0x10u));
    wr16(m, a2 + 0x60u, 0xFFFFu);
    r->d[0] = 0x0000FFFFu;
    r->d[1] = d1;
    r->a[7] += 4u;
    return 0;
}

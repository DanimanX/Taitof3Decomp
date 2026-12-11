/* ROM 0x056E6A: boss dive/retreat phase init: set $122, $20=0x300, steer $130/$134, jump to 0x057180. */
#include "gl_auto.h"

/* ROM 0x057AAA: draw boss sprite part D6 at offset from tables 0x57AF6/0x57B16/0x57B36. */
static int sub_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d4 = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));      /* 0x057AAA..057AAE */
    uint16_t d6 = (uint16_t)(r->d[6] & 0x000Fu);                    /* 0x057AB2 andi.w #$f, d6 */
    r->d[6] = set_word(r->d[6], d6);

    int16_t tx = (int16_t)rd16(m, 0x00057AF6u + (uint32_t)d6 * 2u); /* 0x057AB6 */
    int16_t ty = (int16_t)rd16(m, 0x00057B16u + (uint32_t)d6 * 2u); /* 0x057ABC */
    int16_t px = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)tx) >> 8) + (int16_t)rd16(m, a4 + 0x0024u); /* 0x057AC2..057AC6 */
    int16_t py = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)ty) >> 8) + (int16_t)rd16(m, a4 + 0x0026u); /* 0x057ACA..057ACE */
    int32_t pz = (int32_t)(int16_t)rd16(m, 0x00057B36u + (uint32_t)d6 * 2u); /* 0x057AD2..057AD8 */
    r->d[0] = set_word(r->d[0], (uint16_t)px);
    r->d[1] = set_word(r->d[1], (uint16_t)py);
    r->d[2] = rd32(m, a4 + 0x0010u) + (uint32_t)pz;                 /* 0x057ADA add.l $10(a4), d2 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));             /* 0x057ADE move.w $44(a4), d4 */

    if ((uint8_t)r->d[7] == 0u) {                                   /* 0x057AE2 tst.b d7 ; bne.b $57aee */
        push_long(m, r, 0x00057AECu);                               /* 0x057AE6 jsr $29a0e.l */
        if (Gl_029A0E(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AEC rts */
        return 0;
    } else {
        push_long(m, r, 0x00057AF4u);                               /* 0x057AEE jsr $29a60.l */
        if (Gl_029A60(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AF4 rts */
        return 0;
    }
}

/* Shared boss velocity/tick tail at 0x057180..0x057AA8. */
static int sub_057180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    int32_t vx = (int32_t)(rd32(m, a4 + 0x0130u) - rd32(m, a4 + 0x0018u)) >> 6; /* 0x057180..057188 */
    uint32_t nvx = rd32(m, a4 + 0x0018u) + (uint32_t)vx;            /* 0x05718A add.l d0, $18(a4) */
    wr32(m, a4 + 0x0018u, nvx);
    int32_t vy = (int32_t)(rd32(m, a4 + 0x0134u) - rd32(m, a4 + 0x001Cu)) >> 6; /* 0x05718E..057196 */
    uint32_t nvy = rd32(m, a4 + 0x001Cu) + (uint32_t)vy;            /* 0x057198 add.l d1, $1c(a4) */
    wr32(m, a4 + 0x001Cu, nvy);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + nvx);             /* 0x05719C..0571A0 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + nvy);             /* 0x0571A4..0571A8 */
    r->d[0] = nvx;
    r->d[1] = nvy;

    if ((int16_t)rd16(m, a4 + 0x02F0u) >= 0) {                      /* 0x0571AC tst.w $2f0(a4) ; bmi.b $571b6 */
        wr16(m, a4 + 0x02F0u, (uint16_t)(rd16(m, a4 + 0x02F0u) - 1u)); /* 0x0571B2 subq.w #$1, $2f0(a4) */
    }
    /* 0x0571B6 tst.b $122(a4) is always non-zero here */

    /* 0x05720C */
    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);            /* 0x05720C addq.b #$1, $274(a4) */
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;          /* 0x057210..05721C */
    wr16(m, a4 + 0x0276u, d0);                                      /* 0x057220 move.w d0, $276(a4) */
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {                               /* 0x057224 tst.b $10c(a4) ; beq.b $57282 */
        /* 0x05722A (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int32_t d1s = 0x00012000 / z10;
    int16_t d4 = (int16_t)(0x0100 - (int16_t)d1s);
    if (d4 < 0) d4 = 0;
    wr16(m, a4 + 0x0044u, (uint16_t)d4);                            /* 0x0572A4 move.w d4, $44(a4) */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);

    int32_t px = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u));
    int32_t py = (int32_t)rd32(m, a4 + 0x000Cu);
    int16_t z2 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int16_t sx = (int16_t)(px / z2);
    int16_t sy = (int16_t)(py / z2);
    wr16(m, a4 + 0x0024u, (uint16_t)sx);                            /* 0x0572C2 move.w d0, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)sy);                            /* 0x0572C6 move.w d1, $26(a4) */

    r->d[0] = ((uint32_t)(uint16_t)(px % z2) << 16) | (uint16_t)sx;
    r->d[1] = ((uint32_t)(uint16_t)(py % z2) << 16) | (uint16_t)sy;
    r->d[2] = rd32(m, a4 + 0x0010u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = 0u;
    r->a[0] = 0x000C1CCEu;
    push_long(m, r, 0x000572E0u);                                   /* 0x0572DA jsr $29a60.l */
    if (Gl_029A60(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x0572E0 tst.b $62(a4) ; beq.w $5736c */
        /* 0x0572E8 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0x00C7u) == 0u) {                               /* 0x05736C tst.b $c7(a4) ; bne.w $5745e */
        /* 0x057374 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x00C6u) == 0u) {                               /* 0x05745E tst.b $c6(a4) ; bne.w $5754e */
        if (rd8(m, a4 + 0x0062u) == 0u && rd8(m, a4 + 0x0118u) == 0u) { /* 0x057466..057470 */
            r->a[0] = a4 + 0x00B8u;                                 /* 0x057472 lea.l $b8(a4), a0 */
            push_long(m, r, 0x0005747Cu);                           /* 0x057476 jsr $307f8.l */
            if (Gl_0307F8(m, r) < 0) return -1;
            uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;             /* 0x05747C..05747E */
            r->d[0] = set_word(r->d[0], hit);
            if (hit != 0u) {                                        /* 0x057482 beq.b $574b0 */
                /* 0x057484 (no capture reaches it yet, not counted) */
                int16_t hp98 = (int16_t)(rd16(m, a4 + 0x0098u) - hit);
                wr16(m, a4 + 0x0098u, (uint16_t)hp98);
                if (hp98 < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x0090u) < 0) wr16(m, a4 + 0x0090u, 1u);
            }
        }
        /* 0x0574B0 */
        r->d[5] = 0u;                                               /* 0x0574B0 moveq #$0, d5 */
        uint16_t d3_6 = rd16(m, a4 + 0x0046u);                      /* 0x0574B2 move.w $46(a4), d3 */
        if (rd16(m, a5 - 0x5CE4u) == 0u) {                          /* 0x0574B6 tst.w -$5ce4(a5) ; bne.b $574cc */
            int16_t w90 = (int16_t)rd16(m, a4 + 0x0090u);           /* 0x0574BC move.w $90(a4), d0 */
            if (w90 >= 0) {                                         /* 0x0574C0 bmi.b $574cc */
                w90--;                                              /* 0x0574C2 subq.w #$1, d0 */
                wr16(m, a4 + 0x0090u, (uint16_t)w90);               /* 0x0574C4 move.w d0, $90(a4) */
                if (w90 >= 0) d3_6 = 2u;                            /* 0x0574C8..0574CA */
            }
        }
        r->d[3] = set_word(r->d[3], d3_6);
        if (rd32(m, a4 + 0x0010u) == 0u) {                          /* 0x0574CC tst.l $10(a4) ; bne.b $574fa */
            /* 0x0574D2 (no capture reaches it yet, not counted) */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) + 0x0018u));
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0026u) - 8u));
            r->d[2] = rd32(m, a4 + 0x0010u) - 0x0200u;
            r->d[4] = set_word(r->d[4], 0u);
            r->a[0] = 0x000C22ECu;
            push_long(m, r, 0x000574F8u);
            if (Gl_029A0E(m, r) < 0) return -1;
        } else {
            r->d[6] = 6u;                                           /* 0x0574FA moveq #$6, d6 */
            r->d[7] = 0u;                                           /* 0x0574FC moveq #$0, d7 */
            r->a[0] = 0x000C22ECu;                                  /* 0x0574FE lea.l $c22ec.l, a0 */
            push_long(m, r, 0x00057508u);                           /* 0x057504 jsr $57aaa(pc) */
            if (sub_057AAA(m, r) < 0) return -1;
        }
        if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            r->d[2] = ((uint32_t)rd16(m, a4 + 0x0098u) << 16) | 4u; /* 0x05751A..057520 */
            r->d[3] = 4u;                                           /* 0x057524 moveq #$4, d3 */
            r->d[5] = rd32(m, a4 + 0x0008u) + 0x1B00u;              /* 0x057526..05752A */
            r->d[6] = rd32(m, a4 + 0x000Cu) - 0x0900u;              /* 0x057530..057534 */
            r->d[7] = rd32(m, a4 + 0x0010u) - 0x0200u;              /* 0x05753A..05753E */
            r->a[0] = a4 + 0x00B8u;                                 /* 0x057544 lea.l $b8(a4), a0 */
            push_long(m, r, 0x0005754Eu);                           /* 0x057548 jsr $30446.l */
            if (Gl_030446(m, r) < 0) return -1;
        }
    }
    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x05754E */
        /* 0x057556 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x00C5u) != 2u) {                               /* 0x05767C */
        /* 0x057686 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x00C4u) != 2u) {                               /* 0x0576D2 */
        uint16_t d3_4 = rd16(m, a4 + 0x0046u);                      /* 0x0576DC move.w $46(a4), d3 */
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                return -1;
            }
            d3_4 = rd16(m, a4 + 0x0046u);                           /* 0x057700 move.w $46(a4), d3 */
            int16_t w80 = (int16_t)rd16(m, a4 + 0x0080u);           /* 0x057704 move.w $80(a4), d0 */
            if (w80 >= 0) {
                /* 0x05770A (no capture reaches it yet, not counted) */
                w80--;
                wr16(m, a4 + 0x0080u, (uint16_t)w80);
                if (w80 >= 0) d3_4 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3_4);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C4u);                   /* 0x057714..057716 */
        r->d[6] = 9u;                                               /* 0x05771A moveq #$9, d6 */
        r->d[7] = 1u;                                               /* 0x05771C moveq #$1, d7 */
        r->a[0] = 0x000C22FEu;                                      /* 0x05771E lea.l $c22fe.l, a0 */
        push_long(m, r, 0x00057728u);                               /* 0x057724 jsr $57b56(pc) */
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x0005773Cu);                               /* 0x057736 jsr $307f8.l */
        if (Gl_0307F8(m, r) < 0) return -1;
        uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {
            /* 0x057744 (no capture reaches it yet, not counted) */
            if ((int16_t)rd16(m, a4 + 0x0066u) > 0 && rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - hit));
            }
            if ((int16_t)rd16(m, a4 + 0x0064u) < 0) {
                wr16(m, a4 + 0x0064u, 1u);
            }
        }
        d3 = rd16(m, a4 + 0x02BAu);
        int16_t w64 = (int16_t)rd16(m, a4 + 0x0064u);
        if (w64 >= 0) {
            w64--;
            wr16(m, a4 + 0x0064u, (uint16_t)w64);
            if (w64 >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
    }

    /* 0x057772 */
    int16_t d5 = (int16_t)(((int16_t)rd16(m, a4 + 0x00B2u) >> 7) + 2) & 3;
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[7] = 1u;
    r->d[6] = 0x0Au;
    r->a[0] = 0x000C230Au;
    push_long(m, r, 0x0005778Cu);                                   /* 0x057788 jsr $57aaa(pc) */
    if (sub_057AAA(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x00AEu) == 0u) {
        r->d[5] = rd32(m, a4 + 0x0008u);                            /* 0x05779E move.l $8(a4), d5 */
        r->d[6] = rd32(m, a4 + 0x000Cu) + 0x1B00u;                  /* 0x0577A2..0577A6 */
        uint32_t d7 = rd32(m, a4 + 0x0010u);                        /* 0x0577AC move.l $10(a4), d7 */
        r->d[7] = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 0x0100u); /* 0x0577B0 subi.w #$100, d7 */
        r->d[2] = ((uint32_t)rd16(m, a4 + 0x0066u) << 16) | 4u;     /* 0x0577B4..0577BA */
        r->d[3] = set_word(r->d[3], 4u);                            /* 0x0577BE move.w #$4, d3 */
        r->a[0] = a4 + 0x00C0u;                                     /* 0x0577C2 lea.l $c0(a4), a0 */
        push_long(m, r, 0x000577CCu);                               /* 0x0577C6 jsr $30446.l */
        if (Gl_030446(m, r) < 0) return -1;
    }

    if (rd8(m, a4 + 0x006Au) == 0u) {                               /* 0x0577CC tst.b $6a(a4) ; bne.w $57a78 */
        int32_t bx = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u));
        int32_t by = (int32_t)(rd32(m, a4 + 0x000Cu) + 0x1000u);
        int16_t bz1 = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1400u) >> 8) + 0x0100);
        wr16(m, a4 + 0x013Cu, (uint16_t)(int16_t)(bx / bz1));       /* 0x0577FA move.w d0, $13c(a4) */
        wr16(m, a4 + 0x013Eu, (uint16_t)(int16_t)(by / bz1));       /* 0x0577FE move.w d1, $13e(a4) */

        int16_t bz2 = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1F00u) >> 8) + 0x0100);
        wr16(m, a4 + 0x0140u, (uint16_t)(int16_t)(bx / bz2));       /* 0x057828 move.w d0, $140(a4) */
        wr16(m, a4 + 0x0142u, (uint16_t)(int16_t)(by / bz2));       /* 0x05782C move.w d1, $142(a4) */

        int16_t d6 = (int16_t)(((int32_t)(int16_t)(0x0100u - rd16(m, a4 + 0x0044u)) * 0x0030) >> 8); /* 0x057830..05783C */
        wr8(m, a4 + 0x0119u, ((rd16(m, a4 + 0x00B0u) & 0x07F8u) == 0u) ? 0xFFu : 0x00u); /* 0x05783E..057846 */

        uint16_t step = (rd8(m, a4 + 0x0118u) == 0u) ? rd16(m, a4 + 0x0120u) : 0u; /* 0x05784A..057852 */
        wr16(m, a4 + 0x00B0u, (uint16_t)((rd16(m, a4 + 0x00B0u) + step) & 0x07FFu)); /* 0x057856..05785A */
        wr16(m, a4 + 0x00B2u, (uint16_t)((rd16(m, a4 + 0x00B2u) - (step << 1)) & 0x07FFu)); /* 0x057860..057866 */

        uint16_t d7 = 0u;                                           /* 0x05786C moveq #$0, d7 */
        uint32_t a3 = a4 + 0x0160u;                                 /* 0x05786E lea.l $160(a4), a3 */
        while ((int16_t)d7 < 0x0400) {                              /* 0x057A70 cmpi.w #$400, d7 ; bmi.w $57872 */
            uint16_t b0 = rd16(m, a4 + 0x00B0u);
            int16_t s5 = (int16_t)((((int16_t)b0 >> 4) & 0x7F) >> 4) + (int16_t)(((int16_t)d7 >> 4) & 0x38); /* 0x057876..05788A */
            wr16(m, a3, (uint16_t)s5);                              /* 0x05788C move.w d5, (a3) */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b0 >> 4) + (int16_t)d7) & 0x03FF)); /* 0x05788E..057896 */
            push_long(m, r, 0x000578A0u);                           /* 0x05789A jsr $a3f6.l */
            if (Gl_00A3F6(m, r) < 0) return -1;
            int16_t ry0 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x013Eu));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b0 >> 4) + (int16_t)d7) & 0x03FF)); /* 0x0578AC..0578B4 */
            push_long(m, r, 0x000578BEu);                           /* 0x0578B8 jsr $a454.l */
            if (Gl_00A454(m, r) < 0) return -1;
            int16_t rx0 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x013Cu));

            r->d[0] = set_word(r->d[0], (uint16_t)rx0);
            r->d[1] = set_word(r->d[1], (uint16_t)ry0);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1400u;              /* 0x0578C8..0578CC */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));     /* 0x057872 move.w $46(a4), d3 */
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));     /* 0x0578D2 move.w $44(a4), d4 */
            r->d[5] = set_word(r->d[5], (uint16_t)s5);
            r->a[0] = 0x000C1CE6u;                                  /* 0x0578D6 lea.l $c1ce6.l, a0 */
            push_long(m, r, a3);                                    /* 0x0578DC movem.l d6-d7/a3, -(a7) */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | (uint16_t)d6);
            push_long(m, r, 0x000578E6u);                           /* 0x0578E0 jsr $29a60.l */
            if (Gl_029A60(m, r) < 0) return -1;
            d6 = (int16_t)rd32(m, r->a[7]);                         /* 0x0578E6 movem.l (a7)+, d6-d7/a3 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {                       /* 0x0578EA tst.b $62(a4) ; beq.w $57968 */
                /* 0x0578F2 (no capture reaches it yet, not counted) */
                return -1;
            }

            uint16_t b2 = rd16(m, a4 + 0x00B2u);
            int16_t s5b = (int16_t)((((int16_t)b2 >> 4) & 0x7F) >> 4) + (int16_t)(((int16_t)d7 >> 4) & 0x38); /* 0x05796C..057980 */
            wr16(m, a3 + 0x0080u, (uint16_t)s5b);                   /* 0x057982 move.w d5, $80(a3) */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b2 >> 4) + (int16_t)d7) & 0x03FF)); /* 0x057986..05798E */
            push_long(m, r, 0x00057998u);                           /* 0x057992 jsr $a3f6.l */
            if (Gl_00A3F6(m, r) < 0) return -1;
            int16_t ry1 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x0142u));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b2 >> 4) + (int16_t)d7) & 0x03FF)); /* 0x0579A4..0579AC */
            push_long(m, r, 0x000579B6u);                           /* 0x0579B0 jsr $a454.l */
            if (Gl_00A454(m, r) < 0) return -1;
            int16_t rx1 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x0140u));

            r->d[0] = set_word(r->d[0], (uint16_t)rx1);
            r->d[1] = set_word(r->d[1], (uint16_t)ry1);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1F00u;              /* 0x0579C0..0579C4 */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));     /* 0x057968 move.w $46(a4), d3 */
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));     /* 0x0579CA move.w $44(a4), d4 */
            r->d[5] = set_word(r->d[5], (uint16_t)s5b);
            r->a[0] = 0x000C1E66u;                                  /* 0x0579CE lea.l $c1e66.l, a0 */
            push_long(m, r, a3);                                    /* 0x0579D4 movem.l d6-d7/a3, -(a7) */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | (uint16_t)d6);
            push_long(m, r, 0x000579DEu);                           /* 0x0579D8 jsr $29a60.l */
            if (Gl_029A60(m, r) < 0) return -1;
            d6 = (int16_t)rd32(m, r->a[7]);                         /* 0x0579DE movem.l (a7)+, d6-d7/a3 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {                       /* 0x0579E2 tst.b $62(a4) ; beq.w $57a66 */
                /* 0x0579EA (no capture reaches it yet, not counted) */
                return -1;
            }

            d7 += 0x0080u;                                          /* 0x057A66 addi.w #$80, d7 */
            a3 += 0x0010u;                                          /* 0x057A6A adda.l #$10, a3 */
        }
        r->d[6] = set_word(r->d[6], (uint16_t)d6);
        r->d[7] = set_word(r->d[7], d7);
        r->a[3] = a3;
    }

    /* 0x057A78 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CD4u;
    push_long(m, r, 0x00057A90u);                                   /* 0x057A8C jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CDAu;
    push_long(m, r, 0x00057AA8u);                                   /* 0x057AA4 jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x057AA8 rts */
    return 0;
}

int Gl_056E6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x02D0u, (uint16_t)(rd16(m, a4 + 0x02D0u) + 1u));  /* 0x056E6A addq.w #$1, $2d0(a4) */
    push_word(m, r, 0x004Fu);                                       /* 0x056E6E move.w #$4f, -(a7) */
    push_long(m, r, 0x00056E78u);                                   /* 0x056E72 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                  /* 0x056E78 addq.l #$2, a7 */

    wr8(m, a4 + 0x0122u, 0xFFu);                                    /* 0x056E7A st.b $122(a4) */
    wr32(m, a4 + 0x0020u, 0x00000300u);                             /* 0x056E7E move.l #$300, $20(a4) */
    wr32(m, a4 + 0x0134u, 0x000000E0u);                             /* 0x056E86 move.l #$e0, $134(a4) */
    if ((int16_t)rd16(m, a4 + 0x0026u) < 0) {                       /* 0x056E8E tst.w $26(a4) ; bpl.b $56e9c */
        wr32(m, a4 + 0x0134u, 0x00000140u);                         /* 0x056E94 move.l #$140, $134(a4) */
    }
    wr32(m, a4 + 0x0004u, 0x00056EA4u);                             /* 0x056E9C move.l #$56ea4, $4(a4) */
    wr32(m, a4 + 0x0130u, 0u);                                      /* 0x056EA4 clr.l $130(a4) */

    uint32_t d2 = 0xFFFFFF60u;                                      /* 0x056EA8 move.l #$ffffff60, d2 */
    int16_t d0 = (int16_t)rd16(m, a4 + 0x0024u);                    /* 0x056EAE move.w $24(a4), d0 */
    if (d0 < 0) {                                                   /* 0x056EB2 bpl.b $56eb8 */
        /* 0x056EB4 (no capture reaches it yet, not counted) */
        d2 = (uint32_t)(-(int32_t)d2);
        d0 = (int16_t)(-d0);
    }
    if (d0 >= 0x10) {                                               /* 0x056EB8 cmpi.w #$10, d0 ; bmi.b $56ec2 */
        wr32(m, a4 + 0x0130u, d2);                                  /* 0x056EBE move.l d2, $130(a4) */
    }
    r->d[2] = d2;

    if (rd32(m, a4 + 0x0134u) != 0u) {                              /* 0x056EC2 tst.l $134(a4) ; beq.b $56ed6 */
        int16_t y = (int16_t)(rd16(m, a4 + 0x0026u) - 0x0058u);     /* 0x056EC8..056ECC */
        if (y >= 0) {                                               /* 0x056ED0 bmi.b $56ed6 */
            /* 0x056ED2 (no capture reaches it yet, not counted) */
            wr32(m, a4 + 0x0134u, 0u);
        }
    }

    uint32_t v20 = rd32(m, a4 + 0x0020u);                           /* 0x056ED6 move.l $20(a4), d0 */
    /* 0x056EDA bhi.b $56eea is always taken because $20(a4) = 0x300 */
    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) + v20);             /* 0x056EEA add.l d0, $10(a4) */
    wr32(m, a4 + 0x0020u, v20 - 0x10u);                             /* 0x056EEE subi.l #$10, $20(a4) */
    return sub_057180(m, r);                                        /* 0x056EF6 jmp $57180(pc) */
}

/* ROM 0x056A82: boss state transition: reset wing palettes, clear hitboxes, set state 0x056B22, tick via 0x057180. */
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

    /* 0x0571AC */
    if ((int16_t)rd16(m, a4 + 0x02F0u) >= 0) {                      /* 0x0571AC tst.w $2f0(a4) ; bmi.b $571b6 */
        wr16(m, a4 + 0x02F0u, (uint16_t)(rd16(m, a4 + 0x02F0u) - 1u)); /* 0x0571B2 subq.w #$1, $2f0(a4) */
    }
    if (rd8(m, a4 + 0x0122u) == 0u && rd8(m, a4 + 0x0062u) == 0u
        && rd8(m, a5 - 0x34EFu) != 0u && (int16_t)rd16(m, a4 + 0x02F0u) < 0) {
        /* 0x0571CE (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05720C */
    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);            /* 0x05720C addq.b #$1, $274(a4) */
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;          /* 0x057210..05721C */
    wr16(m, a4 + 0x0276u, d0);                                      /* 0x057220 move.w d0, $276(a4) */
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {                               /* 0x057224 tst.b $10c(a4) ; beq.b $57282 */
        r->a[0] = 0x00055684u;                                      /* 0x05722A lea.l $55684(pc), a0 */
        uint16_t diff = (uint16_t)(0x1A3Fu - rd16(m, a4 + 0x0036u)); /* 0x05722E..057234 */
        uint32_t d2 = diff;
        if (diff != 0u) {                                           /* 0x057238 beq.b $57282 */
            if ((int16_t)diff < 0x00E0) {                           /* 0x05723A cmpi.w #$e0, d2 ; bpl.b $57244 */
                /* 0x057240 (no capture reaches it yet, not counted) */
                d2 = 0u;
            } else {
                uint16_t q = (uint16_t)(d2 / 0x00E0u);              /* 0x057244 divu.w #$e0, d2 */
                int16_t sq = (int16_t)q >> 1;                       /* 0x057248 asr.w #$1, d2 */
                d2 = (uint32_t)(sq & 0x001F);                       /* 0x05724A andi.l #$1f, d2 */
                if ((int16_t)d2 >= 0x13) d2 = 0x13u;                /* 0x057250..057256 */
                d2 = (uint32_t)(uint16_t)((uint16_t)d2 << 4);       /* 0x057258 asl.w #$4, d2 */
            }
            uint32_t a0 = 0x00055684u + d2;                         /* 0x05725A adda.l d2, a0 */
            wr32(m, a4 + 0x0294u, a0);                              /* 0x05725C move.l a0, $294(a4) */
            r->a[0] = a0;
            r->d[2] = d2;
            r->d[1] = 5u;                                           /* 0x057260 moveq #$5, d1 */
            r->d[0] = set_word(r->d[0], 0x6784u);                   /* 0x057262 move.w #$6784, d0 */
            push_long(m, r, 0x0005726Cu);                           /* 0x057266 jsr $2c50.l */
            if (Gl_002C50(m, r) < 0) return -1;

            a0 = 0x000557C4u + d2;                                  /* 0x05726C..057270 */
            wr32(m, a4 + 0x0298u, a0);                              /* 0x057272 move.l a0, $298(a4) */
            r->a[0] = a0;
            r->d[1] = 5u;                                           /* 0x057276 moveq #$5, d1 */
            r->d[0] = set_word(r->d[0], 0x6884u);                   /* 0x057278 move.w #$6884, d0 */
            push_long(m, r, 0x00057282u);                           /* 0x05727C jsr $2c50.l */
            if (Gl_002C50(m, r) < 0) return -1;
        }
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int32_t d1s = 0x00012000 / z10;                                 /* 0x057298 divs.w d0, d1 */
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
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C5u);                   /* 0x0572E8..0572EA */
        if ((uint8_t)r->d[5] != 2u) {                               /* 0x0572EE cmpi.b #$2, d5 ; beq.b $57306 */
            /* 0x0572F4 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C4u);                   /* 0x057306..057308 */
        if ((uint8_t)r->d[5] != 2u) {                               /* 0x05730C cmpi.b #$2, d5 ; beq.b $57324 */
            /* 0x057312 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C7u);                   /* 0x057324..057326 */
        if ((uint8_t)r->d[5] == 0u) {                               /* 0x05732A bne.b $5733e */
            /* 0x05732C (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C6u);                   /* 0x05733E..057340 */
        if ((uint8_t)r->d[5] == 0u) {                               /* 0x057344 bne.b $57358 */
            /* 0x057346 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[5] = 0u;                                               /* 0x057358 moveq #$0, d5 */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0276u));         /* 0x05735A move.w $276(a4), d3 */
        r->d[6] = 4u;                                               /* 0x05735E moveq #$4, d6 */
        r->d[7] = 1u;                                               /* 0x057360 moveq #$1, d7 */
        r->a[0] = 0x000C1CE0u;                                      /* 0x057362 lea.l $c1ce0.l, a0 */
        push_long(m, r, 0x0005736Cu);                               /* 0x057368 jsr $57aaa(pc) */
        if (sub_057AAA(m, r) < 0) return -1;
    }

    /* 0x05736C..05745E */
    if (rd8(m, a4 + 0x00C7u) == 0u || rd8(m, a4 + 0x00C6u) == 0u) {
        /* 0x057374 / 0x057466 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x05754E tst.b $62(a4) ; beq.w $5767c */
        if (rd16(m, a4 + 0x00DCu) != 0u) {                          /* 0x057556 tst.w $dc(a4) ; beq.w $57608 */
            /* 0x05755E (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x057608 */
        uint16_t w60 = (uint16_t)((rd16(m, a4 + 0x0060u) + 1u) & 0x003Fu); /* 0x057608..05760C */
        wr16(m, a4 + 0x0060u, w60);
        uint16_t d5 = (uint16_t)((((int16_t)w60 >> 4) + 2) & 3);    /* 0x057612..05761A */
        r->d[5] = set_word(r->d[5], d5);
        uint16_t d3 = 0x009Au;                                      /* 0x05761E move.w #$9a, d3 */
        int16_t ac = (int16_t)rd16(m, a4 + 0x00ACu);                /* 0x057622 move.w $ac(a4), d0 */
        if (ac >= 0) {
            /* 0x057628 (no capture reaches it yet, not counted) */
            ac--;
            wr16(m, a4 + 0x00ACu, (uint16_t)ac);
            if (ac >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[6] = 7u;                                               /* 0x057632 moveq #$7, d6 */
        r->d[7] = 0u;                                               /* 0x057634 moveq #$0, d7 */
        r->a[0] = 0x000C2346u;                                      /* 0x057636 lea.l $c2346.l, a0 */
        push_long(m, r, 0x00057640u);                               /* 0x05763C jsr $57aaa(pc) */
        if (sub_057AAA(m, r) < 0) return -1;
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd16(m, a4 + 0x00DCu) != 0u) {
            /* 0x05764E (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05767C..0576D2 */
    if (rd8(m, a4 + 0x00C5u) != 2u || rd8(m, a4 + 0x00C4u) != 2u) {
        /* 0x057686 / 0x0576DC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {                               /* 0x05772C tst.b $118(a4) ; bne.b $57772 */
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
            /* 0x05776A (no capture reaches it yet, not counted) */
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
        /* 0x05779E (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x006Au) == 0u) {
        /* 0x0577D4 (no capture reaches it yet, not counted) */
        return -1;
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

int Gl_056A82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = 0x00055648u;                                          /* 0x056A82 lea.l $55648(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6784u);                           /* 0x056A86 move.w #$6784, d0 */
    r->d[1] = 5u;                                                   /* 0x056A8A moveq #$5, d1 */
    push_long(m, r, 0x00056A92u);                                   /* 0x056A8C jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[0] = 0x00055648u;                                          /* 0x056A92 lea.l $55648(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6884u);                           /* 0x056A96 move.w #$6884, d0 */
    r->d[1] = 5u;                                                   /* 0x056A9A moveq #$5, d1 */
    push_long(m, r, 0x00056AA2u);                                   /* 0x056A9C jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[0] = rd32(m, a4 + 0x0294u);                                /* 0x056AA2 movea.l $294(a4), a0 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x056AA6 move.w #$40, d2 */
    r->d[0] = set_word(r->d[0], 0x6784u);                           /* 0x056AAA move.w #$6784, d0 */
    r->d[1] = 5u;                                                   /* 0x056AAE moveq #$5, d1 */
    push_long(m, r, 0x00056AB6u);                                   /* 0x056AB0 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->a[0] = rd32(m, a4 + 0x0298u);                                /* 0x056AB6 movea.l $298(a4), a0 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x056ABA move.w #$40, d2 */
    r->d[0] = set_word(r->d[0], 0x6884u);                           /* 0x056ABE move.w #$6884, d0 */
    r->d[1] = 5u;                                                   /* 0x056AC2 moveq #$5, d1 */
    push_long(m, r, 0x00056ACAu);                                   /* 0x056AC4 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    push_word(m, r, 0x004Fu);                                       /* 0x056ACA move.w #$4f, -(a7) */
    push_long(m, r, 0x00056AD4u);                                   /* 0x056ACE jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                  /* 0x056AD4 addq.l #$2, a7 */

    wr8(m, a4 + 0x00AEu, 0xFFu);                                    /* 0x056AD6 st.b $ae(a4) */
    wr16(m, a4 + 0x0046u, 0x005Au);                                 /* 0x056ADA move.w #$5a, $46(a4) */
    wr16(m, a4 + 0x02BAu, 0x0066u);                                 /* 0x056AE0 move.w #$66, $2ba(a4) */
    wr32(m, a4 + 0x0004u, 0x00056B22u);                             /* 0x056AE6 move.l #$56b22, $4(a4) */
    wr16(m, a4 + 0x00DEu, 0x0040u);                                 /* 0x056AEE move.w #$40, $de(a4) */
    wr32(m, a4 + 0x0130u, 0u);                                      /* 0x056AF4 clr.l $130(a4) */
    wr32(m, a4 + 0x0134u, 0u);                                      /* 0x056AF8 clr.l $134(a4) */

    r->a[0] = a4 + 0x00C0u;                                         /* 0x056AFC lea.l $c0(a4), a0 */
    push_long(m, r, 0x00056B06u);                                   /* 0x056B00 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B4u;                                         /* 0x056B06 lea.l $b4(a4), a0 */
    push_long(m, r, 0x00056B10u);                                   /* 0x056B0A jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B8u;                                         /* 0x056B10 lea.l $b8(a4), a0 */
    push_long(m, r, 0x00056B1Au);                                   /* 0x056B14 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    wr8(m, a4 + 0x0062u, 0xFFu);                                    /* 0x056B1A st.b $62(a4) */
    return sub_057180(m, r);                                        /* 0x056B1E jmp $57180(pc) */
}

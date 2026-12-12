/* ROM 0x05FCEA: Injected entry at the JSR displacement, detach boss parts and tick. */
#include "gl_auto.h"
/* ROM 0x03A3B8: allocate an object from alternating ends of the slot pool. */
static int spawn_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t direction = (uint8_t)~rd8(m, toggle);
    uint32_t slot = (direction & 0x80u) ? 0x418888u : 0x414208u;
    uint32_t step = (direction & 0x80u) ? -0x180u : 0x180u;

    /* 0x03A3B8 0x03A3BA 0x03A3BE */
    push_long(m, r, r->d[7]);
    wr8(m, toggle, direction);
    /* 0x03A3C0 0x03A3C6 0x03A3CA 0x03A3CC 0x03A3CE 0x03A3D2
     * 0x03A3DE 0x03A3E4 0x03A3E8 0x03A3EC 0x03A3EE 0x03A3F0 */
    for (unsigned i = 0; i < 48; ++i, slot += step) {
        if (rd16(m, slot))
            continue;
        /* 0x03A3FC 0x03A3FE 0x03A406 0x03A40C 0x03A410 0x03A414
         * 0x03A418 0x03A41C 0x03A422 0x03A428 0x03A42A 0x03A42C */
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + (int16_t)r->d[3] * 4));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0);
        wr16(m, slot + 0x34u, 0);
        wr16(m, slot + 0x3Au, 0);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }
    /* 0x03A3D6 0x03A3D8 0x03A3DA 0x03A3DC
     * 0x03A3F4 0x03A3F6 0x03A3F8 0x03A3FA */
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03BBAA: attach an effect to the parent position. */
static void attach_effect(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_word(rd32(m, r->a[4] + 0x46u), (uint16_t)r->d[0]); /* 0x03BBAA, 0x03BBAE */
    r->d[3] = 11u; /* 0x03BBB0 */
    push_long(m, r, 0x3BBB8u); /* 0x03BBB2 */
    spawn_object(m, r);
    if (r->a[1]) { /* 0x03BBB8 */
        wr32(m, r->a[1] + 0x64u, r->a[0]); /* 0x03BBBA */
        r->a[0] = r->a[4] + 8u; /* 0x03BBBE */
        wr32(m, r->a[1] + 0x60u, r->a[0]); /* 0x03BBC2 */
    }
    r->a[7] += 4u; /* 0x03BBC6 */
}
/* Shared boss tick routine at 0x05E9BA..0x05F386. */
static int sub_05E9BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x00DCu, (uint16_t)(rd16(m, a4 + 0x00DCu) + 1u));  /* 0x05E9BA addq.w #$1, $dc(a4) */
    int32_t d0s = (int32_t)(rd32(m, a4 + 0x0060u) - rd32(m, a4 + 0x0018u)); /* 0x05E9BE..05E9C2 */
    if (d0s < 0) {                                                  /* 0x05E9C6 bpl.b $5e9d2 */
        /* 0x05E9C8 (no capture reaches it yet, not counted) */
        d0s = -d0s;
        wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) - (uint32_t)(d0s >> 6));
    } else {
        wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + (uint32_t)(d0s >> 6)); /* 0x05E9D2..05E9D4 */
    }

    int32_t d1s = (int32_t)(rd32(m, a4 + 0x0064u) - rd32(m, a4 + 0x001Cu)); /* 0x05E9D8..05E9DC */
    if (d1s < 0) {                                                  /* 0x05E9E0 bpl.b $5e9ec */
        /* 0x05E9E2 (no capture reaches it yet, not counted) */
        d1s = -d1s;
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) - (uint32_t)(d1s >> 6));
    } else {
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + (uint32_t)(d1s >> 6)); /* 0x05E9EC..05E9EE */
    }

    uint32_t vx = rd32(m, a4 + 0x0018u);                            /* 0x05E9F2 move.l $18(a4), d0 */
    uint32_t vy = rd32(m, a4 + 0x001Cu);                            /* 0x05E9FA move.l $1c(a4), d1 */
    uint32_t vz = rd32(m, a4 + 0x0020u);                            /* 0x05EA02 move.l $20(a4), d2 */
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + vx);              /* 0x05E9F6 add.l d0, $8(a4) */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + vy);              /* 0x05E9FE add.l d1, $c(a4) */
    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) + vz);              /* 0x05EA06 add.l d2, $10(a4) */
    r->d[0] = vx;
    r->d[1] = vy;
    r->d[2] = vz;

    /* 0x05EA0A test second part status */
    if ((int16_t)rd16(m, a4 + 0x006Au) >= 0) {
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EA22 (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x05EA84 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        int16_t w7c = (int16_t)rd16(m, a4 + 0x007Cu);
        if (w7c >= 0) {
            /* 0x05EA8E (no capture reaches it yet, not counted) */
            w7c--;
            wr16(m, a4 + 0x007Cu, (uint16_t)w7c);
            if (w7c >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);

        uint32_t px = rd32(m, a4 + 0x0008u) + 0xFFFFE800u;          /* 0x05EA98..05EA9C */
        px = (px & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);             /* 0x05EAA2 move.b $b(a4), d0 */
        uint32_t py = rd32(m, a4 + 0x000Cu) + 0x00000700u;          /* 0x05EAA6..05EAAA */
        py = (py & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);             /* 0x05EAB0 move.b $f(a4), d1 */
        uint8_t b80 = (uint8_t)(rd8(m, a4 + 0x0080u) + 4u);         /* 0x05EAB4..05EABA */
        uint16_t d5 = (uint16_t)(((int16_t)b80 >> 3) & 0x1F);       /* 0x05EABC..05EAC2 */
        r->d[0] = px;
        r->d[1] = py;
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2D34u;                                      /* 0x05EAC6 lea.l $c2d34.l, a0 */
        uint32_t z10 = rd32(m, a4 + 0x0010u);                       /* 0x05EACC move.l $10(a4), d2 */
        if (z10 == 0u) {
            /* 0x05EAD2 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[2] = z10 - 0x0200u;                                    /* 0x05EADA subi.l #$200, d2 */
        push_long(m, r, 0x0005EAE6u);                               /* 0x05EAE0 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EAF6 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EBD8 test first part status */
    if ((int16_t)rd16(m, a4 + 0x0068u) >= 0) {
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EBF0 (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x05EC52 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        int16_t w7a = (int16_t)rd16(m, a4 + 0x007Au);
        if (w7a >= 0) {
            /* 0x05EC5C (no capture reaches it yet, not counted) */
            w7a--;
            wr16(m, a4 + 0x007Au, (uint16_t)w7a);
            if (w7a >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);

        uint32_t px = rd32(m, a4 + 0x0008u) + 0x00001800u;          /* 0x05EC66..05EC6E */
        px = (px & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);             /* 0x05EC7A move.b $b(a4), d0 */
        uint32_t py = rd32(m, a4 + 0x000Cu) + 0x00000700u;          /* 0x05EC6A..05EC74 */
        py = (py & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);             /* 0x05EC7E move.b $f(a4), d1 */
        uint8_t b7e = (uint8_t)(rd8(m, a4 + 0x007Eu) + 4u);         /* 0x05EC82..05EC88 */
        uint16_t d5 = (uint16_t)(((int16_t)(int8_t)b7e >> 3) & 0x1F); /* 0x05EC8A..05EC8C (note 05EC8A asr.w #3, d5) */
        r->d[0] = px;
        r->d[1] = py;
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2D34u;                                      /* 0x05EC90 lea.l $c2d34.l, a0 */
        uint32_t z10 = rd32(m, a4 + 0x0010u);                       /* 0x05EC96 move.l $10(a4), d2 */
        if (z10 == 0u) {
            /* 0x05EC9C (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[2] = z10 - 0x0200u;                                    /* 0x05ECA4 subi.l #$200, d2 */
        push_long(m, r, 0x0005ECB0u);                               /* 0x05ECAA jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0087u) != 0u && rd8(m, a4 + 0x0132u) == 0u) {
            /* 0x05ECC0 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EDA2 */
    if (rd8(m, a4 + 0x0132u) == 0u) {                               /* 0x05EDA2 tst.b $132(a4) ; bne.w $5eeca */
        push_long(m, r, 0x0005EDAEu);                               /* 0x05EDAA jsr $5f6fe(pc) */
        if (Gl_05F6FE(m, r) < 0) return -1;
        push_long(m, r, 0x0005EDB2u);                               /* 0x05EDAE jsr $5fa6c(pc) */
        if (Gl_05FA6C(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EDBA (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd32(m, a4 + 0x0010u) == 0u && rd8(m, a4 + 0x0132u) == 0u) {
            /* 0x05EE0A (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EECA */
    push_long(m, r, 0x0005EECEu);                                   /* 0x05EECA jsr $6214e(pc) */
    if (Gl_06214E(m, r) < 0) return -1;

    uint16_t d3 = rd16(m, a4 + 0x0046u);                            /* 0x05EECE move.w $46(a4), d3 */
    int16_t w3a = (int16_t)rd16(m, a4 + 0x003Au);                   /* 0x05EED2 tst.w $3a(a4) */
    if (w3a >= 0) {
        /* 0x05EED8 (no capture reaches it yet, not counted) */
        w3a--;
        wr16(m, a4 + 0x003Au, (uint16_t)w3a);
        if (w3a >= 0) d3 = 2u;
    }
    wr16(m, a4 + 0x00A0u, d3);                                      /* 0x05EEE0 move.w d3, $a0(a4) */
    r->d[3] = set_word(r->d[3], d3);

    if ((int8_t)rd8(m, a4 + 0x0157u) >= 0) {                        /* 0x05EEE4 tst.b $157(a4) ; bmi.b $5eeee */
        push_long(m, r, 0x0005EEEEu);                               /* 0x05EEEA jsr $620fa(pc) */
        if (Gl_0620FA(m, r) < 0) return -1;
    }

    uint32_t d2 = rd32(m, a4 + 0x0010u);                            /* 0x05EEEE move.l $10(a4), d2 */
    if (d2 == 0u) {
        /* 0x05EEF4 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A0u));             /* 0x05EEFC move.w $a0(a4), d3 */
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05EF00 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                                /* 0x05EF04 move.l $c(a4), d1 */
    r->d[2] = d2;
    r->a[0] = ((int16_t)rd16(m, a4 + 0x0036u) < 0) ? 0x000C2BCCu : 0x000C2BACu; /* 0x05EF08..05EF1C */
    push_long(m, r, 0x0005EF28u);                                   /* 0x05EF14 / 0x05EF22 jsr $29b14.l */
    if (Gl_029B14(m, r) < 0) return -1;

    uint16_t d4 = (uint16_t)(r->d[4] & 0x00FFu);                    /* 0x05EF28 andi.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], d4);
    wr16(m, a4 + 0x0044u, d4);                                      /* 0x05EF2C move.w d4, $44(a4) */
    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);                       /* 0x05EF30 move.w d0, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);                       /* 0x05EF34 move.w d1, $26(a4) */

    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05EF38..05EF4C */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
    r->d[5] = 0u;
    r->a[0] = ((int16_t)rd16(m, a4 + 0x0036u) < 0) ? 0x000C2BCCu : 0x000C2BACu;
    push_long(m, r, 0x0005EF6Eu);                                   /* 0x05EF5A / 0x05EF68 jsr $2bbd0.l */
    if (Gl_02BBD0(m, r) < 0) return -1;

    /* 0x05EF6E..05F01E: 4 draws at 0xC2C62 / 0xC2C68 */
    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C62u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EF9Au);                                   /* 0x05EF94 jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C62u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EFC6u);                                   /* 0x05EFC0 jsr $2bb74.l */
    if (Gl_02BB74(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C68u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EFF2u);                                   /* 0x05EFEC jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C68u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005F01Eu);                                   /* 0x05F018 jsr $2bb74.l */
    if (Gl_02BB74(m, r) < 0) return -1;

    /* 0x05F01E..05F06C: $270(a4)==0, $98(a4)==0, $157(a4)==0, $133(a4)==0 */
    if (rd8(m, a4 + 0x0270u) == 0u && rd8(m, a4 + 0x0098u) == 0u
        && (int8_t)rd8(m, a4 + 0x0157u) >= 0 && rd8(m, a4 + 0x0133u) == 0u) {
        d3 = rd16(m, a4 + 0x0046u);
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
        r->d[3] = set_word(r->d[3], d3);
        wr32(m, a4 + 0x00A8u, r->d[3]);                             /* 0x05F078 move.l d3, $a8(a4) */
        uint16_t d7 = 7u;                                           /* 0x05F07C moveq #$7, d7 */
        uint16_t d6 = 0u;                                           /* 0x05F07E moveq #$0, d6 */
        for (;;) {
            d6++;                                                   /* 0x05F080 addq.w #$1, d6 */
            if (rd8(m, a4 + 0x0156u) != 0u) {                       /* 0x05F082 tst.b $156(a4) ; beq.b $5f09a */
                /* 0x05F088 (no capture reaches it yet, not counted) */
                if ((int16_t)rd16(m, a4 + 0x0134u) < (int16_t)rd16(m, 0x0005F1B0u + (uint32_t)d7 * 2u)) {
                    goto L_5F184;
                }
            }
            int32_t sd0 = ((int32_t)rd32(m, a4 + 0x0094u) >> 3) * (int32_t)(uint32_t)d6; /* 0x05F09A..05F0A0 */
            d2 = (uint32_t)sd0 + rd32(m, a4 + 0x0010u) + 0x0100u;   /* 0x05F0A2..05F0A6 */
            wr32(m, a4 + 0x00A4u, d2);                              /* 0x05F0AE move.l d0, $a4(a4) */
            int32_t sd1 = ((int32_t)rd32(m, a4 + 0x0090u) >> 3) * (int32_t)(uint32_t)d6; /* 0x05F0BC..05F0C2 */
            uint32_t y1 = rd32(m, a4 + 0x000Cu) - 0x1040u - (uint32_t)sd1; /* 0x05F0B2..05F0C4 */
            y1 = (y1 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);         /* 0x05F0C6 move.b $f(a4), d1 */
            wr32(m, a4 + 0x00A0u, y1);                              /* 0x05F0CA move.l d1, $a0(a4) */
            d3 = rd32(m, a4 + 0x00A8u);                             /* 0x05F0CE move.l $a8(a4), d3 */
            uint32_t x0 = rd32(m, a4 + 0x0008u) & 0xFFFFFF00u;      /* 0x05F0D2..05F0D6 */
            r->d[0] = x0;
            r->d[1] = y1;
            r->d[2] = d2;
            r->d[3] = d3;
            if (d7 == 0u) {                                         /* 0x05F0D8 tst.w d7 ; bne.b $5f0e4 */
                r->d[6] = set_word(r->d[6], d6);
                r->d[7] = set_word(r->d[7], d7);
                push_long(m, r, 0x0005F0E0u);                       /* 0x05F0DC jsr $5f388(pc) */
                if (Gl_05F388(m, r) < 0) return -1;
                d6 = (uint16_t)r->d[6];
                d7 = (uint16_t)r->d[7];
                goto L_5F184;
            }
            if ((int32_t)d2 >= 0x8000) {                            /* 0x05F0E4 cmpi.l #$8000, d2 ; bmi.b $5f0f0 */
                d3 = (d3 & 0xFFFF0000u) | 0x0070u;                  /* 0x05F0EC move.w #$70, d3 */
                r->d[3] = d3;
            }
            r->a[0] = 0x000C30A0u;                                  /* 0x05F0F0 lea.l $c30a0.l, a0 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F0F6 movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F100u);                           /* 0x05F0FA jsr $29ab2.l */
            if (Gl_029AB2(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);                        /* 0x05F100 movem.l (a7)+, d6-d7 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->d[0] = rd32(m, a4 + 0x0008u);                        /* 0x05F104 move.l $8(a4), d0 */
            r->d[1] = rd32(m, a4 + 0x00A0u);                        /* 0x05F108 move.l $a0(a4), d1 */
            r->d[2] = rd32(m, a4 + 0x00A4u);                        /* 0x05F10C move.l $a4(a4), d2 */
            r->d[3] = rd32(m, a4 + 0x00A8u);                        /* 0x05F110 move.l $a8(a4), d3 */
            r->a[0] = 0x000C30A0u;                                  /* 0x05F114 lea.l $c30a0.l, a0 */
            r->d[5] = 0u;                                           /* 0x05F11A moveq #$0, d5 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F11C movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F126u);                           /* 0x05F120 jsr $2bb74.l */
            if (Gl_02BB74(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);                        /* 0x05F126 movem.l (a7)+, d6-d7 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            if (rd8(m, a4 + 0x0156u) != 0u) {
                /* 0x05F130 (no capture reaches it yet, not counted) */
                return -1;
            }
L_5F184:
            if (d7 == 0u) { d7 = 0xFFFFu; break; }                  /* 0x05F184 dbra d7, $5f080 */
            d7--;
        }
        r->d[6] = set_word(r->d[6], d6);
        r->d[7] = set_word(r->d[7], d7);
    }

    /* 0x05F216: two 6-iteration loops */
    uint16_t d7 = 5u;                                               /* 0x05F216 moveq #$5, d7 */
    uint16_t d6 = 0u;                                               /* 0x05F218 moveq #$0, d6 */
    for (;;) {
        uint16_t d5 = d6;                                           /* 0x05F21A move.w d6, d5 */
        d6++;                                                       /* 0x05F21C addq.w #$1, d6 */
        uint32_t x = rd32(m, a4 + 0x0008u) + 0xFFFFC300u;           /* 0x05F21E..05F222 */
        uint32_t y = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;           /* 0x05F228..05F22C */
        uint32_t step = (0x2800u / 6u) * (uint32_t)d6;              /* 0x05F236..05F246 */
        uint32_t z = rd32(m, a4 + 0x0010u) - step;                  /* 0x05F232..05F248 */
        wr32(m, a4 + 0x00A0u, z);                                   /* 0x05F24A move.l d2, $a0(a4) */
        d3 = rd16(m, a4 + 0x0046u);                                 /* 0x05F24E move.w $46(a4), d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;           /* 0x05F252..05F258 */
        wr16(m, a4 + 0x00A4u, d3);                                  /* 0x05F25A move.w d3, $a4(a4) */
        wr16(m, a4 + 0x00A6u, d5);                                  /* 0x05F25E move.w d5, $a6(a4) */
        if (rd16(m, a4 + 0x0046u) == 0x0070u && (int32_t)z < 0x8000) { /* 0x05F262..05F270 */
            d3 = 0x0030u;                                           /* 0x05F272 move.w #$30, d3 */
        }
        r->d[0] = x;
        r->d[1] = y;
        r->d[2] = z;
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2C3Eu;                                      /* 0x05F276 lea.l $c2c3e.l, a0 */
        push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);              /* 0x05F27C movem.l d6-d7, -(a7) */
        push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
        push_long(m, r, 0x0005F286u);                               /* 0x05F280 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        d6 = (uint16_t)rd32(m, r->a[7]);
        d7 = (uint16_t)rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if (d6 == 1u) {                                             /* 0x05F28A cmpi.w #$1, d6 ; bne.b $5f2c8 */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0xFFFFC300u;          /* 0x05F290..05F294 */
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;          /* 0x05F29A..05F29E */
            int32_t z2 = (int32_t)rd32(m, a4 + 0x00A0u);            /* 0x05F2A4 move.l $a0(a4), d2 */
            r->d[2] = (z2 < 0) ? 0u : (uint32_t)z2;                 /* 0x05F2A8..05F2AA */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A4u));     /* 0x05F2AC move.w $a4(a4), d3 */
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00A6u));     /* 0x05F2B0 move.w $a6(a4), d5 */
            r->a[0] = 0x000C2C3Eu;                                  /* 0x05F2B4 lea.l $c2c3e.l, a0 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F2BA movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F2C4u);                           /* 0x05F2BE jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x05F2C8 dbra d7, $5f21a */
        d7--;
    }

    d7 = 5u;                                                        /* 0x05F2CC moveq #$5, d7 */
    d6 = 0u;                                                        /* 0x05F2CE moveq #$0, d6 */
    for (;;) {
        uint16_t d5 = d6;                                           /* 0x05F2D0 move.w d6, d5 */
        d6++;                                                       /* 0x05F2D2 addq.w #$1, d6 */
        uint32_t x = rd32(m, a4 + 0x0008u) + 0x00003D00u;           /* 0x05F2D4..05F2D8 */
        uint32_t y = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;           /* 0x05F2DE..05F2E2 */
        uint32_t step = (0x2800u / 6u) * (uint32_t)d6;              /* 0x05F2EC..05F2FC */
        uint32_t z = rd32(m, a4 + 0x0010u) - step;                  /* 0x05F2E8..05F2FE */
        wr32(m, a4 + 0x00A0u, z);                                   /* 0x05F300 move.l d2, $a0(a4) */
        d3 = rd16(m, a4 + 0x0046u);                                 /* 0x05F304 move.w $46(a4), d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;           /* 0x05F308..05F30E */
        wr16(m, a4 + 0x00A4u, d3);                                  /* 0x05F310 move.w d3, $a4(a4) */
        wr16(m, a4 + 0x00A6u, d5);                                  /* 0x05F314 move.w d5, $a6(a4) */
        if (rd16(m, a4 + 0x0046u) == 0x0070u && (int32_t)z < 0x8000) {
            d3 = 0x0030u;                                           /* 0x05F328 move.w #$30, d3 */
        }
        r->d[0] = x;
        r->d[1] = y;
        r->d[2] = z;
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2C3Eu;                                      /* 0x05F32C lea.l $c2c3e.l, a0 */
        push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);              /* 0x05F332 movem.l d6-d7, -(a7) */
        push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
        push_long(m, r, 0x0005F33Cu);                               /* 0x05F336 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        d6 = (uint16_t)rd32(m, r->a[7]);
        d7 = (uint16_t)rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if (d6 == 1u) {                                             /* 0x05F340 cmpi.w #$1, d6 ; bne.b $5f37e */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0x00003D00u;
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;
            int32_t z2 = (int32_t)rd32(m, a4 + 0x00A0u);
            r->d[2] = (z2 < 0) ? 0u : (uint32_t)z2;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A4u));
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00A6u));
            r->a[0] = 0x000C2C3Eu;
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F37Au);                           /* 0x05F374 jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x05F37E dbra d7, $5f2d0 */
        d7--;
    }
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);

    push_long(m, r, 0x0005F386u);                                   /* 0x05F382 jsr $61174(pc) */
    if (Gl_061174(m, r) < 0) return -1;
    r->a[7] += 4u;                                                  /* 0x05F386 rts */
    return 0;
}

int Gl_05FCEA(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] -= 4u; /* 0x05FCEA */
    wr32(m, r->a[6], rd32(m, r->a[2]));
    r->a[6] += 4u;
    uint32_t a4 = r->a[4];
    if (rd16(m, a4 + 0xE0u) == 0x20u && /* 0x05FCEC, 0x05FCF2 */
        !(rd16(m, a4 + 0x68u) & 0x8000u)) { /* 0x05FCF4, 0x05FCF8 */
        wr16(m, a4 + 0x68u, 0xFFFFu); /* 0x05FCFA */
        r->d[0] = 1u; /* 0x05FD00 */
        r->a[0] = 0x61F2Eu; /* 0x05FD02 */
        push_long(m, r, 0x5FD0Cu); /* 0x05FD06 */
        attach_effect(m, r);
    }
    if (rd16(m, a4 + 0xE0u) == 0x18u && /* 0x05FD0C, 0x05FD12 */
        !(rd16(m, a4 + 0x6Au) & 0x8000u)) { /* 0x05FD16, 0x05FD1A */
        wr16(m, a4 + 0x6Au, 0xFFFFu); /* 0x05FD1E */
        r->d[0] = 0; /* 0x05FD24 */
        r->a[0] = 0x61F2Eu; /* 0x05FD26 */
        push_long(m, r, 0x5FD30u); /* 0x05FD2A */
        attach_effect(m, r);
    }
    return sub_05E9BA(m, r); /* 0x05FD30 */
}

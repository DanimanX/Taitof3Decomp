/* ROM 0x046944: countdown-gated shadow-sprite emitter state; ticks A4+0x1AC/0x1AE, spawns a 0x03C830 sprite when bit 0 of A4+0x1AF toggles, or clears bit 0 of A4+0x6C and returns to 0x046B56, then runs the shared 0x046B56 frame body. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff,d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff,d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03C830: build one shadow sprite via Gl_03C61C and compute sin/cos velocity offsets from D5. */
static int sub_3C830(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03C834u);                                       /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0x0003u));       /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) << 4)); /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, r->a[5] - 0x5CF0u))); /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x0003C59Cu + (uint32_t)((int32_t)(int16_t)r->d[4] * 2))); /* 0x03C83E move.w $fd5c(pc,d4.w*2),d4 */
    if (rd8(m, r->a[5] - 0x34EFu) == 0u) {                            /* 0x03C844..0x03C848 */
        wr32(m, r->a[1], 0xFFFFFFFFu);                                /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                                 /* 0x03C880 suba.l a1,a1 */
        r->a[7] += 4u;                                                /* 0x03C884 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);             /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);             /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x03C856u);                                       /* 0x03C850 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C856 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                                           /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                                /* 0x03C85E move.l d0,$14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);             /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                                       /* 0x03C864 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C86A muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                                           /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                                /* 0x03C872 move.l d0,$18(a1) */
    r->a[7] += 4u;                                                    /* 0x03C878 rts */
    return 0;
}

/* ROM 0x025676: push continuation and tail-call Gl_025930 after Gl_0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                           /* 0x02567A bra.w $25930 */
}

/* ROM 0x046B56: shared frame body for the 0x046944/0x046AE4 states. */
static int sub_46B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x20Fu) != 0u) {                                   /* 0x046B56..0x046B5A */
        goto l_46B92;
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x046B5C movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0xFFFFBC00u;                                            /* 0x046B62 addi.l #$ffffbc00,d0 */
    r->d[1] += rd32(m, a4 + 0x2D0u);                                   /* 0x046B68 add.l $2d0(a4),d1 */
    r->d[2] += 0xFFFFE000u;                                            /* 0x046B6C addi.l #$ffffe000,d2 */
    wr32(m, a4 + 0x190u, r->d[0]);                                     /* 0x046B72 movem.l d0-d2,$190(a4) */
    wr32(m, a4 + 0x194u, r->d[1]);
    wr32(m, a4 + 0x198u, r->d[2]);
    goto l_46BA4;                                                      /* 0x046B78 bra.b $46ba4 */

l_46B92:
    r->d[0] = rd32(m, a4 + 0x19Cu);                                    /* 0x046B92 movem.l $19c(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1A0u);
    r->d[2] = rd32(m, a4 + 0x1A4u);
    wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + r->d[0]);              /* 0x046B98 add.l d0,$190(a4) */
    wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);              /* 0x046B9C add.l d1,$194(a4) */
    wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + r->d[2]);              /* 0x046BA0 add.l d2,$198(a4) */

l_46BA4:
    if ((int16_t)rd16(m, a4 + 0x182u) < 0)                             /* 0x046BA4..0x046BA8 */
        return -1;                                                     /* 0x046BA8 (no capture reaches it yet, not counted) */
    if (rd32(m, a4 + 0x198u) != 0u)                                    /* 0x046BAC..0x046BB0 */
        goto l_46C70;
    if (rd8(m, a4 + 0x18Au) == 0u) {                                   /* 0x046BB4..0x046BB8 */
        r->d[2] = rd32(m, a4 + 0x190u);                                /* 0x046BBA move.l $190(a4),d2 */
        r->d[4] = rd32(m, a4 + 0x194u);                                /* 0x046BBE move.l $194(a4),d4 */
        r->d[3] = r->d[2];                                             /* 0x046BC2 move.l d2,d3 */
        r->d[5] = r->d[4];                                             /* 0x046BC4 move.l d4,d5 */
        r->d[2] -= 0x00000800u;                                        /* 0x046BC6 subi.l #$800,d2 */
        r->d[3] += 0x00000800u;                                        /* 0x046BCC addi.l #$800,d3 */
        r->d[4] -= 0x00004800u;                                        /* 0x046BD2 subi.l #$4800,d4 */
        r->d[5] -= 0x00002000u;                                        /* 0x046BD8 subi.l #$2000,d5 */
        push_long(m, r, 0x046BE4u);                                    /* 0x046BDE jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                /* 0x046BE4 move.w d1,d0 */
        if ((r->d[1] & 0xFFFFu) != 0u)                                 /* 0x046BE6 beq.b $46c12 */
            return -1;                                                 /* 0x046BE8..0x046C10 (no capture reaches it yet, not counted) */
    }

    r->d[2] = rd32(m, a4 + 0x190u);                                    /* 0x046C12 move.l $190(a4),d2 */
    r->d[4] = rd32(m, a4 + 0x194u);                                    /* 0x046C16 move.l $194(a4),d4 */
    r->d[3] = r->d[2];                                                 /* 0x046C1A move.l d2,d3 */
    r->d[5] = r->d[4];                                                 /* 0x046C1C move.l d4,d5 */
    r->d[2] -= 0x00001000u;                                            /* 0x046C1E subi.l #$1000,d2 */
    r->d[3] += 0x00001000u;                                            /* 0x046C24 addi.l #$1000,d3 */
    r->d[4] -= 0x00002000u;                                            /* 0x046C2A subi.l #$2000,d4 */
    r->d[5] += 0x00003800u;                                            /* 0x046C30 addi.l #$3800,d5 */
    push_long(m, r, 0x046C3Cu);                                        /* 0x046C36 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x046C3C move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u)                                     /* 0x046C3E beq.b $46c70 */
        return -1;                                                     /* 0x046C40..0x046C6E (no capture reaches it yet, not counted) */

l_46C70:
    r->a[0] = a4 + 0x01A8u;                                            /* 0x046C70 lea.l $1a8(a4),a0 */
    push_long(m, r, 0x046C7Au);                                        /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u)                                     /* 0x046C7A beq.b $46c9c */
        return -1;                                                     /* 0x046C7C..0x046C9A (no capture reaches it yet, not counted) */

    r->d[3] = 0x0000002Au;                                             /* 0x046C9C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x198u) != 0u)                                    /* 0x046C9E..0x046CA2 */
        r->d[3] = 0x00000030u;                                         /* 0x046CA4 moveq #$30,d3 */
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0)                            /* 0x046CA6..0x046CAA */
        return -1;                                                     /* 0x046CAC..0x046CB2 (no capture reaches it yet, not counted) */
    r->a[0] = 0x000C1432u;                                             /* 0x046CB4 lea.l $c1432.l,a0 */
    r->d[0] = rd32(m, a4 + 0x190u);                                    /* 0x046CBA movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                    /* 0x046CC0 move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x046CC4 bne.b $46cce */
        push_long(m, r, 0x046CCCu);                                    /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x046CD4u);                                    /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                                             /* 0x046CD4 lea.l $c141a.l,a0 */
    r->d[5] = 0u;                                                      /* 0x046CDA moveq #$0,d5 */
    if (rd8(m, a4 + 0x18Au) != 0u)                                     /* 0x046CDC..0x046CE0 */
        r->d[5] = 1u;                                                  /* 0x046CE2 moveq #$1,d5 */
    r->d[0] = rd32(m, a4 + 0x190u);                                    /* 0x046CE4 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                    /* 0x046CEA move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x046CEE bne.b $46cf8 */
        push_long(m, r, 0x046CF6u);                                    /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                        /* 0x046CF8 addi.l #$100,d2 */
        push_long(m, r, 0x046D04u);                                    /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]);                           /* 0x046D04 movem.w d0-d1,$18c(a4) */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);                             /* 0x046D0A move.b d4,$18b(a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x182u));                 /* 0x046D0E move.w $182(a4),d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0)                                /* 0x046D12 bmi */
        return -1;                                                     /* 0x046D42 (no capture reaches it yet, not counted) */
    r->a[0] = a4 + 0x01A8u;                                            /* 0x046D14 lea.l $1a8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu);        /* 0x046D18 movem.w $18c(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);                                    /* 0x046D1E movem.l $190(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u)                                                 /* 0x046D24..0x046D26 */
        return Gl_0306E6(m, r);                                        /* 0x046D28 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                       /* 0x046D2E swap d2 */
    r->d[2] = set_word(r->d[2], 0x0002u);                              /* 0x046D30 move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 0x0006u);                              /* 0x046D34 move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x18Bu);           /* 0x046D38 move.b $18b(a4),d4 */
    return Gl_030446(m, r);                                            /* 0x046D3C jmp $30446.l */
}

int Gl_046944(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t t1 = (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u);               /* 0x046944 subq.w #$1,$1ac(a4) */
    uint16_t t2;

    wr16(m, a4 + 0x1ACu, t1);
    if ((int16_t)t1 >= 0)                                              /* 0x046948 bpl.w $46b56 */
        return sub_46B56(m, r);

    t2 = (uint16_t)(rd16(m, a4 + 0x1AEu) - 1u);                        /* 0x04694C subq.w #$1,$1ae(a4) */
    wr16(m, a4 + 0x1AEu, t2);
    if ((int16_t)t2 >= 0) {                                            /* 0x046950 bmi.b $469b8 */
        int16_t d0s = (int16_t)(rd16(m, a5 - 0x5CF0u) + 2u);           /* 0x046952..0x046956 */
        uint32_t d0l, d1l;
        uint8_t d2b, d5b;

        d0s = (int16_t)((d0s >> 2));                                   /* 0x046958 asr.w #$2,d0 */
        d0s = (int16_t)(-d0s + 8);                                     /* 0x04695A..0x04695C */
        r->d[0] = set_word(r->d[0], (uint16_t)d0s);
        wr16(m, a4 + 0x1ACu, (uint16_t)d0s);                           /* 0x046960 move.w d0,$1ac(a4) */

        if ((rd8(m, a4 + 0x1AFu) & 1u) == 0u) {                        /* 0x046964..0x04696A */
            d0l = 0x00000F00u;                                         /* 0x04696C */
            d1l = 0xFFFFCF00u;                                         /* 0x046972 */
            d2b = 0xE4u;                                               /* 0x046978 */
        } else {
            d0l = 0x00000C00u;                                         /* 0x04697E */
            d1l = 0xFFFFC600u;                                         /* 0x046984 */
            d2b = 0xDCu;                                               /* 0x04698A */
        }
        r->d[0] = d0l;
        r->d[1] = d1l;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

        if (rd8(m, a4 + 0x18Au) == 0u) {                               /* 0x04698E..0x046992 */
            r->d[0] = d0l + rd32(m, a4 + 0x190u);                      /* 0x046994 add.l $190(a4),d0 */
            r->d[1] = d1l + rd32(m, a4 + 0x194u);                      /* 0x046998 add.l $194(a4),d1 */
            r->d[4] = 0u;                                              /* 0x04699C moveq #$0,d4 */
            d5b = (uint8_t)(((int8_t)rd8(m, a5 - 0x7F0Au)) >> 3);      /* 0x04699E..0x0469A2 */
            d5b = (uint8_t)((d5b & 0xFCu) + d2b);                      /* 0x0469A4..0x0469A8 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
            r->a[0] = a4 + 0x0008u;                                    /* 0x0469AA lea.l $8(a4),a0 */
            push_long(m, r, 0x000469B4u);                              /* 0x0469AE jsr $3c830.l */
            if (sub_3C830(m, r) < 0)
                return -1;
            return sub_46B56(m, r);                                    /* 0x0469B4 bra.w $46b56 */
        }
    }

    wr32(m, a4 + 0x184u, 0x00046B56u);                                 /* 0x0469B8 move.l #$46b56,$184(a4) */
    wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~1u));  /* 0x0469C0 bclr.b #$0,$6c(a4) */
    return sub_46B56(m, r);                                            /* 0x0469C6 bra.w $46b56 */
}

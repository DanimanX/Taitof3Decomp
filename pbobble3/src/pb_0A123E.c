/* ROM 0x0A123E: idle/demo-continue timer check; advances counters and either triggers round transition or tail-jumps to Pb_0A1362 / Pb_0A12E2. */
#include "pb_auto.h"

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l,a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0,d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0,d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f,d2 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 lea.l -$1b54(a5),a2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 move.b (a2,d3.w),d4 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC clr.b (a2,d3.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5),a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486,(a2)+ */
            wr8(m, a2 + 2u, d4b);                   /* 0x003ED8 move.b d4,(a2)+ */
            wr8(m, a2 + 3u, 0u);                    /* 0x003EDA move.b #$0,(a2)+ */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5),a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382,(a2)+ */
            wr8(m, a2 + 2u, d4b);                   /* 0x003EEA move.b d4,(a2)+ */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1,d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 dbra d2,$3ec2 */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 move.w d1,$480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+,d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
    return 0;
}

/* partial 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7),d0 */
    r->a[1] = a1;                                   /* 0x003E08 lea.l $c00000.l,a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = rd8(m, a0++);                             /* 0x003E1C..0x003E1E */
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        /* 0x003E42 */
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    default:
        /* 0x003EAA (no capture reaches it yet, not counted) */
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1,$480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l,-(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7),a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

/* ROM 0x08C84A: clear dirty bit 6 of A5+0x2EDC and clear tilemap layers 0 and 1 via Pb_08BDB8. */
static int sub_08C84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = a5 + 0x2EDCu;
    uint16_t d0w = 0x0006u;
    int rc;

    r->a[7] = save_sp;                              /* 0x08C84A movem.l d0-d1/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    /* 0x08C84E..0x08C862 clear bit 6 of (A5+0x2EDC) */
    wr8(m, a0 + (d0w >> 3), (uint8_t)(rd8(m, a0 + (d0w >> 3)) & ~(1u << (d0w & 7u))));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C864 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    push_word(m, r, 0x00E7u);                       /* 0x08C868 */
    push_word(m, r, 0x0000u);                       /* 0x08C86C */
    push_word(m, r, 0x0000u);                       /* 0x08C870 */
    push_long(m, r, 0x0008C87Au);                   /* 0x08C874 jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C87A lea.l $6(a7),a7 */

    push_word(m, r, 0x00E7u);                       /* 0x08C87E */
    push_word(m, r, 0x0000u);                       /* 0x08C882 */
    push_word(m, r, 0x0001u);                       /* 0x08C886 */
    push_long(m, r, 0x0008C890u);                   /* 0x08C88A jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C890 lea.l $6(a7),a7 */

    r->a[7] += 4u;                                  /* 0x08C894 rts */
    return 0;
}

int Pb_0A123E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t t;
    int rc;

    t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);      /* 0x0A123E addi.w #$1,$41f7da.l */
    wr16(m, 0x0041F7DAu, t);
    if (t < 0x0064u) {                              /* 0x0A1246..0x0A124E cmpi.w #$64,$41f7da.l ; bcs.w $a1362 */
        return Pb_0A1362(m, r);
    }

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A1252..0x0A125A */
        if (rd8(m, 0x00407954u) == 0u && t < 0x012Cu) { /* 0x0A125C..0x0A1276 */
            return Pb_0A1362(m, r);
        }
    } else {
        /* 0x0A1266 (no capture reaches it yet, not counted) */
        if (rd8(m, 0x00407958u) == 0u && t < 0x012Cu) {
            return Pb_0A1362(m, r);
        }
    }

    wr16(m, 0x0041F780u, (uint16_t)(rd16(m, 0x0041F780u) + 1u)); /* 0x0A127A addi.w #$1,$41f780.l */
    t = (uint16_t)(rd16(m, 0x0041F776u) + 1u);      /* 0x0A1282 addi.w #$1,$41f776.l */
    wr16(m, 0x0041F776u, t);

    if (rd16(m, 0x0040B05Cu) == 0u) {               /* 0x0A128A..0x0A1292 */
        if (t < 5u) {                               /* 0x0A1294..0x0A129C */
            return Pb_0A12E2(m, r);
        }
        wr16(m, 0x0041F776u, 4u);                   /* 0x0A129E move.w #$4,$41f776.l */
    } else {
        if (t < 0x001Eu) {                          /* 0x0A12A8..0x0A12B0 */
            return Pb_0A12E2(m, r);
        }
    }

    push_long(m, r, 0x000A12B6u);                   /* 0x0A12B2 bsr.w $a3122 */
    if ((rc = sub_0A3122(m, r)) < 0) return rc;

    push_long(m, r, 0x000A12BCu);                   /* 0x0A12B6 jsr $8c84a.l */
    if ((rc = sub_08C84A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A12C2u);                   /* 0x0A12BC jsr $8c896.l */
    if ((rc = Pb_08C896(m, r)) < 0) return rc;

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A12C2 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A12C8 clr.w $41f774.l */
    wr16(m, 0x0041F7F2u, 0x00B4u);                  /* 0x0A12CE move.w #$b4,$41f7f2.l */
    wr16(m, 0x0041F772u, 0x001Eu);                  /* 0x0A12D6 move.w #$1e,$41f772.l */
    return Pb_0A1362(m, r);                         /* 0x0A12DE bra.w $a1362 */
}

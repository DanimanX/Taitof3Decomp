/* ROM 0x050510: timed sound-effect task: yields 0x22, 0x14, and 0x28 frames between three calls to 0x096D0A(0x1ED),
 * then deletes itself via 0x000CFE. */
#include "kk_auto.h"

static void kk_096c5c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    r->a[2] = a5 + 0x76A2u;                                          /* 0x096C5C lea.l $76a2(a5),a2 */
    r->d[0] = 0u;                                                    /* 0x096C60 moveq #$0,d0 */
    {
        uint8_t len = rd8(m, r->a[2]);
        r->a[2] += 1u;
        r->d[0] = len;                                               /* 0x096C62 move.b (a2)+,d0 */
    }
    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], (uint8_t)r->d[0]); /* 0x096C64 move.b d0,(a1,d1.w) */
    cnt = (uint16_t)((uint16_t)r->d[0] - 1u);                        /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                       /* 0x096C6A bra.b $96c70 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 1u); /* 0x096C70 addq.w #$1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint16_t)r->d[1] & 0x03FFu); /* 0x096C72 andi.w #$3ff,d1 */
        if (cnt-- == 0u) break;                                      /* 0x096C76 dbra d0,$96c6c */
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[1], rd8(m, r->a[2])); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        r->a[2] += 1u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                   /* 0x096C7A rts */
}

static int kk_096e2c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, idx;
    int16_t vol;

    r->d[0] = 0u;                                                    /* 0x096E2C moveq #$0,d0 */
    r->d[0] = rd8(m, r->a[0]);                                       /* 0x096E2E move.b (a0),d0 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);                        /* 0x096E30 subi.w #$1,d0 */
    d0w = (uint16_t)(d0w << 3);                                      /* 0x096E34 asl.w #$3,d0 */
    d0w = (d0w & 0xFF00u) | (uint8_t)(d0w + rd8(m, r->a[0] + 2u));   /* 0x096E36 add.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    idx = d0w;
    push_long(m, r, a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u); /* 0x096E3A pea.l $7c0e(a5,d0.w*2) */
    push_long(m, r, a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx);      /* 0x096E40 pea.l $7bff(a5,d0.w) */
    if (rd16(m, a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u) != 0u) { /* 0x096E46 tst.w */
        uint8_t b = rd8(m, a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx);   /* 0x096E4E move.b */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 0u) {                                               /* 0x096E54 beq.b $96e6a */
            r->a[2] = a5 + 0x76A2u;                                  /* 0x096E56 lea.l $76a2(a5),a2 */
            wr16(m, r->a[2], 0x058Fu); r->a[2] += 2u;                /* 0x096E5A */
            wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;         /* 0x096E5E */
            wr8(m, r->a[2], rd8(m, r->a[0] + 2u)); r->a[2] += 1u;    /* 0x096E60 */
            wr8(m, r->a[2], (uint8_t)r->d[0]); r->a[2] += 1u;        /* 0x096E64 */
            push_long(m, r, 0x00096E6Au);                            /* 0x096E66 bsr.w $96c5c */
            kk_096c5c(m, r);
        }
    }
    r->a[2] = a5 + 0x76A2u;                                          /* 0x096E6A lea.l $76a2(a5),a2 */
    wr16(m, r->a[2], 0x068Du); r->a[2] += 2u;                        /* 0x096E6E */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;                 /* 0x096E72 */
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u)); r->a[2] += 1u;            /* 0x096E74 */
    wr8(m, r->a[2], rd8(m, r->a[0] + 3u)); r->a[2] += 1u;            /* 0x096E78 */
    wr8(m, r->a[2], rd8(m, r->a[0] + 4u)); r->a[2] += 1u;            /* 0x096E7C */
    push_long(m, r, 0x00096E84u);                                    /* 0x096E80 bsr.w $96c5c */
    kk_096c5c(m, r);

    r->a[2] = a5 + 0x76A2u;                                          /* 0x096E84 lea.l $76a2(a5),a2 */
    wr16(m, r->a[2], 0x068Eu); r->a[2] += 2u;                        /* 0x096E88 */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;                 /* 0x096E8C */
    wr8(m, r->a[2], rd8(m, r->a[0] + 2u)); r->a[2] += 1u;            /* 0x096E8E */
    wr8(m, r->a[2], rd8(m, r->a[0] + 5u)); r->a[2] += 1u;            /* 0x096E92 */
    wr8(m, r->a[2], rd8(m, r->a[0] + 1u)); r->a[2] += 1u;            /* 0x096E96 */
    push_long(m, r, 0x00096E9Eu);                                    /* 0x096E9A bsr.w $96c5c */
    kk_096c5c(m, r);

    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x096E9E movea.l (a7)+,a2 */
    wr8(m, r->a[2], rd8(m, r->a[0] + 5u));                           /* 0x096EA0 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x096EA4 movea.l (a7)+,a2 */
    r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[0] + 6u);       /* 0x096EA6..0x096EAC */
    vol = (int16_t)r->d[0];
    if (vol >= 0) {                                                  /* 0x096EAE bmi.b $96eb8 */
        if (vol == 0) vol = 1;                                       /* 0x096EB0..0x096EB2 */
        r->d[0] = (uint32_t)((int32_t)vol * 0x3C);                   /* 0x096EB4 muls.w #$3c,d0 */
    }
    wr16(m, r->a[2], (uint16_t)r->d[0]);                             /* 0x096EB8 move.w d0,(a2) */
    r->a[7] += 4u;                                                   /* 0x096EBA rts */
    return 0;
}

static int kk_096d0a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (((int8_t)rd8(m, a5 + 0x1398u)) >= 0 &&                       /* 0x096D0A..0x096D0E */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                      /* 0x096D10..0x096D16 */
        r->a[7] += 4u;                                               /* 0x096D18 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                                /* 0x096D1A..0x096D1E */
        r->a[7] += 4u;                                               /* 0x096D20 rts */
        return 0;
    }
    push_long(m, r, r->a[2]);                                        /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, a5 + 0x7620u) == 0u) {                                /* 0x096D26..0x096D2A */
        int16_t id = (int16_t)rd16(m, r->a[7] + 0x1Cu);              /* 0x096D2C move.w $1c(a7),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)id;
        if (id >= 0) {                                               /* 0x096D30 bmi.b $96d66 */
            int16_t max_id = (int16_t)rd16(m, 0x0010DCB8u);          /* 0x096D32 move.w $10dcb8.l,d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)max_id;
            if (id <= max_id) {                                      /* 0x096D38..0x096D3A */
                uint32_t tbl, ptr;
                int16_t off;
                uint8_t cmd;

                r->a[1] = 0x00C00000u;                               /* 0x096D3C lea.l $c00000.l,a1 */
                r->d[1] = (r->d[1] & 0xFFFF0000u) | (rd16(m, r->a[1] + 0x480u) >> 1); /* 0x096D42..0x096D46 */
                tbl = rd32(m, a5 + 0x761Cu);                         /* 0x096D48 movea.l $761c(a5),a0 */
                ptr = rd32(m, tbl + (uint32_t)(int32_t)id * 4u);     /* 0x096D4C movea.l (a0,d0.w*4),a0 */
                r->a[0] = ptr;
                cmd = rd8(m, r->a[0]); r->a[0] += 1u;                /* 0x096D50..0x096D52 */
                r->d[0] = cmd;
                off = (int16_t)rd16(m, 0x00096D6Cu + (uint32_t)cmd * 2u); /* 0x096D54 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)off;
                if (off != 0x00C0) return -1;                        /* other handlers (not counted: impossible, every sound id this file plays is of a kind handled above) */
                push_long(m, r, 0x00096D60u);                        /* 0x096D5C jsr $96d6c(pc,d0.w) */
                if (kk_096e2c(m, r) < 0) return -1;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x096D60 */
                wr16(m, r->a[1] + 0x480u, (uint16_t)r->d[1]);        /* 0x096D62 move.w d1,$480(a1) */
            }
        }
    }

    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x096D66 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x096D6A rts */
    return 0;
}

int Kk_050510(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x050510u: break;
    case 0x050518u: goto L_050518;
    case 0x05052Eu: goto L_05052E;
    case 0x050544u: goto L_050544;
    default: return -1;
    }

    push_word(m, r, 0x0022u);                                        /* 0x050510 move.w #$22,-(a7) */
    push_long(m, r, 0x00050518u);                                    /* 0x050514 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_050518:
    r->a[7] += 2u;                                                   /* 0x050518 addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x05051A move.w #$1ed,-(a7) */
    push_long(m, r, 0x00050524u);                                    /* 0x05051E jsr $96d0a.l */
    if (kk_096d0a(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x050524 addq.l #$2,a7 */
    push_word(m, r, 0x0014u);                                        /* 0x050526 move.w #$14,-(a7) */
    push_long(m, r, 0x0005052Eu);                                    /* 0x05052A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_05052E:
    r->a[7] += 2u;                                                   /* 0x05052E addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x050530 move.w #$1ed,-(a7) */
    push_long(m, r, 0x0005053Au);                                    /* 0x050534 jsr $96d0a.l */
    if (kk_096d0a(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x05053A addq.l #$2,a7 */
    push_word(m, r, 0x0028u);                                        /* 0x05053C move.w #$28,-(a7) */
    push_long(m, r, 0x00050544u);                                    /* 0x050540 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_050544:
    r->a[7] += 2u;                                                   /* 0x050544 addq.l #$2,a7 */
    push_word(m, r, 0x01EDu);                                        /* 0x050546 move.w #$1ed,-(a7) */
    push_long(m, r, 0x00050550u);                                    /* 0x05054A jsr $96d0a.l */
    if (kk_096d0a(m, r) < 0) return -1;
    r->a[7] += 2u;                                                   /* 0x050550 addq.l #$2,a7 */
    push_long(m, r, 0x00050556u);                                    /* 0x050552 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}

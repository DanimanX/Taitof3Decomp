/* ROM 0x0043A4: Initialize round state, spawn HUD/player tasks, fade palette, and dispatch round start. */
#include "kk_auto.h"

/* ROM 0x000C34: deactivate task slots matching arg0 via Kk_000B56, then allocate from front with flags 0xFFFF. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);
    uint32_t sp, a6, d1, a0, tbl;
    uint16_t d0_w;
    int16_t cnt;

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */

    sp = r->a[7];
    a6 = r->a[6];
    d1 = r->d[1];
    d0_w = (uint16_t)r->d[0];
    a0 = r->a[0];

    r->a[7] = sp - 4u;                                             /* 0x000C3E move.l a6,-(a7) */
    wr32(m, r->a[7], a6);
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    r->a[7] -= 4u;                                                 /* 0x000C46 move.l d1,-(a7) */
    wr32(m, r->a[7], d1);
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C4A bra.b $c62 ; 0x000C62 tst.w (a6) ; 0x000C64 beq.b $c78 */
        a6 += 0x200u;                                              /* 0x000C66 lea.l $200(a6),a6 */
        if (a6 >= 0x0040E162u) {                                   /* 0x000C6A cmpa.l #$40e162,a6 ; 0x000C70 bcs.b $c62 */
            /* 0x000C72 (not run in this copy, not counted here: validated in another file) */
            r->d[1] = rd32(m, r->a[7]);                            /* 0x000C72 move.l (a7)+,d1 */
            r->a[6] = rd32(m, r->a[7] + 4u);                       /* 0x000C74 movea.l (a7)+,a6 */
            r->a[7] = sp + 4u;                                     /* 0x000C76 rts */
            return 0;
        }
    }

    r->a[7] -= 2u;                                                 /* 0x000C78 move.w d0,-(a7) */
    wr16(m, r->a[7], d0_w);
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    r->a[7] -= 4u;                                                 /* 0x000C7E move.l a0,-(a7) */
    wr32(m, r->a[7], a0);

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, d0_w);                                             /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    cnt = 0x000E;                                                  /* 0x000C98 move.w #$e,d0 */
    do {
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;
    } while (--cnt != -1);                                         /* 0x000C9E dbra d0,$c9c */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}

/* ROM 0x096C5C: copy length-prefixed sound command packet at A5+0x76A2 into ring buffer at A1. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d0w = rd8(m, a2++);                                   /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        if (d0w-- == 0u) {                                         /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
    }
    r->d[0] = (uint32_t)d0w;                                       /* d0 high word was 0, low ends at 0xFFFF */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
}

/* ROM 0x097068: queue a sound command packet into the 0xC00000 ring buffer (local helper; kk_097068.c reads +18 instead of +0x18). */
static int sKk_097068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t frame = sp - 20u;
    uint16_t d0w, d1w;
    uint32_t a0, a1;

    wr32(m, frame + 0u, r->d[0]);                                  /* 0x097068 movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, frame + 4u, r->d[1]);
    wr32(m, frame + 8u, r->a[0]);
    wr32(m, frame + 12u, r->a[1]);
    wr32(m, frame + 16u, r->a[2]);
    r->a[7] = frame;

    d0w = rd16(m, frame + 0x18u);                                  /* 0x09706C move.w $18(a7),d0 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x097070 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);       /* 0x097074 movea.l (a0,d0.w*4),a0 */
    a0 += 1u;                                                      /* 0x097078 adda.w #$1,a0 */
    d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);                          /* 0x09707C..0x097080 */
    if (rd8(m, a5 + 0x7622u + d0w) != 0u) {                        /* 0x097084..0x09708C */
        a1 = 0x00C00000u;                                          /* 0x09708E lea.l $c00000.l,a1 */
        d1w = rd16(m, a1 + 0x480u) >> 1;                           /* 0x097094..0x097098 */
        if ((int8_t)rd8(m, frame + 0x1Du) < 0) {                   /* 0x09709A..0x09709E */
            wr8(m, frame + 0x1Du, rd8(m, a0 + 1u));                /* 0x0970A0 move.b $1(a0),$1d(a7) */
        }
        if ((int8_t)rd8(m, frame + 0x1Fu) < 0) {                   /* 0x0970A6..0x0970AA */
            wr8(m, frame + 0x1Fu, rd8(m, a0 + 1u));                /* 0x0970AC move.b $1(a0),$1f(a7) */
        }
        wr16(m, a5 + 0x76A2u, 0x0789u);                            /* 0x0970B2..0x0970B6 */
        wr8(m, a5 + 0x76A4u, rd8(m, a0));                          /* 0x0970BA */
        wr8(m, a5 + 0x76A5u, rd8(m, frame + 0x1Du));               /* 0x0970BC */
        wr8(m, a5 + 0x76A6u, rd8(m, frame + 0x1Fu));               /* 0x0970C0 */
        wr8(m, a5 + 0x76A7u, rd8(m, frame + 0x1Bu));               /* 0x0970C4 */
        wr8(m, a5 + 0x76A8u, 0u);                                  /* 0x0970C8 */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = a1;
        push_long(m, r, 0x000970D0u);                              /* 0x0970CC bsr.w $96c5c */
        sKk_096C5C(m, r);
        r->a[7] += 4u;                                             /* rts of 096C5C */
        d1w = (uint16_t)(r->d[1] << 1);                            /* 0x0970D0 add.w d1,d1 */
        wr16(m, a1 + 0x480u, d1w);                                 /* 0x0970D2 move.w d1,$480(a1) */
    }
    r->d[0] = rd32(m, frame + 0u);                                 /* 0x0970D6 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, frame + 4u);
    r->a[0] = rd32(m, frame + 8u);
    r->a[1] = rd32(m, frame + 12u);
    r->a[2] = rd32(m, frame + 16u);
    r->a[7] = sp + 4u;                                             /* 0x0970DA rts */
    return 0;
}

/* ROM 0x096ED4: dispatch a sound stop/cleanup command for table entry arg0. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7];
    uint32_t d0_s = r->d[0], d1_s = r->d[1], d2_s = r->d[2];
    uint32_t a0_s = r->a[0], a1_s = r->a[1], a2_s = r->a[2], a3_s = r->a[3];
    uint16_t d0w, d1w;
    uint32_t a0, a1;
    int16_t disp;

    /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    push_long(m, r, a3_s);
    push_long(m, r, a2_s);
    push_long(m, r, a1_s);
    push_long(m, r, a0_s);
    push_long(m, r, d2_s);
    push_long(m, r, d1_s);
    push_long(m, r, d0_s);

    d0w = rd16(m, r->a[7] + 0x20u);                                /* 0x096ED8 move.w $20(a7),d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l,a1 */
    d1w = rd16(m, a1 + 0x480u) >> 1;                               /* 0x096EE2..0x096EE6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);       /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    d0w = rd8(m, a0++);                                            /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    disp = (int16_t)rd16(m, 0x00096F0Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    r->d[0] = (uint32_t)(uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    {
        uint32_t tgt = (uint32_t)(0x00096F0C + disp);
        if (tgt == 0x00096F16u) {
            uint8_t idx = (uint8_t)(rd8(m, r->a[0]) & 0x7Fu);      /* 0x096F16..0x096F1A */
            uint32_t tbl = a5 + 0x7622u;                           /* 0x096F1E lea.l $7622(a5),a2 */
            uint8_t d2b = rd8(m, tbl + idx);                       /* 0x096F22 move.b (a2,d0.w),d2 */
            if (d2b != 0u) {                                       /* 0x096F26 beq.b $96f4c */
                wr8(m, tbl + idx, 0u);                             /* 0x096F28 clr.b (a2,d0.w) */
                wr16(m, a5 + 0x76A2u, 0x0486u);                    /* 0x096F2C..0x096F30 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F34 */
                wr8(m, a5 + 0x76A5u, 0u);                          /* 0x096F36 */
                push_long(m, r, 0x00096F3Eu);                      /* 0x096F3A bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
                wr16(m, a5 + 0x76A2u, 0x0382u);                    /* 0x096F3E..0x096F42 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F46 */
                push_long(m, r, 0x00096F4Cu);                      /* 0x096F48 bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
            }
            r->a[7] += 4u;                                         /* 0x096F4C rts */
        } else if (tgt == 0x00096F4Eu) {
            /* 0x096F4E (not run in this copy, not counted here: validated in another file) */
            uint16_t idx = (uint16_t)((((int16_t)rd8(m, r->a[0]) - 1) << 3));
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + rd8(m, r->a[0] + 2u)));
            uint32_t p3 = a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u;
            if (rd16(m, p3) != 0u) {
                uint32_t p2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;
                uint8_t b = rd8(m, p2);
                if (b != 0u) {
                    wr16(m, p3, 0u);
                    wr8(m, p2, 0u);
                    wr16(m, a5 + 0x76A2u, 0x058Fu);
                    wr8(m, a5 + 0x76A4u, rd8(m, r->a[0]));
                    wr8(m, a5 + 0x76A5u, rd8(m, r->a[0] + 2u));
                    wr8(m, a5 + 0x76A6u, b);
                    push_long(m, r, 0x00096F88u);
                    sKk_096C5C(m, r);
                    r->a[7] += 4u;
                }
            }
            r->a[7] += 4u;                                         /* 0x096F88 rts */
        } else if (tgt == 0x00096F8Au) {
            /* 0x096F8A (not counted: impossible, the table holds only the handlers above) */
            r->a[7] += 4u;                                         /* 0x096F8A rts */
        } else {
            return -1;
        }
    }

    d1w = (uint16_t)(r->d[1] << 1);                                /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                                     /* 0x096F02 move.w d1,$480(a1) */

    /* 0x096F06 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = d0_s;
    r->d[1] = d1_s;
    r->d[2] = d2_s;
    r->a[0] = a0_s;
    r->a[1] = a1_s;
    r->a[2] = a2_s;
    r->a[3] = a3_s;
    r->a[7] = save_sp + 4u;                                        /* 0x096F0A rts */
    return 0;
}

/* ROM 0x00A8FE: fade palette RAM at 0x626200 + (-0x7EF8)(a5), yielding after first step. */
static int sKk_00A8FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w = 0u;                                             /* 0x00A8FE moveq #$0,d3 */
    uint16_t d4w = 0x000Fu;                                        /* 0x00A900 moveq #$f,d4 */
    uint16_t d5w = 0x001Fu;                                        /* 0x00A902 move.w #$1f,d5 */
    uint32_t a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x00A906..0x00A90C */
    uint16_t d6w = 6u;                                             /* 0x00A910 moveq #$6,d6 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d7w;

    for (;;) {
        d7w = 0x000Fu;                                             /* 0x00A912 moveq #$f,d7 */
        do {
            if ((int16_t)d7w <= (int16_t)d3w) {                    /* 0x00A914 cmp.w d3,d7 ; 0x00A916 bgt.b $a93c */
                d1w = rd16(m, a0);                                 /* 0x00A918 move.w (a0),d1 */
                if (d1w != 0u) {                                   /* 0x00A91A beq.b $a93c */
                    if (d6w == 6u && (int16_t)d7w > 7) {           /* 0x00A91C..0x00A926 */
                        if (d1w != 0x00F0u) {                      /* 0x00A928..0x00A92C */
                            d1w = (uint16_t)(d1w - 0x0101u);       /* 0x00A92E subi.w #$101,d1 */
                            wr16(m, a0, d1w);                      /* 0x00A932 move.w d1,(a0) */
                        }
                    } else {
                        d1w = (uint16_t)(d1w - 0x1111u);           /* 0x00A936 subi.w #$1111,d1 */
                        wr16(m, a0, d1w);                          /* 0x00A93A move.w d1,(a0) */
                    }
                }
            }
            a0 += 2u;                                              /* 0x00A93C addq.w #$2,a0 */
        } while (d7w-- != 0u);                                     /* 0x00A93E dbra d7,$a914 */

        d7w = 0x000Fu;                                             /* 0x00A942 moveq #$f,d7 */
        do {
            if ((int16_t)d7w >= (int16_t)d4w) {                    /* 0x00A944 cmp.w d4,d7 ; 0x00A946 blt.b $a952 */
                d1w = rd16(m, a0);                                 /* 0x00A948 move.w (a0),d1 */
                if (d1w != 0u) {                                   /* 0x00A94A beq.b $a952 */
                    d1w = (uint16_t)(d1w - 0x1111u);               /* 0x00A94C subi.w #$1111,d1 */
                    wr16(m, a0, d1w);                              /* 0x00A950 move.w d1,(a0) */
                }
            }
            a0 += 2u;                                              /* 0x00A952 addq.w #$2,a0 */
        } while (d7w-- != 0u);                                     /* 0x00A954 dbra d7,$a944 */

        if (d6w-- == 0u) {                                         /* 0x00A958 dbra d6,$a912 */
            break;
        }
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = d3w;
    r->d[4] = d4w;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = d6w;
    r->d[7] = d7w;
    r->a[0] = a0;

    push_word(m, r, 1u);                                           /* 0x00A95C move.w #$1,-(a7) */
    push_long(m, r, 0x0000A964u);                                  /* 0x00A960 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x0507C2: round-transition helper up to its first yield at 0x0507DC. */
static int sKk_0507C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, a5 + 0x45ACu) == 2u && rd16(m, a5 + 0x13A4u) > 1u) { /* 0x0507C2..0x0507D0 */
        push_long(m, r, 0x000507D8u);                              /* 0x0507D2 jsr $4ccc4.l */
        r->pc = 0x0004CCC4u;
        if (Kk_04CCC4(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* it waits; the rest is in 0x04CCC4 and 0x0507C2 */
    }
    push_word(m, r, 2u);                                           /* 0x0507D8 move.w #$2,-(a7) */
    push_long(m, r, 0x000507E0u);                                  /* 0x0507DC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* 0x000CBA: remove the tasks with id arg0 (Kk_000B56), then fall through to Kk_000CC4 to start it again. */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));
    push_long(m, r, 0x000CC2u);
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;
    return Kk_000CC4(m, r);
}

int Kk_0043A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00A8FEu: return sKk_00A8FE(m, r);
    case 0x000C34u: { if (sKk_000C34(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    case 0x0043A4u: goto L_0043A4;
    case 0x0043E4u: goto L_0043E4;                                 /* next round: from 0x004C48 */
    case 0x004476u: goto L_004476;
    case 0x0044D2u: goto L_0044D2;                                 /* 0x0507C2 returned */
    case 0x0044DAu: goto L_0044DA;
    case 0x004534u: goto L_004534;
    case 0x004592u: goto L_004592;
    case 0x0045B2u: goto L_0045B2;
    case 0x0045D2u: goto L_0045D2;                                 /* the fade 0x00A8FE returned */
    case 0x004606u: goto L_004606;
    default: return -1;
    }

L_0043A4:
    wr8(m, a5 + 0x139Au, 0u);                                      /* 0x0043A4 sf.b $139a(a5) */
    wr16(m, a5 + 0x13A4u, 0u);                                     /* 0x0043A8 clr.w $13a4(a5) */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x0043AC lea.l $31cc(a5),a0 */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x0043B0 lea.l $33cc(a5),a1 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                  /* 0x0043B4 clr.w $e4(a0) */
    wr16(m, r->a[1] + 0xE4u, 0u);                                  /* 0x0043B8 clr.w $e4(a1) */
    wr16(m, r->a[0] + 0xEAu, 0u);                                  /* 0x0043BC clr.w $ea(a0) */
    wr16(m, r->a[1] + 0xEAu, 0u);                                  /* 0x0043C0 clr.w $ea(a1) */
    wr16(m, r->a[0] + 0xECu, 0u);                                  /* 0x0043C4 clr.w $ec(a0) */
    wr16(m, r->a[1] + 0xECu, 0u);                                  /* 0x0043C8 clr.w $ec(a1) */
    push_word(m, r, 0u);                                           /* 0x0043CC move.w #$0,-(a7) */
    push_word(m, r, 0x60u);                                        /* 0x0043D0 move.w #$60,-(a7) */
    push_word(m, r, 0x28u);                                        /* 0x0043D4 move.w #$28,-(a7) */
    push_word(m, r, rd16(m, a5 + 0x13ACu));                        /* 0x0043D8 move.w $13ac(a5),-(a7) */
    push_long(m, r, 0x000043E2u);                                  /* 0x0043DC jsr $97068.l */
    if (sKk_097068(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                                 /* 0x0043E2 addq.l #$8,a7 */

L_0043E4:
    wr16(m, a5 + 0x13A4u, (uint16_t)(rd16(m, a5 + 0x13A4u) + 1u)); /* 0x0043E4 addq.w #$1,$13a4(a5) */
    wr8(m, a5 + 0x13A2u, 0u);                                      /* 0x0043E8 sf.b $13a2(a5) */
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x0043EC sf.b -$7ea0(a5) */
    if (rd16(m, a5 + 0x13A4u) != 1u || rd8(m, a5 + 0x45B6u) != 0u) { /* 0x0043F0..0x0043FC */
        wr16(m, a5 + 0x13A8u, 0u);                                 /* 0x0043FE clr.w $13a8(a5) */
        r->d[0] = rd32(m, a5 + 0x13C2u);                           /* 0x004402 move.l $13c2(a5),d0 */
        wr16(m, a5 - 0x1E90u, (uint16_t)r->d[0]);                  /* 0x004406 move.w d0,-$1e90(a5) */
        r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);               /* 0x00440A swap d0 */
        wr16(m, a5 - 0x1E96u, (uint16_t)r->d[0]);                  /* 0x00440C move.w d0,-$1e96(a5) */
    }
    if (rd16(m, a5 + 0x13A4u) == 1u) {                             /* 0x004410..0x004416 */
        goto L_004536;
    }
    /* second and later rounds: rebuild the playfield */
    r->a[0] = 0x610000u;                                           /* 0x00441A lea.l $610000.l,a0 */
    r->d[0] = set_word(r->d[0], 0x01FFu);                          /* 0x004420 move.w #$1ff,d0 */
    do {
        wr32(m, r->a[0], 0u);                                      /* 0x004424 clr.l (a0)+ */
        r->a[0] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);                        /* 0x004426 dbra d0,$4424 */
    push_long(m, r, 0x00442Eu);                                    /* 0x00442A jsr $268e.w: scroll registers */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x004432u);                                    /* 0x00442E jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x0003D5E0u);                                  /* 0x004432 move.l #$3d5e0,-(a7) */
    push_word(m, r, 3u);                                           /* 0x004438 move.w #$3,-(a7) */
    push_long(m, r, 0x004440u);                                    /* 0x00443C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x004440 addq.l #$6,a7 */
    push_long(m, r, 0x0003D45Eu);                                  /* 0x004442 move.l #$3d45e,-(a7) */
    push_word(m, r, 3u);                                           /* 0x004448 move.w #$3,-(a7) */
    push_long(m, r, 0x004450u);                                    /* 0x00444C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x004450 addq.l #$6,a7 */
    push_word(m, r, 0x0Bu);                                        /* 0x004452 move.w #$b,-(a7) */
    push_long(m, r, 0x00445Au);                                    /* 0x004456 jsr $cba.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 2u;                                                 /* 0x00445A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {                    /* 0x00445C btst.b #$2,$3161(a5) ; 0x004462 beq.b $446e */
        push_word(m, r, 0x65u);                                    /* 0x004464 move.w #$65,-(a7) */
        push_long(m, r, 0x00446Cu);                                /* 0x004468 jsr $cba.w */
        if (restart_task(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x00446C addq.l #$2,a7 */
    }
    push_word(m, r, 1u);                                           /* 0x00446E move.w #$1,-(a7) */
    push_long(m, r, 0x004476u);                                    /* 0x004472 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_004476:
    r->a[7] += 2u;                                                 /* 0x004476 addq.l #$2,a7 */
    {
        uint32_t p = a5 + 0x31CCu;                                 /* 0x004478 lea.l $31cc(a5),a0 */
        uint16_t d0w = 0x00DFu;                                    /* 0x00447C move.w #$df,d0 */
        do {
            wr8(m, p++, 0u);                                       /* 0x004480 clr.b (a0)+ */
        } while (d0w-- != 0u);                                     /* 0x004482 dbra d0,$4480 */

        p = a5 + 0x33CCu;                                          /* 0x004486 lea.l $33cc(a5),a0 */
        d0w = 0x00DFu;                                             /* 0x00448A move.w #$df,d0 */
        do {
            wr8(m, p++, 0u);                                       /* 0x00448E clr.b (a0)+ */
        } while (d0w-- != 0u);                                     /* 0x004490 dbra d0,$448e */
        r->a[0] = p;
        r->d[0] = set_word(r->d[0], d0w);
    }
    wr16(m, a5 + 0x3948u, 0u);                                     /* 0x004494 clr.w $3948(a5) */
    wr16(m, a5 + 0x39B4u, 0u);                                     /* 0x004498 clr.w $39b4(a5) */
    push_long(m, r, 0x000044A2u);                                  /* 0x00449C jsr $80bac.l */
    if (Kk_080BAC(m, r) < 0) {
        return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x0044A2 move.w d0,d1 */
    r->a[2] = a5 + 0x31CCu;                                        /* 0x0044A4 lea.l $31cc(a5),a2 */
    wr16(m, r->a[2] + 4u, (uint16_t)((uint16_t)r->d[1] + 0x50u));  /* 0x0044A8..0x0044AC */
    push_long(m, r, 0x000044B8u);                                  /* 0x0044B2 jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) {
        return -1;
    }
    r->a[2] = a5 + 0x33CCu;                                        /* 0x0044B8 lea.l $33cc(a5),a2 */
    wr16(m, r->a[2] + 4u, (uint16_t)((uint16_t)r->d[1] - 0x50u));  /* 0x0044BC..0x0044C0 */
    push_long(m, r, 0x000044CCu);                                  /* 0x0044C6 jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000044D2u);                                  /* 0x0044CC jsr $507c2.l */
    return sKk_0507C2(m, r);

L_0044D2:
    push_word(m, r, 1u);                                           /* 0x0044D2 move.w #$1,-(a7) */
    push_long(m, r, 0x0044DAu);                                    /* 0x0044D6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0044DA:
    r->a[7] += 2u;                                                 /* 0x0044DA addq.l #$2,a7 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x0044DC lea.l $31cc(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);   /* 0x0044E0 move.b $e8(a0),d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE9u);   /* 0x0044E4 move.b $e9(a0),d1 */
    r->sr = (r->sr & ~0x0004u) | ((r->d[1] & 0xFFu) == 0u ? 0x0004u : 0u);
    push_long(m, r, 0x000044ECu);                                  /* 0x0044E8 jsr $5028(pc) */
    if (Kk_005028(m, r) < 0) {
        return -1;
    }
    r->a[0] = a5 + 0x33CCu;                                        /* 0x0044EC lea.l $33cc(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);   /* 0x0044F0 move.b $e8(a0),d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE9u);   /* 0x0044F4 move.b $e9(a0),d1 */
    r->sr = (r->sr & ~0x0004u) | ((r->d[1] & 0xFFu) == 0u ? 0x0004u : 0u);
    push_long(m, r, 0x000044FCu);                                  /* 0x0044F8 jsr $5028(pc) */
    if (Kk_005028(m, r) < 0) {
        return -1;
    }
    if (rd8(m, a5 + 0x13CBu) == 0u) {                              /* 0x0044FC..0x004500 */
        push_word(m, r, 0x0Eu);                                    /* 0x004502 move.w #$e,-(a7) */
        push_long(m, r, 0x0000450Au);                              /* 0x004506 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x00450A addq.l #$2,a7 */
    }
    push_long(m, r, 0x004131CCu);                                  /* 0x00450C move.l #$4131cc,-(a7) */
    push_word(m, r, 6u);                                           /* 0x004512 move.w #$6,-(a7) */
    push_long(m, r, 0x0000451Au);                                  /* 0x004516 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00451A addq.l #$6,a7 */
    push_long(m, r, 0x004133CCu);                                  /* 0x00451C move.l #$4133cc,-(a7) */
    push_word(m, r, 7u);                                           /* 0x004522 move.w #$7,-(a7) */
    push_long(m, r, 0x0000452Au);                                  /* 0x004526 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00452A addq.l #$6,a7 */
    push_word(m, r, 1u);                                           /* 0x00452C move.w #$1,-(a7) */
    push_long(m, r, 0x00004534u);                                  /* 0x004530 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_004534:
    r->a[7] += 2u;                                                 /* 0x004534 addq.l #$2,a7 */
L_004536:
    push_word(m, r, 0x3Eu);                                        /* 0x004536 move.w #$3e,-(a7) */
    push_long(m, r, 0x0000453Eu);                                  /* 0x00453A jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x00453E addq.l #$2,a7 */
    push_word(m, r, 8u);                                           /* 0x004540 move.w #$8,-(a7) */
    push_long(m, r, 0x00004548u);                                  /* 0x004544 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x004548 addq.l #$2,a7 */
    push_word(m, r, 0x4Bu);                                        /* 0x00454A move.w #$4b,-(a7) */
    push_long(m, r, 0x00004552u);                                  /* 0x00454E jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x004552 addq.l #$2,a7 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x004554 lea.l $31cc(a5),a0 */
    if (rd8(m, r->a[0] + 0xE8u) == 7u) {                           /* 0x004558..0x00455E */
        goto L_00456C;
    }
    r->a[0] = a5 + 0x33CCu;                                        /* 0x004560 lea.l $33cc(a5),a0 */
    if (rd8(m, r->a[0] + 0xE8u) == 7u) {                           /* 0x004564..0x00456A */
        goto L_00456C;
    }
    goto L_004576;
L_00456C:
    push_word(m, r, 0x60u);                                        /* 0x00456C move.w #$60,-(a7) */
    push_long(m, r, 0x00004574u);                                  /* 0x004570 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x004574 addq.l #$2,a7 */
L_004576:
    if (rd16(m, a5 + 0x13A4u) == 1u) {                             /* 0x004576..0x00457C */
        push_word(m, r, rd16(m, a5 + 0x13ACu));                    /* 0x00457E move.w $13ac(a5),-(a7) */
        push_long(m, r, 0x00004588u);                              /* 0x004582 jsr $96ed4.l */
        if (sKk_096ED4(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x004588 addq.l #$2,a7 */
    }
    push_word(m, r, 0x0Au);                                        /* 0x00458A move.w #$a,-(a7) */
    push_long(m, r, 0x00004592u);                                  /* 0x00458E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_004592:
    r->a[7] += 2u;                                                 /* 0x004592 addq.l #$2,a7 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x004594 lea.l $31cc(a5),a0 */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x004598 lea.l $33cc(a5),a1 */
    if (rd16(m, a5 + 0x13A4u) == 1u && rd8(m, a5 + 0x45B6u) == 0u) { /* 0x00459C..0x0045A8 */
        push_word(m, r, 0x28u);                                    /* 0x0045AA move.w #$28,-(a7) */
        push_long(m, r, 0x000045B2u);                              /* 0x0045AE jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    push_long(m, r, r->a[1]);                                      /* 0x0045C8 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x000045D2u);                                  /* 0x0045CC jsr $a8fe.l */
    return sKk_00A8FE(m, r);

L_0045B2:
    r->a[7] += 2u;                                                 /* 0x0045B2 addq.l #$2,a7 */
    wr16(m, a5 + 0x13A8u, 0u);                                     /* 0x0045B4 clr.w $13a8(a5) */
    r->d[0] = rd32(m, a5 + 0x13C2u);                               /* 0x0045B8 move.l $13c2(a5),d0 */
    wr16(m, a5 - 0x1E90u, (uint16_t)r->d[0]);                      /* 0x0045BC move.w d0,-$1e90(a5) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x0045C0 swap d0 */
    wr16(m, a5 - 0x1E96u, (uint16_t)r->d[0]);                      /* 0x0045C2 move.w d0,-$1e96(a5) */
    goto L_0045D6;                                                 /* 0x0045C6 bra.b $45d6 */

L_0045D2:
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x0045D2 movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
L_0045D6:
    wr16(m, r->a[0] + 0x58u, 0u);                                  /* 0x0045D6 clr.w $58(a0) */
    wr16(m, r->a[1] + 0x58u, 0u);                                  /* 0x0045DA clr.w $58(a1) */
    wr16(m, r->a[0] + 0x60u, 0x64u);                               /* 0x0045DE move.w #$64,$60(a0) */
    wr16(m, r->a[1] + 0x60u, 0x64u);                               /* 0x0045E4 move.w #$64,$60(a1) */
    push_long(m, r, 0x000045F0u - 2u);                             /* 0x0045EA jsr $4fb0(pc) */
    if (Kk_004FB0(m, r) < 0) {
        return -1;
    }
    if (rd16(m, a5 + 0x45ACu) == 0x0Bu && rd16(m, a5 + 0x13A6u) == 0x0Cu) { /* 0x0045EE..0x0045FC */
        /* 0x0045FE */
        push_word(m, r, 1u);                                       /* 0x0045FE move.w #$1,-(a7) */
        push_long(m, r, 0x00004606u);                              /* 0x004602 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    goto L_00460E;

L_004606:
    r->a[7] += 2u;                                                 /* 0x004606 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x75E8u) == 0u) {                              /* 0x004608..0x00460C */
        push_word(m, r, 1u);                                       /* 0x0045FE move.w #$1,-(a7) */
        push_long(m, r, 0x00004606u);                              /* 0x004602 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

L_00460E:
    {
        uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x13A4u) + 2u);     /* 0x00460E..0x004612 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, r->d[0]);                                  /* 0x004614 move.l d0,-(a7) */
        push_word(m, r, 0x18u);                                    /* 0x004616 move.w #$18,-(a7) */
        push_long(m, r, 0x0000461Eu);                              /* 0x00461A jsr $cdc.w */
        if (Kk_000CDC(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x00461E addq.l #$6,a7 */
    }
    if (rd16(m, a5 + 0x13A4u) == 3u) {                             /* 0x004620..0x004626 */
        r->pc = 0x004660u;
        return 0;
    }
    if (rd16(m, a5 + 0x13A4u) == 4u) {                             /* 0x004628..0x00462E */
        r->pc = 0x004690u;
        return 0;
    }
    r->pc = 0x004630u;
    return 0;
}

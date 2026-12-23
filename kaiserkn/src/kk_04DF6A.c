/* ROM 0x04DF6A: three stage objects (record A6 = -$8(a2), handler -$c(a2)): 0x04DF6A / 0x04DFA6 swings between $e(a6) and $10(a6) (from 0x04E000 on: turn round), 0x04E018 / 0x04E026 keeps still, 0x04E042 / 0x04E07E jumps to random places */
#include "kk_auto.h"

/* ROM 0x04DC16: compute camera-relative screen (D2, D3) from object (A6+0, A6+2) with parallax or scroll layer. */
static int helper_04DC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1w, d2w, d3w;
    uint8_t idx;
    int32_t prod;

    r->d[1] &= 0xFFFF0000u;                                        /* 0x04DC16 clr.w d1 */
    idx = rd8(m, a6 + 5u);                                         /* 0x04DC18 move.b $5(a6),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6));           /* add.w (a6),d2 */
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a6 + 2u));      /* add.w $2(a6),d3 */

    if ((idx & 0x80u) != 0u) {                                     /* 0x04DC1C bpl.b $4dc58 */
        uint8_t layer = rd8(m, a6 + 4u);                           /* 0x04DC1E move.b $4(a6),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | layer;
        switch (layer) {                                           /* 0x04DC22 jmp ([$5dc06,pc,d1.w*4]) */
        case 0u:
        case 2u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));         /* 0x04DC2E sub.w -$7ec4(a5),d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));         /* 0x04DC32 sub.w -$7ecc(a5),d3 */
            break;
        case 1u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7ED4u));         /* 0x04DC3E sub.w -$7ed4(a5),d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EDCu));         /* 0x04DC42 sub.w -$7edc(a5),d3 */
            break;
        case 3u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EB4u));         /* 0x04DC4E sub.w -$7eb4(a5),d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EBCu));         /* 0x04DC52 sub.w -$7ebc(a5),d3 */
            break;
        default:
            return -1;
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x04DC5E subi.w #$a0,d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x04DC62 sub.w -$7ec4(a5),d2 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04DC66 muls.w */
    prod <<= 4;                                                    /* 0x04DC6C asl.l #$4,d2 */
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);     /* 0x04DC6E swap d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04DC70 addi.w #$a0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04DC74 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x04DC78 rts */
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

    d1w = rd16(m, a2 + 4u);                                        /* 0x04DBA8 move.w $4(a2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE moveq #0,d0 ; move.b (a6,d1.w),d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6),d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0,-(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l,a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0,d0.w*8),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0,d0.w*8]),d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8,d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 lsl.w #4,d0 ; add.w d1,d0 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA cmp.w d0,d2 ; ble */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 cmp.w d1,d2 ; bge */
            /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DBE6 move.w (a7)+,d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    if ((int16_t)d2w <= (int16_t)d1w) {                            /* 0x04DBEC..0x04DBEE cmp.w d1,d2 ; ble */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DC02 */
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);                  /* 0x04DBF0..0x04DBF4 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d2w >= (int16_t)d0w) {                            /* 0x04DBF8..0x04DBFA cmp.w d0,d2 ; bge */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                 /* 0x04DBFC move.w (a7)+,d0 */
    r->a[7] += 2u;
    return Kk_003E3C(m, r);                                        /* 0x04DBFE jmp $3e3c.w */
}

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0,d0 ; sub.l a6,d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0,(a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0),$4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0,d0 ; sub.l a6,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

/* ROM 0x04DAF6: step animation frame timer at A2+4 (and advance/loop cursor). */
static int helper_04DAF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DAF6 lea.l $4(a2),a1 */
    uint32_t a6 = r->a[6];
    uint16_t w, d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    w = rd16(m, a1 + 2u);                                          /* 0x04DAFA tst.w $2(a1) */
    if (w != 0u) {                                                 /* 0x04DAFE bne.b $4db24 */
        /* 0x04DB24 */
        wr16(m, a1 + 2u, (uint16_t)(w - 1u));
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);                           /* 0x04DB00 subq.b #$1,$4(a1) */
    wr8(m, a1 + 4u, b);
    if (b != 0u) {                                                 /* 0x04DB04 bne.b $4db22 */
        r->a[7] += 4u;                                             /* 0x04DB22 rts */
        return 0;
    }
    d0w = rd16(m, a1);                                             /* 0x04DB06 move.w (a1),d0 */
    d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);                 /* 0x04DB08 move.w $2(a6,d0.w),d1 */
    if ((d1w & 0x8000u) != 0u) {                                   /* 0x04DB0C bpl.b $4db16 */
        d1w = (uint16_t)(d1w + d1w);                               /* 0x04DB0E add.w d1,d1 */
        d0w = (uint16_t)(d0w + d1w);                               /* 0x04DB10 add.w d1,d0 */
        d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);             /* 0x04DB12 move.w $2(a6,d0.w),d1 */
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);                /* 0x04DB16 ext.w d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));                       /* 0x04DB18 move.b d1,$4(a1) */
    d0w = (uint16_t)(d0w + 2u);                                    /* 0x04DB1C addq.w #$2,d0 */
    wr16(m, a1, d0w);                                              /* 0x04DB1E move.w d0,(a1) */
    r->d[0] = 0u;                                                  /* 0x04DB20 moveq #0,d0 */
    r->a[7] += 4u;                                                 /* 0x04DB22 rts */
    return 0;
}



/* The code itself: 1 = left at a wait (jsr $a86), 0 = left with an rts. */
static int run(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0004DF6Au: goto L_04DF6A;
    case 0x0004DFA6u: goto L_04DFA6;
    case 0x0004DFFAu: goto L_04DFFA;
    case 0x0004E018u: goto L_04E018;
    case 0x0004E026u: goto L_04E026;
    case 0x0004E042u: goto L_04E042;
    case 0x0004E07Eu: goto L_04E07E;
    default: return -1;
    }
L_04DF6A:
    wr16(m, r->a[2] - 0x4u, 0x0014u);                                   /* 0x04DF6A move.w #$14,-$4(a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004DFA6u);                               /* 0x04DF70 move.l #$4dfa6,-$c(a2) */
    push_long(m, r, 0x0004DF7Cu); if (helper_04DAD0(m, r) < 0) return -1; /* 0x04DF78 jsr $4dad0(pc) */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6]));                      /* 0x04DF7C move.w (a6),d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xEu));               /* 0x04DF7E move.w $e(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x10u));              /* 0x04DF82 move.w $10(a6),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x04DF86 sub.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2])); /* 0x04DF88 sub.w d2,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));    /* 0x04DF8A asl.w #4,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 4));    /* 0x04DF8C asl.w #4,d1 */
    wr16(m, r->a[2] + 0xEu, (uint16_t)r->d[0]);                         /* 0x04DF8E move.w d0,$e(a2) */
    wr16(m, r->a[2] + 0x10u, (uint16_t)r->d[1]);                        /* 0x04DF92 move.w d1,$10(a2) */
    wr16(m, r->a[2] + 0xAu, rd16(m, r->a[6] + 0x12u));                  /* 0x04DF96 move.w $12(a6),$a(a2) */
    wr16(m, r->a[2] + 0x12u, 0u);                                       /* 0x04DF9C clr.w $12(a2) */
    wr16(m, r->a[2] + 0xCu, 0u);                                        /* 0x04DFA0 clr.w $c(a2) */
    goto L_04DFB2;                                                      /* 0x04DFA4 bra $4dfb2 */
L_04DFA6:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                  /* 0x04DFA6 movea.l -$8(a2),a6 */
    r->a[4] = r->a[6];                                                  /* 0x04DFAA movea.l a6,a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04DFAC adda.w (a2),a4 */
    push_long(m, r, 0x0004DFB2u); { const int rc = Kk_04DC7C(m, r); if (rc != 0) return rc; }   /* 0x04DFAE jsr $4dc7c(pc) */
L_04DFB2:
    r->d[2] = 0u;                                                       /* 0x04DFB2 moveq #$0,d2 */
    r->d[3] = 0u;                                                       /* 0x04DFB4 moveq #$0,d3 */
    r->d[4] = 0u;                                                       /* 0x04DFB6 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 0x8u));               /* 0x04DFB8 move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04DFBC move.w $a(a6),d5 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) goto L_04E008;       /* 0x04DFC0 btst #0,$13a9(a5); 0x04DFC6 bne $4e008 */
    push_long(m, r, 0x0004DFCEu); if (helper_04DAF6(m, r) < 0) return -1; /* 0x04DFCA jsr $4daf6(pc) */
    if (rd16(m, r->a[2] + 0x6u) != 0u) goto L_04E008;                   /* 0x04DFCE tst.w $6(a2); 0x04DFD2 bne $4e008 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xCu));               /* 0x04DFD4 move.w $c(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0xAu))); /* 0x04DFD8 add.w $a(a2),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0xEu));               /* 0x04DFDC move.w $e(a2),d1 */
    if ((int16_t)r->d[0] > (int16_t)r->d[1]) goto L_04DFF2;             /* 0x04DFE0 cmp.w d1,d0; 0x04DFE2 bgt $4dff2 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x10u));              /* 0x04DFE4 move.w $10(a2),d1 */
    if ((int16_t)r->d[0] < (int16_t)r->d[1]) goto L_04DFF2;             /* 0x04DFE8 cmp.w d1,d0; 0x04DFEA blt $4dff2 */
    wr16(m, r->a[2] + 0xCu, (uint16_t)r->d[0]);                         /* 0x04DFEC move.w d0,$c(a2) */
    goto L_04E008;                                                      /* 0x04DFF0 bra $4e008 */
L_04DFF2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x14u));              /* 0x04DFF2 move.w $14(a6),d0 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) ^ (uint16_t)r->d[0])); /* 0x04DFF6 eor.w d0,$12(a2) */
L_04DFFA:
    wr16(m, r->a[2] + 0x6u, rd16(m, r->a[6] + 0x16u));                  /* 0x04DFFA move.w $16(a6),$6(a2) */
    wr16(m, r->a[2] + 0xAu, (uint16_t)(0u - rd16(m, r->a[2] + 0xAu)));  /* 0x04E000 neg.w $a(a2) */
    wr16(m, r->a[2] + 0xCu, (uint16_t)r->d[1]);                         /* 0x04E004 move.w d1,$c(a2) */
L_04E008:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x12u));              /* 0x04E008 move.w $12(a2),d0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ (uint16_t)r->d[0])); /* 0x04E00C eor.w d0,d5 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xCu));               /* 0x04E00E move.w $c(a2),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 4));     /* 0x04E012 asr.w #4,d2 */
    return helper_04DBA4(m, r);                                           /* 0x04E014 bra $4dba4 */
L_04E018:
    wr32(m, r->a[2] - 0xCu, 0x0004E026u);                               /* 0x04E018 move.l #$4e026,-$c(a2) */
    push_long(m, r, 0x0004E024u); if (helper_04DAD0(m, r) < 0) return -1; /* 0x04E020 jsr $4dad0(pc) */
    goto L_04E008;                                                      /* 0x04E024 bra $4e008 */
L_04E026:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                  /* 0x04E026 movea.l -$8(a2),a6 */
    r->a[4] = r->a[6];                                                  /* 0x04E02A movea.l a6,a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04E02C adda.w (a2),a4 */
    push_long(m, r, 0x0004E032u); { const int rc = Kk_04DC7C(m, r); if (rc != 0) return rc; }   /* 0x04E02E jsr $4dc7c(pc) */
    r->d[2] = 0u;                                                       /* 0x04E032 moveq #$0,d2 */
    r->d[3] = 0u;                                                       /* 0x04E034 moveq #$0,d3 */
    r->d[4] = 0u;                                                       /* 0x04E036 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 0x8u));               /* 0x04E038 move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04E03C move.w $a(a6),d5 */
    goto L_04E008;                                                      /* 0x04E040 bra $4e008 */
L_04E042:
    wr16(m, r->a[2] - 0x4u, 0x0010u);                                   /* 0x04E042 move.w #$10,-$4(a2) */
    wr32(m, r->a[2] - 0xCu, 0x0004E07Eu);                               /* 0x04E048 move.l #$4e07e,-$c(a2) */
    push_long(m, r, 0x0004E054u); if (helper_04DAD0(m, r) < 0) return -1; /* 0x04E050 jsr $4dad0(pc) */
L_04E054:
    push_long(m, r, 0x0004E058u); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x04E054 jsr $1ffa.w */
    r->d[1] = (r->d[0] >> 3) & 0x1Fu;                                   /* 0x04E058 bfextu d0{24:5},d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0010u)); /* 0x04E05C subi.w #$10,d1 */
    wr16(m, r->a[2] + 0xCu, (uint16_t)r->d[1]);                         /* 0x04E060 move.w d1,$c(a2) */
    r->d[1] = (r->d[0] >> 10) & 0x3Fu;                                  /* 0x04E064 bfextu d0{16:6},d1 */
    wr16(m, r->a[2] + 0xEu, (uint16_t)r->d[1]);                         /* 0x04E068 move.w d1,$e(a2) */
    push_long(m, r, 0x0004E070u); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x04E06C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x1F0Fu)); /* 0x04E070 andi.w #$1f0f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x2010u)); /* 0x04E074 addi.w #$2010,d0 */
    wr16(m, r->a[2] + 0xAu, (uint16_t)r->d[0]);                         /* 0x04E078 move.w d0,$a(a2) */
    r->a[7] += 4u; return 0;                                            /* 0x04E07C rts */
L_04E07E:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                  /* 0x04E07E movea.l -$8(a2),a6 */
    r->a[4] = r->a[6];                                                  /* 0x04E082 movea.l a6,a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04E084 adda.w (a2),a4 */
    push_long(m, r, 0x0004E08Au); { const int rc = Kk_04DC7C(m, r); if (rc != 0) return rc; }   /* 0x04E086 jsr $4dc7c(pc) */
    if (rd8(m, r->a[2] + 0xBu) != 0u) goto L_04E0C2;                    /* 0x04E08A tst.b $b(a2); 0x04E08E bne $4e0c2 */
    wr8(m, r->a[2] + 0xAu, (uint8_t)(rd8(m, r->a[2] + 0xAu) - 0x01u));  /* 0x04E090 subq.b #1,$a(a2) */
    if (rd8(m, r->a[2] + 0xAu) == 0u) goto L_04E054;                    /* 0x04E094 beq $4e054 */
    r->d[2] = 0u;                                                       /* 0x04E096 moveq #$0,d2 */
    r->d[3] = 0u;                                                       /* 0x04E098 moveq #$0,d3 */
    r->d[4] = 0u;                                                       /* 0x04E09A moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 0x8u));               /* 0x04E09C move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04E0A0 move.w $a(a6),d5 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) != 0u) goto L_04E0B6;       /* 0x04E0A4 btst #0,$13a9(a5); 0x04E0AA bne $4e0b6 */
    push_long(m, r, 0x0004E0B0u); if (helper_04DAF6(m, r) < 0) return -1; /* 0x04E0AC jsr $4daf6(pc) */
    wr16(m, r->a[2] + 0xEu, (uint16_t)(rd16(m, r->a[2] + 0xEu) + 0x00C0u)); /* 0x04E0B0 addi.w #$c0,$e(a2) */
L_04E0B6:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xCu));               /* 0x04E0B6 move.w $c(a2),d2 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0xEu);         /* 0x04E0BA move.b $e(a2),d3 */
    return helper_04DBA4(m, r);                                           /* 0x04E0BE bra $4dba4 */
L_04E0C2:
    wr8(m, r->a[2] + 0xBu, (uint8_t)(rd8(m, r->a[2] + 0xBu) - 0x01u));  /* 0x04E0C2 subq.b #1,$b(a2) */
    r->a[7] += 4u; return 0;                                            /* 0x04E0C6 rts */
}

int Kk_04DF6A(const f3mem_t *m, f3regs_t *r)
{
    const int rc = run(m, r);

    if (rc < 0) return -1;
    if (rc == 0) r->pc = rd32(m, r->a[7] - 4u);      /* where the rts went */
    return 0;
}

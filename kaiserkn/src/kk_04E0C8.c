/* ROM 0x04E0C8: stage objects (record A6 = -$8(a2), handler -$c(a2)). 0x04E0E6 / 0x04E118 / 0x04E180: a thing knocked off in an arc ($c, $e(a2) position in 1/256, $10, $12(a2) speed) that lies on the ground for 0x1E steps; 0x04E0DC, 0x04E25E / 0x04E27C: a thing that breaks (0x04E208, next handler by 0x04DC82) when an attacking fighter touches it (0x04E1B4) */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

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
        /* 0x04DC02 (no capture reaches it yet, not counted) */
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
            /* 0x04DC02 (no capture reaches it yet, not counted) */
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
        /* 0x04DB24 (no capture reaches it yet, not counted) */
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
/* ROM 0x04E1C2: does the fighter A0 (bit 2 of $1(a0) and bit 7 of (a0) set) touch the box at (D2, D3), D4 to each side
 * and D5 high? Then it gets at least 0xC in $64(a0). Returns the condition NE of the end: 0 = Z set. */
static int touch_one(const f3mem_t *m, f3regs_t *r)
{
    int ne;

    if ((rd8(m, r->a[0] + 1u) & 4u) == 0u) goto L_04E204;               /* 0x04E1C2 btst.b #$2, $1(a0) ; 0x04E1C8 beq.b $4e204 */
    if ((rd8(m, r->a[0]) & 0x80u) == 0u) goto L_04E204;                 /* 0x04E1CA btst.b #$7, $0(a0) ; 0x04E1D0 beq.b $4e204 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 4u));                 /* 0x04E1D2 move.w $4(a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[5] + 0x616Au)));/* 0x04E1D6 sub.w $616a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[2]));         /* 0x04E1DA sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[4]));         /* 0x04E1DC add.w d4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                     /* 0x04E1DE move.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));         /* 0x04E1E0 add.w d4, d1 */
    ne = (uint16_t)r->d[0] > (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1]));         /* 0x04E1E2 sub.w d1, d0 */
    if (ne) goto L_04E204;                                              /* 0x04E1E4 bhi.b $4e204 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 8u));                 /* 0x04E1E6 move.w $8(a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[5] + 0x616Eu)));/* 0x04E1EA sub.w $616e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[3]));         /* 0x04E1EE sub.w d3, d0 */
    ne = (uint16_t)r->d[0] > (uint16_t)r->d[5];
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[5]));         /* 0x04E1F0 sub.w d5, d0 */
    if (ne) goto L_04E204;                                              /* 0x04E1F2 bhi.b $4e204 */
    if ((int16_t)rd16(m, r->a[0] + 0x64u) >= 0x000C) {                  /* 0x04E1F4 cmpi.w #$c, $64(a0) ; 0x04E1FA bge.b $4e206 */
        ne = rd16(m, r->a[0] + 0x64u) != 0x000Cu;
        goto L_04E206;
    }
    wr16(m, r->a[0] + 0x64u, 0x000Cu);                                  /* 0x04E1FC move.w #$c, $64(a0) */
    r->a[7] += 4u;                                                      /* 0x04E202 rts */
    return 1;
L_04E204:
    r->d[0] = 0u;                                                       /* 0x04E204 moveq #$0, d0 */
    ne = 0;
L_04E206:
    r->a[7] += 4u;                                                      /* 0x04E206 rts */
    return ne;
}

/* ROM 0x04E1B4: 0x04E1C2 for the fighters $31cc(a5) and $33cc(a5) */
static int touch(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x31CCu;                                        /* 0x04E1B4 lea.l $31cc(a5), a0 */
    push_long(m, r, 0x0004E1BCu);                                       /* 0x04E1B8 jsr $4e1c2(pc) */
    if (touch_one(m, r) != 0) {                                         /* 0x04E1BC bne.b $4e206 */
        r->a[7] += 4u;
        return 1;
    }
    r->a[0] = r->a[5] + 0x33CCu;                                        /* 0x04E1BE lea.l $33cc(a5), a0 */
    return touch_one(m, r);
}

/* ROM 0x04DC82: take the next handler of the list $2(a2) of the record: 1 = go to A1 with the caller's return
 * address dropped, 0 = the list has the end mark 1 there */
static int next_handler(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 2u));                 /* 0x04DC82 move.w $2(a2), d0 */
    r->a[0] = r->a[6];                                                  /* 0x04DC86 movea.l a6, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x04DC88 adda.w d0, a0 */
    r->a[1] = rd32(m, r->a[0]);                                         /* 0x04DC8A movea.l (a0), a1 */
    if (r->a[1] == 1u) {                                                /* 0x04DC8C cmpa.l #$1, a1 ; 0x04DC92 beq.b $4dca4 */
        wr16(m, r->a[2] + 2u, (uint16_t)(rd16(m, r->a[2] + 2u) + 4u));  /* 0x04DCA4 addq.w #$4, $2(a2) */
        r->a[7] += 4u;                                                  /* 0x04DCA8 rts */
        return 0;
    }
    r->a[7] += 4u;                                                      /* 0x04DC94 addq.l #$4, a7 */
    r->a[4] = r->a[0];                                                  /* 0x04DC96 movea.l a0, a4 */
    r->a[0] += 4u;                                                      /* 0x04DC98 addq.l #$4, a0 */
    wr16(m, r->a[2], (uint16_t)r->d[0]);                                /* 0x04DC9A move.w d0, (a2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));              /* 0x04DC9C addq.w #$4, d0 */
    wr16(m, r->a[2] + 2u, (uint16_t)r->d[0]);                           /* 0x04DC9E move.w d0, $2(a2) */
    return 1;                                                           /* 0x04DCA2 jmp (a1) */
}

int Kk_04E0C8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x04E0C8u: goto L_04E0C8;
    case 0x04E0DCu: goto L_04E0DC;
    case 0x04E0E6u: goto L_04E0E6;
    case 0x04E118u: goto L_04E118;
    case 0x04E180u: goto L_04E180;
    case 0x04E25Eu: goto L_04E25E;
    case 0x04E27Cu: goto L_04E27C;
    default: return -1;
    }
L_04E0C8:
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0xCu);      /* 0x04E0C8 move.w $c(a2), d2 ; 0x04E0D0 ext.l d2 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0xEu);      /* 0x04E0CC move.w $e(a2), d3 ; 0x04E0D2 ext.l d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 8));     /* 0x04E0D4 asr.w #$8, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((int16_t)r->d[3] >> 8));     /* 0x04E0D6 asr.w #$8, d3 */
    return leave(r, 0x0004DBA4u);                                       /* 0x04E0D8 bra.w $4dba4 */
L_04E0DC:
    wr16(m, r->a[2] - 4u, 0x0016u);                                     /* 0x04E0DC move.w #$16, -$4(a2) */
    goto L_04E25E;                                                      /* 0x04E0E2 bra.w $4e25e */
L_04E0E6:
    wr32(m, r->a[2] - 0xCu, 0x0004E118u);                               /* 0x04E0E6 move.l #$4e118, -$c(a2) */
    push_long(m, r, 0x0004E0F2u);                                       /* 0x04E0EE jsr $4dad0(pc) */
    if (helper_04DAD0(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0xCu, 0u);                                        /* 0x04E0F2 move.w #$0, $c(a2) */
    wr16(m, r->a[2] + 0xEu, 0x2000u);                                   /* 0x04E0F8 move.w #$2000, $e(a2) */
    wr16(m, r->a[2] + 0x10u, 0x00A0u);                                  /* 0x04E0FE move.w #$a0, $10(a2) */
    wr16(m, r->a[2] + 0x12u, 0x0600u);                                  /* 0x04E104 move.w #$600, $12(a2) */
    if ((rd8(m, r->a[6] + 0xAu) & 1u) != 0u) goto L_04E116;             /* 0x04E10A btst.b #$0, $a(a6) ; 0x04E110 bne.b $4e116 */
    wr16(m, r->a[2] + 0x10u, (uint16_t)(0u - rd16(m, r->a[2] + 0x10u)));/* 0x04E112 neg.w $10(a2) */
L_04E116:
    return rts(m, r);                                                   /* 0x04E116 rts */
L_04E118:
    if ((rd8(m, r->a[5] - 0x7EF1u) & 1u) == 0u) goto L_04E116;          /* 0x04E118 btst.b #$0, -$7ef1(a5) ; 0x04E11E beq.b $4e116 */
    r->a[6] = rd32(m, r->a[2] - 8u);                                    /* 0x04E120 movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                  /* 0x04E124 movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04E126 adda.w (a2), a4 */
    r->d[2] = 0u;                                                       /* 0x04E128 moveq #$0, d2 */
    r->d[3] = 0u;                                                       /* 0x04E12A moveq #$0, d3 */
    r->d[4] = 0u;                                                       /* 0x04E12C moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 8u));                 /* 0x04E12E move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04E132 move.w $a(a6), d5 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 2u) != 0u) goto L_04E0C8;          /* 0x04E136 btst.b #$1, $13a9(a5) ; 0x04E13C bne.b $4e0c8 */
    push_long(m, r, 0x0004E142u);                                       /* 0x04E13E jsr $4daf6(pc) */
    if (helper_04DAF6(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x10u));              /* 0x04E142 move.w $10(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x12u));              /* 0x04E146 move.w $12(a2), d3 */
    wr16(m, r->a[2] + 0xCu, (uint16_t)(rd16(m, r->a[2] + 0xCu) + r->d[2]));/* 0x04E14A add.w d2, $c(a2) */
    wr16(m, r->a[2] + 0xEu, (uint16_t)(rd16(m, r->a[2] + 0xEu) + r->d[3]));/* 0x04E14E add.w d3, $e(a2) */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) - 0x60u));/* 0x04E152 subi.w #$60, $12(a2) */
    if ((rd16(m, r->a[2] + 0x12u) & 0x8000u) == 0u) goto L_04E0C8;      /* 0x04E158 bpl.w $4e0c8 */
    if ((rd16(m, r->a[2] + 0xEu) & 0x8000u) == 0u) goto L_04E0C8;       /* 0x04E15C tst.w $e(a2) ; 0x04E160 bpl.w $4e0c8 */
    wr32(m, r->a[2] - 0xCu, 0x0004E180u);                               /* 0x04E164 move.l #$4e180, -$c(a2) */
    wr16(m, r->a[2] + 0x14u, 0x001Eu);                                  /* 0x04E16C move.w #$1e, $14(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                        /* 0x04E172 clr.w $e(a2) */
    r->a[0] = r->a[6];                                                  /* 0x04E176 movea.l a6, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 2u);       /* 0x04E178 adda.w $2(a2), a0 */
    return leave(r, 0x0004DAB2u);                                       /* 0x04E17C bra.w $4dab2 */
L_04E180:
    if ((rd8(m, r->a[5] - 0x7EF1u) & 1u) == 0u) goto L_04E116;          /* 0x04E180 btst.b #$0, -$7ef1(a5) ; 0x04E186 beq.b $4e116 */
    wr16(m, r->a[2] + 0x14u, (uint16_t)(rd16(m, r->a[2] + 0x14u) - 1u));/* 0x04E188 subq.w #$1, $14(a2) */
    if (rd16(m, r->a[2] + 0x14u) != 0u) goto L_04E19A;                  /* 0x04E18C bne.w $4e19a */
    wr32(m, r->a[2] - 0xCu, 0x00047AE0u);                               /* 0x04E190 move.l #$47ae0, -$c(a2) */
    return rts(m, r);                                                   /* 0x04E198 rts */
L_04E19A:
    r->a[6] = rd32(m, r->a[2] - 8u);                                    /* 0x04E19A movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                  /* 0x04E19E movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04E1A0 adda.w (a2), a4 */
    r->d[2] = 0u;                                                       /* 0x04E1A2 moveq #$0, d2 */
    r->d[3] = 0u;                                                       /* 0x04E1A4 moveq #$0, d3 */
    r->d[4] = 0u;                                                       /* 0x04E1A6 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 8u));                 /* 0x04E1A8 move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04E1AC move.w $a(a6), d5 */
    goto L_04E0C8;                                                      /* 0x04E1B0 bra.w $4e0c8 */
L_04E25E:
    wr32(m, r->a[2] - 0xCu, 0x0004E27Cu);                               /* 0x04E25E move.l #$4e27c, -$c(a2) */
    push_long(m, r, 0x0004E26Au);                                       /* 0x04E266 jsr $4dab2(pc) */
    if (Kk_04DAB2(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xAu));               /* 0x04E26A move.w $a(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));              /* 0x04E26E addq.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFu) * 0xAu;                               /* 0x04E270 mulu.w #$a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 6u));              /* 0x04E274 addq.w #$6, d0 */
    wr16(m, r->a[2] + 2u, (uint16_t)(rd16(m, r->a[2] + 2u) + r->d[0])); /* 0x04E276 add.w d0, $2(a2) */
    goto L_04E284;                                                      /* 0x04E27A bra.b $4e284 */
L_04E27C:
    r->a[6] = rd32(m, r->a[2] - 8u);                                    /* 0x04E27C movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                  /* 0x04E280 movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);            /* 0x04E282 adda.w (a2), a4 */
L_04E284:
    r->d[2] = 0u;                                                       /* 0x04E284 moveq #$0, d2 */
    r->d[3] = 0u;                                                       /* 0x04E286 moveq #$0, d3 */
    r->d[4] = 0u;                                                       /* 0x04E288 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 8u));                 /* 0x04E28A move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));               /* 0x04E28E move.w $a(a6), d5 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u) return leave(r, 0x0004DBA4u);/* 0x04E292 btst.b #$0, $13a9(a5) ; 0x04E298 bne.w $4dba4 */
    push_long(m, r, 0x0004E2A0u);                                       /* 0x04E29C jsr $4dba4(pc) */
    if (helper_04DBA4(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 6u));                 /* 0x04E2A0 move.w $6(a4), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 8u));                 /* 0x04E2A4 move.w $8(a4), d5 */
    push_long(m, r, 0x0004E2ACu);                                       /* 0x04E2A8 jsr $4e1b4(pc) */
    if (touch(m, r) == 0) goto L_04E2BA;                                /* 0x04E2AC beq.b $4e2ba */
    r->a[0] = r->a[4] + 0xAu;                                           /* 0x04E2AE lea.l $a(a4), a0 */
    push_long(m, r, 0x0004E2B6u);                                       /* 0x04E2B2 jsr $4e208(pc) */
    if (Kk_04E208(m, r) < 0) return -1;
    push_long(m, r, 0x0004E2BAu);                                       /* 0x04E2B6 jsr $4dc82(pc) */
    if (next_handler(m, r) != 0) return leave(r, r->a[1]);
L_04E2BA:
    return rts(m, r);                                                   /* 0x04E2BA rts */
}

/* ROM 0x098898: call indirect state handler at A5+0x30EC, update sound and layer RAM if A5+0x30FC != 0, and re-arm A5+0x30CA. */
#include "pb_auto.h"

/* ROM 0x09A62E: call indirect handler stored at A5+0x30EC. */
static int sub_09A62E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[5] + 0x30ECu);   /* 0x09A62E movea.l $30ec(a5),a0 */

    r->a[0] = target;
    push_long(m, r, 0x0009A634u);                   /* 0x09A632 jsr (a0) */
    if (target == 0x0009A636u) {
        int rc = Pb_09A636(m, r);
        if (rc < 0) return rc;
    } else if (target == 0x0009A660u) {
        /* ROM 0x09A660: advance state pointer to 0x09A66A. */
        wr32(m, r->a[5] + 0x30ECu, 0x0009A66Au);     /* 0x09A660 move.l #$9a66a,$30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A668 rts */
    } else if (target == 0x0009A6C0u) {
        /* ROM 0x09A6C0: branch to 0x09A6B0, call Pb_08A6C0, and re-arm 0x09A6C0. */
        int rc;
        push_long(m, r, 0x0009A6B6u);               /* 0x09A6C0 bra.b $9a6b0 ; 0x09A6B0 jsr $8a6c0.l */
        rc = Pb_08A6C0(m, r);
        if (rc < 0) return rc;
        wr32(m, r->a[5] + 0x30ECu, 0x0009A6C0u);     /* 0x09A6B6 move.l #$9a6c0,$30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A6BE rts */
    } else {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x09A634 rts */
    return 0;
}

/* partial 0x003E3C: stop/reset sound channel entry if active in A5-0x1B54. */
static int sub_003E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint8_t d0b, d2b;
    int rc;

    d0b = (uint8_t)(rd8(m, a0) & 0x7Fu);            /* 0x003E42..0x003E46 moveq #$0,d0 ; move.b (a0),d0 ; andi.b #$7f,d0 */
    r->d[0] = (uint32_t)d0b;
    a2 = a5 - 0x1B54u;                              /* 0x003E4A lea.l -$1b54(a5),a2 */
    d2b = rd8(m, a2 + d0b);                         /* 0x003E4E move.b (a2,d0.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[2] = a2;

    if (d2b != 0u) {                                /* 0x003E52 beq.b $3e78 (no capture reaches it yet, not counted) */
        wr8(m, a2 + d0b, 0u);                       /* 0x003E54 clr.b (a2,d0.w) (no capture reaches it yet, not counted) */
        a2 = a5 - 0x1AD4u;                          /* 0x003E58 lea.l -$1ad4(a5),a2 (no capture reaches it yet, not counted) */
        wr16(m, a2, 0x0486u);                       /* 0x003E5C move.w #$486,(a2)+ (no capture reaches it yet, not counted) */
        a2 += 2u;
        wr8(m, a2++, d2b);                          /* 0x003E60 move.b d2,(a2)+ (no capture reaches it yet, not counted) */
        wr8(m, a2++, 0u);                           /* 0x003E62 move.b #$0,(a2)+ (no capture reaches it yet, not counted) */
        r->a[2] = a2;
        push_long(m, r, 0x00003E6Au);               /* 0x003E66 bsr.w $3c32 (no capture reaches it yet, not counted) */
        rc = Pb_003C32(m, r);
        if (rc < 0) return rc;

        a2 = a5 - 0x1AD4u;                          /* 0x003E6A lea.l -$1ad4(a5),a2 (no capture reaches it yet, not counted) */
        wr16(m, a2, 0x0382u);                       /* 0x003E6E move.w #$382,(a2)+ (no capture reaches it yet, not counted) */
        a2 += 2u;
        wr8(m, a2++, d2b);                          /* 0x003E72 move.b d2,(a2)+ (no capture reaches it yet, not counted) */
        r->a[2] = a2;
        push_long(m, r, 0x00003E78u);               /* 0x003E74 bsr.w $3c32 (no capture reaches it yet, not counted) */
        rc = Pb_003C32(m, r);
        if (rc < 0) return rc;
    }

    r->a[7] += 4u;                                  /* 0x003E78 rts */
    return 0;
}

/* ROM 0x003E00: dispatch sound command table entry from stack word arg. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t arg;
    uint32_t a0, a1;
    uint16_t d1w;
    int16_t off;
    uint32_t target;
    int rc;

    /* 0x003E00 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    arg = rd16(m, r->a[7] + 0x1Cu);                 /* 0x003E04 move.w $1c(a7),d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l,a1 */
    d1w = rd16(m, a1 + 0x480u);                     /* 0x003E0E move.w $480(a1),d1 */
    d1w >>= 1;                                      /* 0x003E12 lsr.w #$1,d1 */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)arg * 4)); /* 0x003E18 movea.l (a0,d0.w*4),a0 */
    r->d[0] = (uint32_t)rd8(m, a0);                 /* 0x003E1C..0x003E1E moveq #$0,d0 ; move.b (a0)+,d0 */
    a0 += 1u;
    r->a[0] = a0;

    off = (int16_t)rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)r->d[0] * 2)); /* 0x003E20 move.w $3e38(pc,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)off);
    target = (uint32_t)((int32_t)0x00003E38 + (int32_t)off);

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc,d0.w) */
    if (target == 0x00003E42u) {
        rc = sub_003E42(m, r);
        if (rc < 0) return rc;
    } else if (target == 0x00003E7Au) {             /* (no capture reaches it yet, not counted) */
        rc = Pb_003E7A(m, r);
        if (rc < 0) return rc;
    } else if (target == 0x00003EAAu) {             /* (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x003EAA rts (no capture reaches it yet, not counted) */
    } else {
        return -1;
    }

    d1w = (uint16_t)r->d[1];
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1,$480(a1) */

    /* 0x003E32 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x003E36 rts */
    return 0;
}

/* ROM 0x08BA40: map layer index D0&3 to layer ID word in D0.l. */
static int sub_08BA40(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BA40 andi.w #$3,d0 */
    r->d[0] = rd32(m, 0x0008BA4Eu + (uint32_t)d0w * 4u); /* 0x08BA44 move.l $8ba4e(pc,d0.w*4),d0 */
    r->a[7] += 4u;                                  /* 0x08BA4C rts */
    return 0;
}

/* ROM 0x08BB36: compute VRAM layer row address in A0 from layer D0&7 and row D1. */
static int sub_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 7u);        /* 0x08BB36 andi.w #$7,d0 */
    int16_t off = (int16_t)rd16(m, r->a[5] - 0x0626u);
    int16_t d1w = (int16_t)r->d[1];
    uint32_t a0 = rd32(m, 0x0008BB4Cu + (uint32_t)d0w * 4u); /* 0x08BB3A movea.l $8bb4c(pc,d0.w*4),a0 */

    a0 += (uint32_t)(int32_t)off;                   /* 0x08BB42 adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x08BB46 adda.w d1,a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x08BB48 adda.w d1,a0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB4A rts */
    return 0;
}

/* ROM 0x08C2F2: fill row-scroll/line-control RAM range at 0x627600 + A5-0x626. */
static int sub_08C2F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t a0;
    uint16_t d0w, d1w, d6w, d7w;
    int16_t cnt;

    push_long(m, r, r->a[6]);                       /* 0x08C2F2 link.w a6,#$0 */
    r->a[6] = r->a[7];
    a6 = r->a[6];

    /* 0x08C2F6 movem.l d0-d1/d6-d7/a0,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = 0x00627600u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08C2FA..0x08C300 */
    d0w = rd16(m, a6 + 0x0Cu);                      /* 0x08C304 move.w $c(a6),d0 */
    d1w = rd16(m, a6 + 0x0Eu);                      /* 0x08C308 move.w $e(a6),d1 */
    d0w = (uint16_t)((d0w & 0xFF0Fu) | ((d1w & 0x000Fu) << 4)); /* 0x08C30C bfins d1,d0{24:4} */
    d1w = rd16(m, a6 + 0x10u);                      /* 0x08C310 move.w $10(a6),d1 */
    d0w = (uint16_t)((d0w & 0xF0FFu) | ((d1w & 0x000Fu) << 8)); /* 0x08C314 bfins d1,d0{20:4} */
    d1w = rd16(m, a6 + 0x12u);                      /* 0x08C318 move.w $12(a6),d1 */
    d0w = (uint16_t)((d0w & 0x0FFFu) | ((d1w & 0x000Fu) << 12)); /* 0x08C31C bfins d1,d0{16:4} */

    d6w = rd16(m, a6 + 0x08u);                      /* 0x08C320 move.w $8(a6),d6 */
    d7w = rd16(m, a6 + 0x0Au);                      /* 0x08C324 move.w $a(a6),d7 */
    a0 += (uint32_t)((int32_t)(int16_t)d6w * 2);    /* 0x08C328 lea.l (a0,d6.w*2),a0 */
    d7w = (uint16_t)(d7w - d6w);                    /* 0x08C32C sub.w d6,d7 */

    cnt = (int16_t)d7w;
    do {
        wr16(m, a0, d0w);                           /* 0x08C32E move.w d0,(a0)+ */
        a0 += 2u;
        cnt--;                                      /* 0x08C330 dbra d7,$8c32e */
    } while (cnt != -1);

    /* 0x08C334 movem.l (a7)+,d0-d1/d6-d7/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;

    r->a[7] = a6;                                   /* 0x08C338 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C33A rts */
    return 0;
}

/* ROM 0x08C222: mark layer dirty bit in A5+0x2E18 and update layer attribute nibble in VRAM. */
static int sub_08C222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t a0;
    uint16_t d0w, d1w, d2w;
    int16_t cnt;

    push_long(m, r, r->a[6]);                       /* 0x08C222 link.w a6,#$0 */
    r->a[6] = r->a[7];
    a6 = r->a[6];

    /* 0x08C226 movem.l d0-d2/a0,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x08u)); /* 0x08C22A move.w $8(a6),d0 */
    push_long(m, r, 0x0008C232u);                   /* 0x08C22E bsr.w $8ba40 */
    sub_08BA40(m, r);

    /* 0x08C232 movem.l d0-d1/a0,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[5] + 0x2E18u;                         /* 0x08C236 lea.l $2e18(a5),a0 */
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);                           /* 0x08C23A move.w d0,-(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x08C23C move.w (a7)+,d0 */
    r->a[7] += 2u;
    d1w = d0w >> 3;                                 /* 0x08C23E..0x08C240 move.w d0,d1 ; lsr.w #$3,d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08C242 adda.w d1,a0 */
    d0w &= 7u;                                      /* 0x08C244 andi.w #$7,d0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << d0w))); /* 0x08C248 bset.b d0,(a0) */

    /* 0x08C24A movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x08u)); /* 0x08C24E move.w $8(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x0Au)); /* 0x08C252 move.w $a(a6),d1 */
    push_long(m, r, 0x0008C25Au);                   /* 0x08C256 bsr.w $8bb36 */
    sub_08BB36(m, r);

    d1w = (uint16_t)r->d[1];
    d2w = rd16(m, a6 + 0x0Cu);                      /* 0x08C25A move.w $c(a6),d2 */
    d2w = (uint16_t)(d2w - d1w);                    /* 0x08C25E sub.w d1,d2 */
    d0w = rd16(m, a6 + 0x0Eu);                      /* 0x08C260 move.w $e(a6),d0 */
    a0 = r->a[0];

    cnt = (int16_t)d2w;
    do {
        d1w = rd16(m, a0);                          /* 0x08C264 move.w (a0),d1 */
        d1w = (uint16_t)((d1w & 0xFFF0u) | (d0w & 0x000Fu)); /* 0x08C266 bfins d0,d1{28:4} */
        wr16(m, a0, d1w);                           /* 0x08C26A move.w d1,(a0)+ */
        a0 += 2u;
        cnt--;                                      /* 0x08C26C dbra d2,$8c264 */
    } while (cnt != -1);

    /* 0x08C270 movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;

    r->a[7] = a6;                                   /* 0x08C274 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C276 rts */
    return 0;
}

int Pb_098898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    push_long(m, r, 0x0009889Eu);                   /* 0x098898 jsr $9a62e.l */
    rc = sub_09A62E(m, r);
    if (rc < 0) return rc;

    if (rd8(m, a5 + 0x30FCu) == 0u) {               /* 0x09889E..0x0988A2 tst.b $30fc(a5) ; beq.b $9888e */
        wr32(m, a5 + 0x30CAu, 0x00098898u);         /* 0x09888E move.l #$98898,$30ca(a5) */
        r->a[7] += 4u;                              /* 0x098896 rts */
        return 0;
    }

    r->a[0] = 0x0009890Eu;                          /* 0x0988A4 lea.l $9890e(pc),a0 */
    d0w = rd16(m, 0x0041F776u);                     /* 0x0988A8 move.w $41f776.l,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2))); /* 0x0988AE move.w (a0,d0.w*2),-(a7) */
    push_long(m, r, 0x000988B8u);                   /* 0x0988B2 jsr $3e00.l */
    rc = sub_003E00(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0988B8 lea.l $2(a7),a7 */

    push_word(m, r, 0x0005u);                       /* 0x0988BC move.w #$5,-(a7) */
    push_word(m, r, 0x000Du);                       /* 0x0988C0 move.w #$d,-(a7) */
    push_word(m, r, 0x000Du);                       /* 0x0988C4 move.w #$d,-(a7) */
    push_word(m, r, 0x000Du);                       /* 0x0988C8 move.w #$d,-(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x0988CC move.w #$e7,-(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0988D0 move.w #$0,-(a7) */
    push_long(m, r, 0x000988DAu);                   /* 0x0988D4 jsr $8c2f2.l */
    sub_08C2F2(m, r);
    r->a[7] += 0x0Cu;                               /* 0x0988DA lea.l $c(a7),a7 */

    push_word(m, r, 0x0003u);                       /* 0x0988DE move.w #$3,-(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x0988E2 move.w #$e7,-(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0988E6 move.w #$0,-(a7) */
    push_word(m, r, 0x0002u);                       /* 0x0988EA move.w #$2,-(a7) */
    push_long(m, r, 0x000988F4u);                   /* 0x0988EE jsr $8c222.l */
    sub_08C222(m, r);
    r->a[7] += 8u;                                  /* 0x0988F4 lea.l $8(a7),a7 */

    wr32(m, a5 + 0x30CAu, 0x00098902u);             /* 0x0988F8 move.l #$98902,$30ca(a5) */
    r->a[7] += 4u;                                  /* 0x098900 rts */
    return 0;
}

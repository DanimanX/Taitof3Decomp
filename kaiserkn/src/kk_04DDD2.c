/* ROM 0x04DDD2: arm stage object handler 0x04DDE0, init anim cursor via 0x04DAD0, then run 0x04DDEC update/draw tail. */
#include "kk_auto.h"

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2), a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0, d0 ; sub.l a6, d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0, (a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0), $4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0, d0 ; sub.l a6, d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0, $2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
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
    idx = rd8(m, a6 + 5u);                                         /* 0x04DC18 move.b $5(a6), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6));           /* 0x04DC28/04DC58 add.w (a6), d2 */
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a6 + 2u));      /* 0x04DC2A/04DC5A add.w $2(a6), d3 */

    if ((idx & 0x80u) != 0u) {                                     /* 0x04DC1C bpl.b $4dc58 */
        uint8_t layer = rd8(m, a6 + 4u);                           /* 0x04DC1E move.b $4(a6), d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | layer;
        switch (layer) {                                           /* 0x04DC22 jmp ([$5dc06,pc,d1.w*4]) */
        case 0u:
        case 2u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));         /* 0x04DC2E sub.w -$7ec4(a5), d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));         /* 0x04DC32 sub.w -$7ecc(a5), d3 */
            break;
        case 1u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7ED4u));         /* 0x04DC3E sub.w -$7ed4(a5), d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EDCu));         /* 0x04DC42 sub.w -$7edc(a5), d3 */
            break;
        case 3u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EB4u));         /* 0x04DC4E sub.w -$7eb4(a5), d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EBCu));         /* 0x04DC52 sub.w -$7ebc(a5), d3 */
            break;
        default:
            return -1;
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x04DC5E subi.w #$a0, d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x04DC62 sub.w -$7ec4(a5), d2 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04DC66 muls.w */
    prod <<= 4;                                                    /* 0x04DC6C asl.l #4, d2 */
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);     /* 0x04DC6E swap d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04DC70 addi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04DC74 sub.w -$7ecc(a5), d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x04DC78 rts */
    return 0;
}

/* ROM 0x04DAF6: advance script animation cursor at (A2+4) using frame table at (A6). */
static int helper_04DAF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DAF6 lea.l $4(a2), a1 */
    uint32_t a6 = r->a[6];
    uint16_t pause;
    uint8_t timer;

    r->a[1] = a1;
    pause = rd16(m, a1 + 2u);                                      /* 0x04DAFA tst.w $2(a1) */
    if (pause != 0u) {                                             /* 0x04DAFE bne.b $4db24 */
        /* 0x04DB24 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a1 + 2u, (uint16_t)(pause - 1u));
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }

    timer = (uint8_t)(rd8(m, a1 + 4u) - 1u);                       /* 0x04DB00 subq.b #1, $4(a1) */
    wr8(m, a1 + 4u, timer);
    if (timer == 0u) {                                             /* 0x04DB04 bne.b $4db22 */
        uint16_t d0w = rd16(m, a1);                                /* 0x04DB06 move.w (a1), d0 */
        uint16_t d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);    /* 0x04DB08 move.w $2(a6, d0.w), d1 */
        if ((d1w & 0x8000u) != 0u) {                               /* 0x04DB0C bpl.b $4db16 */
            d1w = (uint16_t)(d1w + d1w);                           /* 0x04DB0E add.w d1, d1 */
            d0w = (uint16_t)(d0w + d1w);                           /* 0x04DB10 add.w d1, d0 */
            d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);         /* 0x04DB12 move.w $2(a6, d0.w), d1 */
        }
        d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);            /* 0x04DB16 ext.w d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));                   /* 0x04DB18 move.b d1, $4(a1) */
        d0w = (uint16_t)(d0w + 2u);                                /* 0x04DB1C addq.w #2, d0 */
        wr16(m, a1, d0w);                                          /* 0x04DB1E move.w d0, (a1) */
        r->d[0] = 0u;                                              /* 0x04DB20 moveq #0, d0 */
    }
    r->a[7] += 4u;                                                 /* 0x04DB22 rts */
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
    if (rc < 0) return rc;

    d1w = rd16(m, a2 + 4u);                                        /* 0x04DBA8 move.w $4(a2), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6), d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0, -(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l, a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0, d0.w*8), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0, d0.w*8]), d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8, d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DBE6 move.w (a7)+, d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    if ((int16_t)d2w <= (int16_t)d1w) {                            /* 0x04DBEC..0x04DBEE */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);                  /* 0x04DBF0..0x04DBF4 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d2w >= (int16_t)d0w) {                            /* 0x04DBF8..0x04DBFA */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                 /* 0x04DBFC move.w (a7)+, d0 */
    r->a[7] += 2u;
    return Kk_003E3C(m, r);                                        /* 0x04DBFE jmp $3e3c.w */
}

int Kk_04DDD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d2, d3;
    uint16_t d7w;
    int32_t vel;
    int rc;

    wr32(m, a2 - 0x0Cu, 0x0004DDE0u);                              /* 0x04DDD2 move.l #$4dde0, -$c(a2) */
    push_long(m, r, 0x0004DDDEu);                                  /* 0x04DDDA jsr $4dad0(pc) */
    rc = helper_04DAD0(m, r);
    if (rc < 0) return rc;

    /* 0x04DDDE bra.b $4ddec */
    r->d[2] = 0u;                                                  /* 0x04DDEC moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DDEE moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DDF0..0x04DDF2 moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DDF6 move.w $a(a6), d5 */

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04DDFA..0x04DE00 btst.b #0, $13a9(a5) ; bne.b $4de56 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x0Au));          /* 0x04DE56 move.w $a(a2), d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x0Eu));          /* 0x04DE5A move.w $e(a2), d3 */
    } else {
        /* 0x04DE02..0x04DE22 update X velocity and position */
        d7w = rd16(m, a2 + 0x12u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x16u) - d7w) >> 7));
        wr16(m, a2 + 0x12u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        d2 = (uint32_t)(rd32(m, a2 + 0x0Au) + (uint32_t)vel);
        wr32(m, a2 + 0x0Au, d2);
        r->d[2] = (d2 >> 16) | (d2 << 16);

        /* 0x04DE24..0x04DE44 update Y velocity and position */
        d7w = rd16(m, a2 + 0x14u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x18u) - d7w) >> 7));
        wr16(m, a2 + 0x14u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        r->d[7] = (uint32_t)vel;
        d3 = (uint32_t)(rd32(m, a2 + 0x0Eu) + (uint32_t)vel);
        wr32(m, a2 + 0x0Eu, d3);
        r->d[3] = (d3 >> 16) | (d3 << 16);

        push_long(m, r, 0x0004DE4Au);                              /* 0x04DE46 jsr $4daf6(pc) */
        rc = helper_04DAF6(m, r);
        if (rc < 0) return rc;
    }

    push_long(m, r, 0x0004DE4Eu);                                  /* 0x04DE4A jsr $4dba4(pc) */
    rc = helper_04DBA4(m, r);
    if (rc < 0) return rc;

    if ((uint16_t)(r->d[3] & 0xFFFFu) >= 0x0100u) {                /* 0x04DE4E..0x04DE52 cmpi.w #$100, d3 ; bcc.b $4de60 */
        wr32(m, a2 - 0x0Cu, 0x00047AE0u);                          /* 0x04DE60 move.l #$47ae0, -$c(a2) */
    }
    r->a[7] += 4u;                                                 /* 0x04DE54/04DE68 rts */
    return 0;
}

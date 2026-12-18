/* ROM 0x04DD5E: tick stage script object (A2); advance/dispatch script via 0x04DC7C, compute camera-relative coords via 0x04DC16, cull and draw sprite via Kk_003E3C. */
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
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    /* 0x04DC58: parallax layer scale */
    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x04DC5E subi.w #$a0,d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x04DC62 sub.w -$7ec4(a5),d2 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04DC66 muls.w */
    prod <<= 4;                                                    /* 0x04DC6C asl.l #$4,d2 */
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);     /* 0x04DC6E swap d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04DC70 addi.w #$a0,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04DC74 sub.w -$7ecc(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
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
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE moveq #0,d0 ; move.b (a6,d1.w),d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6),d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0,-(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l,a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0,d0.w*8),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0,d0.w*8]),d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);      /* 0x04DC02 move.w (a7)+,d0 */
        r->a[7] += 2u;
        r->a[7] += 4u;                                             /* 0x04DC04 rts */
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8,d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 lsl.w #4,d0 ; add.w d1,d0 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA cmp.w d0,d2 ; ble */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 cmp.w d1,d2 ; bge */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);      /* 0x04DBE6 move.w (a7)+,d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    if ((int16_t)d2w <= (int16_t)d1w) {                            /* 0x04DBEC..0x04DBEE cmp.w d1,d2 ; ble */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);                  /* 0x04DBF0..0x04DBF4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if ((int16_t)d2w >= (int16_t)d0w) {                            /* 0x04DBF8..0x04DBFA cmp.w d0,d2 ; bge */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);          /* 0x04DBFC move.w (a7)+,d0 */
    r->a[7] += 2u;
    return Kk_003E3C(m, r);                                        /* 0x04DBFE jmp $3e3c.w */
}

/* ROM 0x04DAB2: initialize static script cursor in A2+4 from A0 and A6. */
static int helper_04DAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAB2 lea.l $4(a2),a1 */
    uint32_t d0 = r->a[0] - r->a[6];                               /* 0x04DAB6..0x04DAB8 move.l a0,d0 ; sub.l a6,d0 */

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DABA move.w d0,(a1) */
    r->a[0] += 2u;                                                 /* 0x04DABC addq.l #2,a0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 2u);                 /* 0x04DABE addq.w #2,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAC0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAC4 rts */
    return 0;
}

/* ROM 0x04DD50 / 0x04DD6A tail */
static int tail_04DD6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->d[2] = 0u;                                                  /* 0x04DD6A moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DD6C moveq #0,d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DD6E..0x04DD70 moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au);       /* 0x04DD74 move.w $a(a6),d5 */
    return helper_04DBA4(m, r);                                    /* 0x04DD78 bra.w $4dba4 */
}

/* ROM 0x04DD50: switch object state handler to 0x04DD5E and init cursor. */
static int handler_04DD50(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr32(m, r->a[2] - 0x0Cu, 0x0004DD5Eu);                         /* 0x04DD50 move.l #$4dd5e,-$c(a2) */
    push_long(m, r, 0x0004DD5Cu);                                  /* 0x04DD58 jsr $4dab2(pc) */
    rc = helper_04DAB2(m, r);
    if (rc < 0) {
        return rc;
    }
    return tail_04DD6A(m, r);                                      /* 0x04DD5C bra.b $4dd6a */
}

int Kk_04DD5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6;

    a6 = rd32(m, a2 - 8u);                                         /* 0x04DD5E movea.l -$8(a2),a6 */
    r->a[6] = a6;
    r->a[4] = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DD62..0x04DD64 movea.l a6,a4 ; adda.w (a2),a4 */

    /* 0x04DD66 jsr $4dc7c(pc) */
    if (rd8(m, a5 + 0x5EA0u) != 0u) {                              /* 0x04DC7C tst.b $5ea0(a5) ; beq */
        uint16_t d0w = rd16(m, a2 + 2u);                           /* 0x04DC82 move.w $2(a2),d0 */
        uint32_t a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w); /* 0x04DC86..0x04DC88 */
        uint32_t a1 = rd32(m, a0);                                 /* 0x04DC8A movea.l (a0),a1 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->a[0] = a0;
        r->a[1] = a1;
        if (a1 == 1u) {                                            /* 0x04DC8C..0x04DC92 cmpa.l #1,a1 ; beq */
            wr16(m, a2 + 2u, (uint16_t)(d0w + 4u));                /* 0x04DCA4 addq.w #4,$2(a2) */
        } else {
            uint32_t d0_next;
            /* 0x04DC94 addq.l #4,a7 (pops return addr to 04DD6A; jumps to a1) */
            r->a[4] = a0;                                          /* 0x04DC96 movea.l a0,a4 */
            r->a[0] = a0 + 4u;                                     /* 0x04DC98 addq.l #4,a0 */
            wr16(m, a2, d0w);                                      /* 0x04DC9A move.w d0,(a2) */
            d0w = (uint16_t)(d0w + 4u);                            /* 0x04DC9C addq.w #4,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, a2 + 2u, d0w);                                 /* 0x04DC9E move.w d0,$2(a2) */
            if (a1 == 0x0004DCAAu) {                               /* 0x04DCA2 jmp (a1) -> 0x04DCAA */
                a6 = rd32(m, a2 - 8u);                             /* 0x04DCAA movea.l -$8(a2),a6 */
                r->a[6] = a6;
                wr16(m, a2 - 4u, 0x000Au);                         /* 0x04DCAE move.w #$a,-$4(a2) */
                r->a[4] = a6 + 0x0Cu;                              /* 0x04DCB4 lea.l $c(a6),a4 */
                r->a[4] = (uint32_t)((int32_t)r->a[4] + (int32_t)(int16_t)rd16(m, r->a[4])); /* 0x04DCB8 adda.w (a4),a4 */
                r->a[0] = r->a[4] + 4u;                            /* 0x04DCBA lea.l $4(a4),a0 */
                d0_next = r->a[4] - a6;                            /* 0x04DCBE..0x04DCC0 move.l a4,d0 ; sub.l a6,d0 */
                wr16(m, a2, (uint16_t)d0_next);                    /* 0x04DCC2 move.w d0,(a2) */
                d0_next = (d0_next & 0xFFFF0000u) | (uint16_t)(d0_next + 4u); /* 0x04DCC4 addq.w #4,d0 */
                r->d[0] = d0_next;
                wr16(m, a2 + 2u, (uint16_t)d0_next);               /* 0x04DCC6 move.w d0,$2(a2) */
                a1 = rd32(m, r->a[4]);                             /* 0x04DCCA jmp ([a4]) */
                if (a1 == 0x0004DD50u) {
                    return handler_04DD50(m, r);
                }
                return -1;
            }
            if (a1 == 0x0004DD50u) {
                return handler_04DD50(m, r);
            }
            return -1;
        }
    }

    return tail_04DD6A(m, r);
}

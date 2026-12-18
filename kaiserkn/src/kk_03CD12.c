/* ROM 0x0211F6: enqueue scrolling score/effect popup entry into A5+0x3FEE table. */
#include "kk_auto.h"

/* 0x0211F6 (no capture reaches it yet, not counted) */
static int sKk_0211F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d1w;
    int16_t d3s;

    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {
        a0 = a5 + 0x3FEEu;
        d1w = 9u;
        for (;;) {
            if (rd16(m, a0) == 0u) {
                wr16(m, a0, (uint16_t)(r->d[0] & 0xFFFFu));
                wr32(m, a0 + 4u, 0u);
                wr16(m, a0 + 4u, (uint16_t)(r->d[2] & 0xFFFFu));
                wr32(m, a0 + 8u, 0u);
                d3s = (int16_t)(r->d[3] & 0xFFFFu);
                wr16(m, a0 + 8u, (uint16_t)d3s);
                if (d3s <= 0) {
                    wr16(m, a0 + 8u, 8u);
                }
                break;
            }
            a0 += 0x14u;
            d1w = (uint16_t)(d1w - 1u);
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1w);
    }

    r->a[7] += 4u;
    return 0;
}

/* 0x03D3EE tail target of Kk_03CD12. */
static int sKk_03D3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w, d1w;

    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {                  /* 0x03D3EE..0x03D3F4 btst #2,$3161(a5) ; beq */
        /* 0x03D3F6..0x03D40E (no capture reaches it yet, not counted) */
        d0w = (uint16_t)((r->d[0] & 0xFFFFu) + 0xFFE8u);
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, 0x0003D3EEu + (uint32_t)(int32_t)(int16_t)d0w) != 0u) {
            push_long(m, r, r->d[0]);
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
            d0w = (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu) + 2);
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, 0x0003D40Eu);
            if (sKk_0211F6(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
    }

    a0 = a5 + 0x4488u;                                             /* 0x03D410 lea.l $4488(a5),a0 */
    r->d[1] = 7u;                                                  /* 0x03D414 moveq #$7,d1 */
    d1w = 7u;
    for (;;) {
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x03D416 subq.w #$1,(a0) */
        wr16(m, a0, v);
        if ((int16_t)v < 0) {                                      /* 0x03D418 bmi.b $3d424 */
            wr16(m, a0, 7u);                                       /* 0x03D424 move.w #$7,(a0) */
            wr16(m, a0 + 2u, (uint16_t)(r->d[2] & 0xFFFFu));       /* 0x03D428 move.w d2,$2(a0) */
            wr16(m, a0 + 4u, (uint16_t)(r->d[3] & 0xFFFFu));       /* 0x03D42C move.w d3,$4(a0) */
            d0w = (uint16_t)(r->d[0] & 0xFFFFu);
            a1 = rd32(m, 0x0003D376u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x03D430 movea.l $ff44(pc,d0.w*4),a1 */
            wr16(m, a0 + 6u, rd16(m, a1));                         /* 0x03D436 move.w (a1)+,$6(a0) */
            a1 += 2u;
            wr16(m, a0 + 0x0Cu, rd16(m, a1));                      /* 0x03D43A move.w (a1)+,$c(a0) */
            a1 += 2u;
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x03D43E swap d0 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) ^ (uint8_t)r->d[0])); /* 0x03D440 eor.b d0,$6(a0) */
            wr32(m, a0 + 8u, a1);                                  /* 0x03D444 move.l a1,$8(a0) */
            wr8(m, a0 + 0x0Eu, 0u);                                /* 0x03D448 clr.b $e(a0) */
            r->a[1] = a1;
            for (;;) {                                             /* 0x03D44C bra.b $3d454 */
                a0 += 0x10u;                                       /* 0x03D454 lea.l $10(a0),a0 */
                d1w = (uint16_t)(d1w - 1u);                        /* 0x03D458 dbra d1,$3d44e */
                if (d1w == 0xFFFFu) {
                    break;
                }
                {
                    uint16_t slot = rd16(m, a0);                   /* 0x03D44E..0x03D450 tst.w (a0) ; bmi */
                    if ((int16_t)slot >= 0) {
                        wr16(m, a0, (uint16_t)(slot - 1u));        /* 0x03D452 subq.w #$1,(a0) */
                    }
                }
            }
            break;
        }
        a0 += 0x10u;                                               /* 0x03D41A lea.l $10(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x03D41E dbra d1,$3d416 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x03D422/0x03D45C rts */
    return 0;
}

/* ROM 0x03CD12: select hit-spark / impact effect index from D7{11:5}, A3+0xC and A2+1, then tail-call 0x03D3EE. */
int Kk_03CD12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d7 = r->d[7];
    uint32_t d0;
    uint16_t d0w;

    d0 = (d7 >> 16) & 0x1Fu;                                       /* 0x03CD12 bfextu d7{11:5},d0 */
    if (d0 == 0u) {                                                /* 0x03CD16 bne.b $3cd44 */
        if ((rd8(m, a3 + 1u) & 0x80u) != 0u) {                     /* 0x03CD18..0x03CD1E btst #7,$1(a3) ; beq */
            r->d[0] = 0u;
            r->a[7] += 4u;                                         /* 0x03CD20 rts */
            return 0;
        }
        d0 = (uint32_t)rd8(m, a3 + 0x0Cu);                         /* 0x03CD22 move.b $c(a3),d0 */
        d0 &= 0x0001u;                                             /* 0x03CD26 andi.w #$1,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x03CD2A swap d0 */
        d0w = (uint16_t)(d7 & 0x0003u);                            /* 0x03CD2C..0x03CD2E move.w d7,d0 ; andi.w #3,d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x03CD32 add.w d0,d0 */
        if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {                     /* 0x03CD34..0x03CD3A btst #6,$1(a2) ; beq */
            d0w = (uint16_t)(d0w + 1u);                            /* 0x03CD3C addq.w #$1,d0 */
        }
        r->d[0] = set_word(d0, d0w);
    } else {
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x03CD44 swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3 + 0x0Cu);    /* 0x03CD46 move.b $c(a3),d0 */
        d0 = set_word(d0, (uint16_t)(d0 & 0x0001u));               /* 0x03CD4A andi.w #$1,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x03CD4E swap d0 */
        d0w = (uint16_t)((d0 & 0xFFFFu) + (d0 & 0xFFFFu));         /* 0x03CD50 add.w d0,d0 */
        if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {                     /* 0x03CD52..0x03CD58 btst #6,$1(a2) ; beq */
            d0w = (uint16_t)(d0w + 1u);                            /* 0x03CD5A addq.w #$1,d0 */
        }
        d0w = (uint16_t)(d0w + 0x0010u);                           /* 0x03CD5C addi.w #$10,d0 */
        r->d[0] = set_word(d0, d0w);
    }

    return sKk_03D3EE(m, r);                                        /* 0x03CD3E/0x03CD60 jmp $3d3ee.l */
}

/* ROM 0x012956: set attack animation word A2+0x5A to 0x34 and tail-jump to 0x005CA8 (air attack -> 0x005D1A, ground attack -> 0x005BE8). */
#include "kk_auto.h"

/* ROM 0x005B6E: prepare the ground attack and run until its continuation (0x005BE8). */
static int sKk_005B6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];

    r->d[7] = 4u;                                                  /* 0x005B6E..0x005B70 moveq #$4, d7 ; bra.b $5b7c */
    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, self + 0x34u, 0u);                                     /* 0x005B84 clr.l $34(a2) */
    wr32(m, self + 0x38u, 0u);                                     /* 0x005B88 clr.l $38(a2) */
    wr32(m, self + 0x3Cu, 0u);                                     /* 0x005B8C clr.l $3c(a2) */
    wr32(m, self + 0x40u, 0u);                                     /* 0x005B90 clr.l $40(a2) */
    wr16(m, self + 0x62u, 0u);                                     /* 0x005B94 clr.w $62(a2) */
    wr16(m, self + 0x10u, 0x000Bu);                                /* 0x005B98 move.w #$b, $10(a2) */
    wr16(m, self + 0x54u, 0u);                                     /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        uint16_t frame = rd16(m, self + 0x62u);                    /* 0x005BA2 move.w $62(a2), d0 */
        r->d[0] = set_word(r->d[0], frame);
        if ((int16_t)frame < (int16_t)(uint16_t)r->d[7]) {         /* 0x005BA6..0x005BA8 cmp.w d7, d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7, -(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+, d7 */
            r->a[7] += 4u;
        }
        if ((rd8(m, self + 1u) & 0x20u) != 0u ||                   /* 0x005BB6..0x005BC2 */
            rd16(m, self + 0x5Eu) != 0u) {
            break;
        }
        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
    }

    wr8(m, self + 1u, (uint8_t)(rd8(m, self + 1u) & ~0x20u));      /* 0x005BC4 bclr.b #$5, $1(a2) */
    wr16(m, self + 0x5Cu, 0u);                                     /* 0x005BCA clr.w $5c(a2) */
    wr16(m, self + 0x5Eu, 0u);                                     /* 0x005BCE clr.w $5e(a2) */
    wr16(m, self + 0x9Au, (rd8(m, self) & 0x40u) ? 0x0032u : 0u);  /* 0x005BD2..0x005BDE */
    r->a[0] = rd32(m, self + 0x78u);                               /* 0x005BE4 movea.l $78(a2), a0 */
    r->pc = 0x00005BE8u;                                           /* 0x005BE8 jmp (a0) */
    return 0;
}

/* ROM 0x005CA8: step the airborne attack until finished (0x005D1A) or dispatch ground attack. */
static int sKk_005CA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];

    if ((rd8(m, self) & 0x80u) == 0u) {                            /* 0x005CA8..0x005CB2 btst.b #$7, $0(a2) ; beq.w $5b6e */
        return sKk_005B6E(m, r);
    }
    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $782(pc) -> 0x0066D0 */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, self + 3u, (uint8_t)(rd8(m, self + 3u) & ~0x04u));      /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, self + 0x62u, 0u);                                     /* 0x005CE0 clr.w $62(a2) */
    wr16(m, self + 0x10u, 0x000Bu);                                /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, self + 0x54u, 0u);                                     /* 0x005CEA clr.w $54(a2) */

    for (;;) {
        push_long(m, r, 0x00005D0Au);                              /* 0x005CEE / 0x005D06 jsr $66de(pc) */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if ((rd8(m, self + 1u) & 0x20u) != 0u) {                   /* 0x005CF0..0x005CF6 btst.b #$5, $1(a2) ; bne.b $5d0c */
            break;
        }
        if ((int32_t)rd32(m, self + 8u) <= 0) {                    /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
            wr16(m, self + 0x5Cu, 0u);                             /* 0x005CFE clr.w $5c(a2) */
            return -1;                                             /* 0x005D02 (no capture reaches it yet, not counted) */
        }
    }

    wr8(m, self + 1u, (uint8_t)(rd8(m, self + 1u) & ~0x20u));      /* 0x005D0C bclr.b #$5, $1(a2) */
    wr16(m, self + 0x5Eu, 0u);                                     /* 0x005D12 clr.w $5e(a2) */
    r->a[0] = rd32(m, self + 0x78u);                               /* 0x005D16 movea.l $78(a2), a0 */
    r->pc = 0x00005D1Au;                                           /* 0x005D1A jmp (a0) */
    return 0;
}

int Kk_012956(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x5Au, 0x0034u);                             /* 0x012956 move.w #$34, $5a(a2) */
    return sKk_005CA8(m, r);                                       /* 0x01295C jmp $5ca8.w */
}

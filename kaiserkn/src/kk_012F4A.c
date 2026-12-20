/* ROM 0x012F4A: init fighter anim 0x48 (height 0x58, state 6, prio 0xB), loop Kk_0066DE applying SFX 6/0xB2 & launch velocity when A4+6 != 0 or X-step table 0x013034 when A4+0 == A2+0x62, exiting via 0x005A70/0x005D4A. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01EDDE). */
static void s_fix_03c558_012F4A(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                                /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                                          /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                           /* 0x03C5A8..0x03C5BC */
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
        r->d[0] = (r->d[0] & 0x0000FFFFu) | hi;
    }
}

static int s_play_sfx_012F4A(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
{
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], sfx);                              /* move.w #sfx, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

static int s_step_66de_012F4A(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp;
    uint32_t hi;

    push_long(m, r, ret_pc);                                       /* 0x013018 jsr $66de.w */
    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp) {
            return -1;
        }
        s_fix_03c558_012F4A(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;
}

int Kk_012F4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1;
    uint16_t d0w;
    int rc;

    wr16(m, a2 + 0x5Au, 0x0048u);                                  /* 0x012F4A move.w #$48, $5a(a2) */
    push_long(m, r, 0x00012F54u);                                  /* 0x012F50 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x012F54 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 8u, 0x0058u);                                     /* 0x012F5A move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x012F60 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x012F64 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x012F68 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012F6C clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                  /* 0x012F70 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x012F76 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x012F7A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x012F80 clr.w $54(a2) */
    a1 = 0x00013034u;                                              /* 0x012F84 lea.l $13034(pc), a1 */
    r->a[1] = a1;

    for (;;) {
        if (rd16(m, a2 + 0x54u) != 0u) {                           /* 0x012F88..0x012F8C tst.w $54(a2) ; bne.w $1302c */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x01302C clr.w $5c(a2) */
            r->pc = 0x00005D4Au;                                   /* 0x013030 jmp $5d4a.w */
            return 0;
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x012F90..0x012F94 tst.l $8(a2) ; ble.w $13024 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x013024 clr.w $5c(a2) */
            r->pc = 0x00005A70u;                                   /* 0x013028 jmp $5a70.w */
            return 0;
        }
        if (rd16(m, a2 + 0x40u) == 0u) {                           /* 0x012F98..0x012F9C tst.w $40(a2) ; bne.b $13014 */
            if (rd8(m, r->a[4] + 6u) != 0u) {                      /* 0x012F9E..0x012FA2 tst.b $6(a4) ; beq.b $12ff8 */
                if (s_play_sfx_012F4A(m, r, 0x0006u, 0x00012FB2u) < 0) { /* 0x012FA4..0x012FB2 */
                    return -1;
                }
                if (s_play_sfx_012F4A(m, r, 0x00B2u, 0x00012FC4u) < 0) { /* 0x012FB6..0x012FC4 */
                    return -1;
                }
                wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) + 0x0030u)); /* 0x012FC8 addi.w #$30, $8(a2) */
                wr32(m, a2 + 0x3Cu, 0x00080000u);                  /* 0x012FCE move.l #$80000, $3c(a2) */
                wr32(m, a2 + 0x40u, 0xFFFF8000u);                  /* 0x012FD6 move.l #$ffff8000, $40(a2) */
                wr32(m, a2 + 0x34u, 0xFFFC0000u);                  /* 0x012FDE move.l #$fffc0000, $34(a2) */
                if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {             /* 0x012FE6..0x012FEC btst.b #$0, $c(a2) ; bne.b $13014 */
                    wr32(m, a2 + 0x34u, 0x00040000u);              /* 0x012FEE move.l #$40000, $34(a2) */
                }
            } else {
                d0w = rd16(m, r->a[4] + 0u);                       /* 0x012FF8 move.w $0(a4), d0 */
                r->d[0] = set_word(r->d[0], d0w);
                if (d0w == rd16(m, a2 + 0x62u)) {                  /* 0x012FFC..0x013000 cmp.w $62(a2), d0 ; bne.b $13014 */
                    a1 += 2u;                                      /* 0x013002 addq.w #$2, a1 */
                    r->a[1] = a1;
                    d0w = rd16(m, a1);                             /* 0x013004 move.w (a1), d0 */
                    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {         /* 0x013006..0x01300C btst.b #$0, $c(a2) ; bne.b $13010 */
                        d0w = (uint16_t)(-(int16_t)d0w);           /* 0x01300E neg.w d0 */
                    }
                    r->d[0] = set_word(r->d[0], d0w);
                    wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + d0w)); /* 0x013010 add.w d0, $4(a2) */
                }
            }
        }
        push_long(m, r, a1);                                       /* 0x013014 movem.l a1, -(a7) */
        rc = s_step_66de_012F4A(m, r, 0x0001301Cu);                /* 0x013018 jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        a1 = rd32(m, r->a[7]);                                     /* 0x01301C movem.l (a7)+, a1 */
        r->a[7] += 4u;
        r->a[1] = a1;
    }
}

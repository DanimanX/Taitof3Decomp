/* ROM 0x01EDD4: initialize fighter/special anim 0x4D (d7=1), loop Kk_0066DE until A4+6 != 0, play SFX 0xAD/0x68, set velocities from table 0x01EDBE[d7], loop Kk_0066DE until A2+8 <= 0, and exit via 0x005A74. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01EDDE). */
static void s_fix_03c558_01EDD4(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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

static int s_play_sfx_01EDD4(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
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

static int s_step_66de_01EDD4(const f3mem_t *m, f3regs_t *r, uint32_t bsr_ret_pc)
{
    uint32_t sp;
    uint32_t hi;

    push_long(m, r, bsr_ret_pc);                                   /* bsr.b $1ee7e -> 0x01EE7E jmp $66de.w */
    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp) {
            return -1;
        }
        s_fix_03c558_01EDD4(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;                                                      /* Kk_0066DE popped bsr_ret_pc */
}

int Kk_01EDD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;
    int rc;

    wr16(m, a2 + 0x5Au, 0x004Du);                                  /* 0x01EDD4 move.w #$4d, $5a(a2) */
    r->d[7] = 1u;                                                  /* 0x01EDDA moveq #$1, d7 */
                                                                   /* 0x01EDDC bra.b $1ede6 */
    push_long(m, r, 0x0001EDEAu);                                  /* 0x01EDE6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01EDEA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01EDEE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01EDF2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01EDF6 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01EDFA clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01EDFE clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01EE02 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0x0007u);                                  /* 0x01EE06 move.w #$7, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01EE0C move.w #$b, $10(a2) */
    push_long(m, r, 0x0001EE16u);                                  /* 0x01EE12 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01EE16..0x01EE1A tst.b $6(a4) ; bne.b $1ee20 */
        rc = s_step_66de_01EDD4(m, r, 0x0001EE1Eu);                /* 0x01EE1C bsr.b $1ee7e */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }

    /* 0x01EE20..0x01EE86 (no capture reaches it yet, not counted) */
    if (s_play_sfx_01EDD4(m, r, 0x00ADu, 0x0001EE2Eu) < 0) {       /* 0x01EE20..0x01EE2E */
        return -1;
    }
    if (s_play_sfx_01EDD4(m, r, 0x0068u, 0x0001EE40u) < 0) {       /* 0x01EE32..0x01EE40 */
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x01EE44 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 8u, 0x0001u);                                     /* 0x01EE4A move.w #$1, $8(a2) */
    /* 0x01EE50: 203B 7520 FF6C = move.l (d16,PC,d7.w*4),d0 -> base 0x01EE52 + (-0x94) = 0x01EDBE */
    d0 = rd32(m, 0x0001EDBEu + (uint32_t)(int16_t)(uint16_t)r->d[7] * 4u);
    r->d[0] = d0;
    wr32(m, a2 + 0x3Cu, 0x00120000u);                              /* 0x01EE56 move.l #$120000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFEC000u);                              /* 0x01EE5E move.l #$fffec000, $40(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                      /* 0x01EE66..0x01EE6C btst.b #$0, $c(a2) ; bne.b $1ee70 */
        d0 = (uint32_t)(0u - d0);                                  /* 0x01EE6E neg.l d0 */
        r->d[0] = d0;
    }
    wr32(m, a2 + 0x34u, d0);                                       /* 0x01EE70 move.l d0, $34(a2) */

    while ((int32_t)rd32(m, a2 + 8u) > 0) {                        /* 0x01EE74..0x01EE78 tst.l $8(a2) ; ble.b $1ee82 */
        rc = s_step_66de_01EDD4(m, r, 0x0001EE7Cu);                /* 0x01EE7A bsr.b $1ee7e */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }

    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x01EE82 clr.w $5c(a2) */
    r->pc = 0x00005A74u;
    return 0;                                                      /* 0x01EE86 jmp $5a74.w (no capture reaches it yet) */
}

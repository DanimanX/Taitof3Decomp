/* ROM 0x01907E: player air/ceiling state update: if bit 7 of +2(A6) is set,
 * call 0x01BE54(A6, 1) and return; otherwise check jump/shoot input at +0x7C(A6)
 * (clearing air-jump A5+0x26A+p and possibly calling 0x018158 / 0x01C132,
 * playing SFX via 0x0F42E6, updating stats via 0x005FC6 / 0x005FE6). */
#include "bb_auto.h"

int Bb_01907E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0;
    uint16_t d0;

    if (rd8(m, a6 + 2u) & 0x80u) {              /* 0x01907E btst #7,$2(a6); 0x019084 beq */
        r->a[7] -= 6u;                          /* 0x019088 pea (a6); 0x01908A move.w #1,-(a7) */
        wr32(m, r->a[7] + 2u, a6);
        wr16(m, r->a[7], 1u);
        push_long(m, r, 0x00019094u);           /* 0x01908E jsr $1be54.l */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x019094 adda.w #6,a7 */
        r->a[7] += 4u;                          /* 0x019098 bra $19156 ; 0x019156 rts */
        return 0;
    }
    a0 = rd32(m, a6 + 0x7Cu);                   /* 0x01909C movea.l $7c(a6),a0 */
    r->a[0] = a0;
    if (rd8(m, a0 + 2u) & 0x10u) {              /* 0x0190A0 btst #4,$2(a0); 0x0190A6 beq */
        d0 = rd16(m, a6 + 0x7Au);               /* 0x0190A8 move.w $7a(a6),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr8(m, a5 + 0x26Au + (int16_t)d0, 0u);  /* 0x0190AC move.b #0,$26a(a5,d0.w) */
        if (rd8(m, a6) & 0x40u) {               /* 0x0190B4 btst #6,(a6); 0x0190B8 bne $1922c */
            r->a[7] += 4u;                      /* 0x01922C rts */
            return 0;
        }
        return -1;                              /* 0x0190BC (no capture reaches it yet, not counted) bsr.w 0x018158 */
    }
    if (rd8(m, a0 + 2u) & 0x20u) {              /* 0x0190C0 btst #5,$2(a0); 0x0190C6 beq */
        uint8_t d1b, d0b;
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) & ~0x80u); /* 0x0190CA bclr #7,$1(a6) */
        d0 = rd16(m, a6 + 0x7Au);               /* 0x0190D0 move.w $7a(a6),d0 */
        wr8(m, a5 + 0x26Au + (int16_t)d0, 0u);  /* 0x0190D4 move.b #0,$26a(a5,d0.w) */
        wr8(m, a5 + 0x29Eu + (int16_t)d0, 0x2Du); /* 0x0190DC move.b #$2d,$29e(a5,d0.w) */
        d1b = (rd8(m, a0) & 0x08u) ? 0xFFu : 0x00u; /* 0x0190E6 btst #3,(a0); 0x0190EA sne d1 */
        d0b = (rd8(m, a0) & 0x04u) ? 0xFFu : 0x00u; /* 0x0190EC btst #2,(a0); 0x0190F0 sne d0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d0 = (uint16_t)(int16_t)(int8_t)(d0b - d1b); /* 0x0190F2 sub.b d1,d0; 0x0190F4 ext.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->a[7] -= 6u;                          /* 0x0190E4 pea (a6); 0x0190F6 move.w d0,-(a7) */
        wr32(m, r->a[7] + 2u, a6);
        wr16(m, r->a[7], d0);
        return -1;                              /* 0x0190F8 (no capture reaches it yet, not counted) jsr $1c132.l */
    }
    r->a[7] += 4u;                              /* 0x019156 rts */
    return 0;
}

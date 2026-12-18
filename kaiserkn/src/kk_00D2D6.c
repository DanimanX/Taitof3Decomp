/* ROM 0x00D2D6: handle knockdown/KO bounce transition: set A5+0x6166=4 if A5+0x139A!=0, play sounds via Kk_00E690/00E696, spawn three task 0x26 effects via Kk_000CC4, clear bit 7 of A2+3, and exit to state 0x1B or 0x3D via 0x00CD80. */
#include "kk_auto.h"

/* ROM 0x00E696: if A2+0x60 >= 0, set A0 to sound table 0x00E73C and tail-branch to Kk_00E6A0. */
static int sKk_00E696(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) {                   /* 0x00E696..0x00E69A tst.w $60(a2) ; bmi.b $e6c2 */
        r->a[7] += 4u;                                             /* 0x00E6C2 rts */
        return 0;
    }
    r->a[0] = 0x0000E73Cu;                                         /* 0x00E69C lea.l $e73c(pc),a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E6A0 fall-through */
}

int Kk_00D2D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x00D2D6..0x00D2DA tst.b $139a(a5) ; beq.b $d2e2 */
        wr16(m, a5 + 0x6166u, 4u);                                 /* 0x00D2DC move.w #$4,$6166(a5) */
    }

    push_long(m, r, 0x0000D2E6u);                                  /* 0x00D2E2 jsr $e690(pc) */
    if (Kk_00E690(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0000D2EAu);                                  /* 0x00D2E6 jsr $e696(pc) */
    if (sKk_00E696(m, r) < 0) {
        return -1;
    }

    d0w = rd16(m, a2 + 4u);                                        /* 0x00D2EA move.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, r->d[0]);                                      /* 0x00D2EE move.l d0,-(a7) */
    push_word(m, r, 0x0026u);                                      /* 0x00D2F0 move.w #$26,-(a7) */
    push_long(m, r, 0x0000D2F8u);                                  /* 0x00D2F4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00D2F8 addq.l #$6,a7 */

    d0w = (uint16_t)(d0w + 0x0020u);                               /* 0x00D2FA addi.w #$20,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, r->d[0]);                                      /* 0x00D2FE move.l d0,-(a7) */
    push_word(m, r, 0x0026u);                                      /* 0x00D300 move.w #$26,-(a7) */
    push_long(m, r, 0x0000D308u);                                  /* 0x00D304 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00D308 addq.l #$6,a7 */

    d0w = (uint16_t)(d0w - 0x0040u);                               /* 0x00D30A subi.w #$40,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, r->d[0]);                                      /* 0x00D30E move.l d0,-(a7) */
    push_word(m, r, 0x0026u);                                      /* 0x00D310 move.w #$26,-(a7) */
    push_long(m, r, 0x0000D318u);                                  /* 0x00D314 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00D318 addq.l #$6,a7 */

    if ((rd8(m, a2 + 3u) & 0x80u) == 0u) {                         /* 0x00D31A..0x00D320 btst.b #$7,$3(a2) ; bne.b $d368 */
        /* 0x00D322 (no capture reaches it yet, not counted) -> 0x00D362 jsr $66de.w (task yield) */
        return -1;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x00D368 bclr.b #$7,$3(a2) */
    if (rd16(m, a2 + 0x56u) == 9u && rd8(m, a5 + 0x3C26u) != 0u) { /* 0x00D36E..0x00D37A */
        r->d[0] = set_word(r->d[0], 0x003Du);                      /* 0x00D384 move.w #$3d,d0 */
    } else {
        r->d[0] = set_word(r->d[0], 0x001Bu);                      /* 0x00D37C move.w #$1b,d0 */
    }
    return 0;                                                      /* 0x00D380 / 0x00D388 bra.w $cd80 (dispatcher, stack untouched) */
}

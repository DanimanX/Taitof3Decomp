/* ROM 0x00F04A: check fighter state/AI, attempt grabs via 0x007A58 when in range (<=0x38 or <=0x48), play SFX 0xAD, select anim 0x21 (>0x5A) or 0x17 (<=0x5A), and tail-jump to 0x005B72.
 * ROM 0x00F0B6: Ghidra's separate entry for the immediate word ($5a) of the cmpi.w #$5a,d0 at 0x00F0B4 inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x007A58: check throw/grab eligibility and direction, update facing/task state, and resolve throw reaction table pointer. */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_00F04A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x00F04A..0x00F050 btst.b #$7, $0(a2) ; bne.w $f364 */
        /* 0x00F364 takes over */
        r->pc = 0x00F364u;
        return 0;
    }

    push_long(m, r, 0x0000F058u);                                  /* 0x00F054 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F058..0x00F05E btst.b #$5, $1(a2) ; beq.b $f06a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F060 bclr.b #$5, $1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00F066 bra.w $ee56 (exit) */
    }

    push_long(m, r, 0x0000F06Eu);                                  /* 0x00F06A jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0038) {                                  /* 0x00F06E..0x00F072 cmpi.w #$38, d0 ; bgt.b $f082 */
        r->d[0] = 0u;                                              /* 0x00F074 moveq #$0, d0 */
        r->d[1] = 0u;                                              /* 0x00F076 moveq #$0, d1 */
        push_long(m, r, 0x0000F07Cu);                              /* 0x00F078 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if (((uint16_t)r->d[0] & 0x8000u) == 0u) {                 /* 0x00F07C..0x00F07E tst.w d0 ; bpl.w $f7a6 */
            r->pc = 0x00F7A6u;
            return 0;                                              /* 0x00F7A6 (exit) */
        }
    }

    push_long(m, r, 0x0000F086u);                                  /* 0x00F082 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0048) {                                  /* 0x00F086..0x00F08A cmpi.w #$48, d0 ; bgt.b $f09a */
        r->d[0] = 4u;                                              /* 0x00F08C moveq #$4, d0 */
        r->d[1] = 1u;                                              /* 0x00F08E moveq #$1, d1 */
        push_long(m, r, 0x0000F094u);                              /* 0x00F090 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if (((uint16_t)r->d[0] & 0x8000u) == 0u) {                 /* 0x00F094..0x00F096 tst.w d0 ; bpl.w $f846 */
            r->pc = 0x00F846u;
            return 0;                                              /* 0x00F846 (exit) */
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F09A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x00F09E move.w #$ad, d0 */
    push_long(m, r, 0x0000F0A8u);                                  /* 0x00F0A2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F0A8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000F0B0u);                                  /* 0x00F0AC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0000F0B4u);                                  /* 0x00F0B0 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w > 0x005A) {                                   /* 0x00F0B4..0x00F0B8 cmpi.w #$5a, d0 ; ble.b $f0c4 */
        wr16(m, a2 + 0x5Au, 0x0021u);                              /* 0x00F0BA move.w #$21, $5a(a2) */
        return Kk_00F0CA(m, r);                                    /* 0x00F0C0 jmp $5b72.w */
    }

    wr16(m, a2 + 0x5Au, 0x0017u);                                  /* 0x00F0C4 move.w #$17, $5a(a2) */
    return Kk_00F0CA(m, r);                                        /* 0x00F0CA jmp $5b72.w */
}

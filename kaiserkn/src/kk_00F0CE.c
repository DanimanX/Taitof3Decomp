/* ROM 0x00F0CE: check fighter state/AI, play sounds 0xAE and 0x83, select anim 0x22 or 0x18 by distance (>0x5B), and tail-jump to 0x005B76. */
#include "kk_auto.h"

int Kk_00F0CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x00F0CE..0x00F0D4 btst.b #$7,$0(a2) ; bne.w $f396 */
        /* 0x00F396 takes over */
        r->pc = 0x00F396u;
        return 0;
    }

    push_long(m, r, 0x0000F0DCu);                                  /* 0x00F0D8 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F0DC..0x00F0E2 btst.b #$5,$1(a2) ; beq.b $f0ee */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F0E4 bclr.b #$5,$1(a2) */
        r->pc = 0x00EE56u;
        return 0;                                                  /* 0x00F0EA bra.w $ee56 (exit) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F0EE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x00F0F2 move.w #$ae,d0 */
    push_long(m, r, 0x0000F0FCu);                                  /* 0x00F0F6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F0FC movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x00F100 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0083u);                          /* 0x00F104 move.w #$83,d0 */
    push_long(m, r, 0x0000F10Eu);                                  /* 0x00F108 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F10E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000F116u);                                  /* 0x00F112 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0000F11Au);                                  /* 0x00F116 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w > 0x005B) {                                   /* 0x00F11A..0x00F11E cmpi.w #$5b,d0 ; ble.b $f12a */
        wr16(m, a2 + 0x5Au, 0x0022u);                              /* 0x00F120 move.w #$22,$5a(a2) */
        return Kk_005B76(m, r);                                    /* 0x00F126 jmp $5b76.w */
    }

    wr16(m, a2 + 0x5Au, 0x0018u);                                  /* 0x00F12A move.w #$18,$5a(a2) */
    return Kk_005B76(m, r);                                        /* 0x00F130 jmp $5b76.w */
}

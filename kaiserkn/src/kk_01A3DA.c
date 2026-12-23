/* ROM 0x01A3DA: branch to 0x01A64E if A2+0 bit 7 is set; else run Kk_006A32 (exiting to 0x01A0EA if A2+1 bit 5 is set), play/trigger 0xB2 and 0x41 via Kk_007C16, update facing/distance via Kk_0076F0/Kk_007722, select move 0x23 or 0x19 at A2+0x5A, and tail-jump to Kk_005B7A. */
#include "kk_auto.h"

int Kk_01A3DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x01A3DA..0x01A3E0 btst.b #$7, $0(a2) ; bne.w $1a64e */
        { r->pc = 0x01A64Eu; return 0; }                                                  /* exits to 0x01A64E (stack untouched) */
    }

    push_long(m, r, 0x0001A3E8u);                                  /* 0x01A3E4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x01A3E8..0x01A3EE btst.b #$5, $1(a2) ; beq.b $1a3fa */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x01A3F0 bclr.b #$5, $1(a2) */
        { r->pc = 0x01A0EAu; return 0; }                                                  /* 0x01A3F6 bra.w $1a0ea (exits to dispatcher) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01A3FA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x01A3FE move.w #$b2, d0 */
    push_long(m, r, 0x0001A408u);                                  /* 0x01A402 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01A408 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01A40C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0041u);                          /* 0x01A410 move.w #$41, d0 */
    push_long(m, r, 0x0001A41Au);                                  /* 0x01A414 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01A41A movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0001A422u);                                  /* 0x01A41E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0001A426u);                                  /* 0x01A422 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x004C) {                     /* 0x01A426..0x01A42A cmpi.w #$4c, d0 ; ble.b $1a436 */
        wr16(m, a2 + 0x5Au, 0x0023u);                              /* 0x01A42C move.w #$23, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0019u);                              /* 0x01A436 move.w #$19, $5a(a2) */
    }

    return Kk_005B7A(m, r);                                        /* 0x01A432 / 0x01A43C jmp $5b7a.w */
}

/* ROM 0x01558E: run fighter AI check, cancel to 0x0153A4 if A2+1 bit 5 is set, else check close throw (0x007A58), play sound 0xAC, pick animation 0x20 or 0x16 by forward distance > 0x42, and tail-jump to 0x005B6E. */
#include "kk_auto.h"

int Kk_01558E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x01558E..0x015594 btst.b #$7,$0(a2) ; bne.w $15882 */
        /* 0x015882 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0001559Cu);                                  /* 0x015598 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x01559C..0x0155A2 btst.b #$5,$1(a2) ; beq.b $155ae */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x0155A4 bclr.b #$5,$1(a2) */
        return 0;                                                  /* 0x0155AA bra.w $153a4 (tail jump, stack untouched) */
    }

    push_long(m, r, 0x000155B2u);                                  /* 0x0155AE jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x0155B2..0x0155B6 cmpi.w #$40,d0 ; bgt.b $155c6 */
    if (dist <= 0x0040) {
        /* 0x0155B8 (no capture reaches it yet, not counted): Kk_007A58 not in kk_auto.h */
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x0155C6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                          /* 0x0155CA move.w #$ac,d0 */
    push_long(m, r, 0x000155D4u);                                  /* 0x0155CE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0155D4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x000155DCu);                                  /* 0x0155D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000155E0u);                                  /* 0x0155DC jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x0155E0..0x0155E4 cmpi.w #$42,d0 ; ble.b $155f0 */
    if (dist > 0x0042) {
        wr16(m, a2 + 0x5Au, 0x0020u);                              /* 0x0155E6 move.w #$20,$5a(a2) */
        return Kk_005B7A(m, r);                                    /* 0x0155EC jmp $5b6e.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
    }

    /* 0x0155F0 (no capture reaches it yet, not counted) */
    wr16(m, a2 + 0x5Au, 0x0016u);                                  /* 0x0155F0 move.w #$16,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x0155F6 jmp $5b6e.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
}

/* ROM 0x00F134: run fighter AI check, cancel to 0x00EE56 if A2+1 bit 5 is set, else play sounds 0xAE/0x84, pick animation 0x23 (with sound 0xA5, A2+0x5C=9) or 0x19 by forward distance > 0x4D, and tail-jump to 0x005B7A. */
#include "kk_auto.h"

int Kk_00F134(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x00F134..0x00F13A btst.b #$7,$0(a2) ; bne.w $f3f8 */
        r->pc = 0x0000F3F8u;
        return Kk_00F300(m, r);                                    /* its entry 0x00F3F8 */
    }

    push_long(m, r, 0x0000F142u);                                  /* 0x00F13E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F142..0x00F148 btst.b #$5,$1(a2) ; beq.b $f154 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F14A bclr.b #$5,$1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00F150 bra.w $ee56 (tail jump, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F154 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x00F158 move.w #$ae,d0 */
    push_long(m, r, 0x0000F162u);                                  /* 0x00F15C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F162 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x00F166 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0084u);                          /* 0x00F16A move.w #$84,d0 */
    push_long(m, r, 0x0000F174u);                                  /* 0x00F16E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F174 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000F17Cu);                                  /* 0x00F178 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0000F180u);                                  /* 0x00F17C jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x00F180..0x00F184 cmpi.w #$4d,d0 ; ble.b $f1a8 */
    if (dist > 0x004D) {
        push_long(m, r, r->d[0]);                                  /* 0x00F186 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00A5u);                      /* 0x00F18A move.w #$a5,d0 */
        push_long(m, r, 0x0000F194u);                              /* 0x00F18E jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x00F194 movem.l (a7)+,d0 */
        r->a[7] += 4u;

        wr16(m, a2 + 0x5Au, 0x0023u);                              /* 0x00F198 move.w #$23,$5a(a2) */
        wr16(m, a2 + 0x5Cu, 0x0009u);                              /* 0x00F19E move.w #$9,$5c(a2) */
        return Kk_005B7A(m, r);                                    /* 0x00F1A4 jmp $5b7a.w */
    }

    wr16(m, a2 + 0x5Au, 0x0019u);                                  /* 0x00F1A8 move.w #$19,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x00F1AE jmp $5b7a.w */
}

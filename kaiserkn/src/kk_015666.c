/* ROM 0x015666: run fighter AI check, cancel to 0x0153A4 if A2+1 bit 5 is set, else play sounds 0xAE and 0x2A, face opponent (0x0076F0), pick animation 0x22 or 0x18 by forward distance > 0x4D (0x007722), and tail-jump to 0x005B76. */
/* ROM 0x01597C: Ghidra's bogus entry inside the instruction at 0x015978 (jsr $7c16.l) of this routine (covered by this translation).
 * Bit 7 of A2+0 set: 0x01596A tail plays sounds 0xAE and 0x29, picks animation 0x40 (A2+0x34 != 0) or 0x36, and tail-jumps to 0x005CC0. */
#include "kk_auto.h"

int Kk_015666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x015666..0x01566C btst.b #$7, $0(a2) ; bne.w $1596a */
        /* 0x01596A tst.b (a2) ; 0x01596C bpl.w $15666 (not taken: bit 7 is set) */
        push_long(m, r, r->d[0]);                                  /* 0x015970 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x00AEu);                      /* 0x015974 move.w #$ae, d0 */
        push_long(m, r, 0x0001597Eu);                              /* 0x015978 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01597E movem.l (a7)+, d0 */
        r->a[7] += 4u;

        push_long(m, r, r->d[0]);                                  /* 0x015982 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x0029u);                      /* 0x015986 move.w #$29, d0 */
        push_long(m, r, 0x00015990u);                              /* 0x01598A jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x015990 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        if (rd32(m, a2 + 0x34u) != 0u) {                           /* 0x015994..0x015998 tst.l $34(a2) ; bne.b $159a4 */
            wr16(m, a2 + 0x5Au, 0x0040u);                          /* 0x0159A4 move.w #$40, $5a(a2) */
        } else {
            wr16(m, a2 + 0x5Au, 0x0036u);                          /* 0x01599A move.w #$36, $5a(a2) */
        }
        return Kk_005CC0(m, r);                                    /* 0x0159A0 / 0x0159AA jmp $5cc0.w */
    }

    push_long(m, r, 0x00015674u);                                  /* 0x015670 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x015674..0x01567A btst.b #$5, $1(a2) ; beq.b $15686 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x01567C bclr.b #$5, $1(a2) */
        return 0;                                                  /* 0x015682 bra.w $153a4 (tail jump, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015686 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x01568A move.w #$ae, d0 */
    push_long(m, r, 0x00015694u);                                  /* 0x01568E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015694 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x015698 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x002Au);                          /* 0x01569C move.w #$2a, d0 */
    push_long(m, r, 0x000156A6u);                                  /* 0x0156A0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0156A6 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x000156AEu);                                  /* 0x0156AA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000156B2u);                                  /* 0x0156AE jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x0156B2..0x0156B6 cmpi.w #$4d, d0 ; ble.b $156c2 */
    if (dist > 0x004D) {
        wr16(m, a2 + 0x5Au, 0x0022u);                              /* 0x0156B8 move.w #$22, $5a(a2) */
    } else {
        /* 0x0156C2 (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x5Au, 0x0018u);
    }
    return Kk_005B76(m, r);                                        /* 0x0156BE / 0x0156C8 jmp $5b76.w */
}

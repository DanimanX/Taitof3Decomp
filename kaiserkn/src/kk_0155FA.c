/* ROM 0x0155FA: run fighter AI check, cancel to 0x0153A4 if A2+1 bit 5 is set, else check close throw (0x007A58), play sound 0xAD, pick animation 0x21 or 0x17 by forward distance > 0x48, and tail-jump to 0x005B72. */
#include "kk_auto.h"

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_0155FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t dist;

    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x0155FA..0x015600 btst.b #$7,$0(a2) ; bne.w $158f6 */
        r->pc = 0x0158F6u;                                     /* goes on in the file of 0x0158F6 */
        return 0;
    }

    push_long(m, r, 0x00015608u);                                  /* 0x015604 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x015608..0x01560E btst.b #$5,$1(a2) ; beq.b $1561a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x015610 bclr.b #$5,$1(a2) */
        { r->pc = 0x0153A4u; return 0; }                                                  /* 0x015616 bra.w $153a4 (tail jump, stack untouched) */
    }

    push_long(m, r, 0x0001561Eu);                                  /* 0x01561A jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x01561E..0x015622 cmpi.w #$44,d0 ; bgt.b $15632 */
    if (dist <= 0x0044) {
        r->d[0] = 0x0Eu;                                           /* 0x015624 moveq #$e,d0 */
        r->d[1] = 0u;                                              /* 0x015626 moveq #$0,d1 */
        push_long(m, r, 0x0001562Cu);                              /* 0x015628 jsr $7a58.w */
        if (check_ground_throw(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x01562C..0x01562E tst.w d0 ; bpl.w $161d8 */
            r->pc = 0x0161D8u;                                     /* the throw: another routine (stack untouched) */
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x015632 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x015636 move.w #$ad,d0 */
    push_long(m, r, 0x00015640u);                                  /* 0x01563A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015640 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015648u);                                  /* 0x015644 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0001564Cu);                                  /* 0x015648 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    dist = (int16_t)(uint16_t)r->d[0];                             /* 0x01564C..0x015650 cmpi.w #$48,d0 ; ble.b $1565c */
    if (dist > 0x0048) {
        wr16(m, a2 + 0x5Au, 0x0021u);                              /* 0x015652 move.w #$21,$5a(a2) */
        return Kk_005B7A(m, r);                                    /* 0x015658 jmp $5b72.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
    }

    wr16(m, a2 + 0x5Au, 0x0017u);                                  /* 0x01565C move.w #$17,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x015662 jmp $5b72.w (same as 0x005B7A: moveq #4,d7 ; bra $5b7c) */
}

/* ROM 0x01597C: also translated in this file (lines with its addresses) */
/* ROM 0x015666: run fighter AI check, cancel to 0x0153A4 if A2+1 bit 5 is set, else play sounds 0xAE and 0x2A, face opponent (0x0076F0), pick animation 0x22 or 0x18 by forward distance > 0x4D (0x007722), and tail-jump to 0x005B76. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_015666(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x01596Au) goto L_01596A;
L_015666:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01596A;                     /* 0x015666..0x01566C btst.b #$7, $0(a2) ; bne.w $1596a */
    push_long(m, r, 0x015674u);                                        /* 0x015670 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_015686;             /* 0x015674..0x01567A btst.b #$5, $1(a2) ; beq.b $15686 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01567C..0x015682 bclr.b #$5, $1(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
L_015686:
    if (play_sound(m, r, 0xAEu, 0x015694u) < 0) return -1;             /* 0x015686..0x015694 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x2Au, 0x0156A6u) < 0) return -1;             /* 0x015698..0x0156A6 jsr $7c16.l, sound 0x2A */
    push_long(m, r, 0x0156AEu);                                        /* 0x0156AA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0156B2u);                                        /* 0x0156AE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4D) goto L_0156C2;             /* 0x0156B2..0x0156B6 cmpi.w #$4d, d0 ; ble.b $156c2 */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x0156B8..0x0156BE move.w #$22, $5a(a2) ; jmp $5b76.w */
    return tail(m, r, Kk_005B76, 0x005B76u);
L_0156C2:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x0156C2..0x0156C8 move.w #$18, $5a(a2) ; jmp $5b76.w */
    return tail(m, r, Kk_005B76, 0x005B76u);
L_01596A:
    if ((int8_t)rd8(m, a2) >= 0) goto L_015666;                        /* 0x01596A..0x01596C tst.b (a2) ; bpl.w $15666 */
    if (play_sound(m, r, 0xAEu, 0x01597Eu) < 0) return -1;             /* 0x015970..0x01597E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x29u, 0x015990u) < 0) return -1;             /* 0x015982..0x015990 jsr $7c16.l, sound 0x29 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0159A4;                      /* 0x015994..0x015998 tst.l $34(a2) ; bne.b $159a4 */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x01599A..0x0159A0 move.w #$36, $5a(a2) ; jmp $5cc0.w */
    return tail(m, r, Kk_005CC0, 0x005CC0u);
L_0159A4:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x0159A4..0x0159AA move.w #$40, $5a(a2) ; jmp $5cc0.w */
    return tail(m, r, Kk_005CC0, 0x005CC0u);
}

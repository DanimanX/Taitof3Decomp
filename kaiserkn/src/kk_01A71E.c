/* ROM 0x01A71E, 0x01A76A, 0x01A7B0: three attacks on the ground, with a far and a near version by the distance to the opponent (0x007722). */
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

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_01A71E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A76Au: goto L_01A76A;
    case 0x01A7B0u: goto L_01A7B0;
    default: goto L_01A71E;
    }
L_01A71E:
    push_long(m, r, 0x01A722u);                                        /* 0x01A71E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3E) goto L_01A736;              /* 0x01A722..0x01A726 cmpi.w #$3e, d0 ; bgt.b $1a736 */
    r->d[0] = 0x1Au;                                                   /* 0x01A728 moveq #$1a, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01A72A moveq #$0, d1 */
    push_long(m, r, 0x01A730u);                                        /* 0x01A72C jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01AE8Au; return 0; } /* 0x01A730..0x01A732 tst.w d0 ; bpl.w $1ae8a */
L_01A736:
    if (play_sound(m, r, 0xB1u, 0x01A744u) < 0) return -1;             /* 0x01A736..0x01A744 jsr $7c16.l, sound 0xB1 */
    push_long(m, r, 0x01A74Cu);                                        /* 0x01A748 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A750u);                                        /* 0x01A74C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x3C) goto L_01A760;             /* 0x01A750..0x01A754 cmpi.w #$3c, d0 ; ble.b $1a760 */
    wr16(m, a2 + 0x5Au, 0x0026u);                                      /* 0x01A756..0x01A75C move.w #$26, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01A760:
    wr16(m, a2 + 0x5Au, 0x001Cu);                                      /* 0x01A760..0x01A766 move.w #$1c, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01A76A:
    if (play_sound(m, r, 0xB2u, 0x01A778u) < 0) return -1;             /* 0x01A76A..0x01A778 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01A78Au) < 0) return -1;             /* 0x01A77C..0x01A78A jsr $7c16.l, sound 0x40 */
    push_long(m, r, 0x01A792u);                                        /* 0x01A78E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A796u);                                        /* 0x01A792 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x32) goto L_01A7A6;             /* 0x01A796..0x01A79A cmpi.w #$32, d0 ; ble.b $1a7a6 */
    wr16(m, a2 + 0x5Au, 0x0027u);                                      /* 0x01A79C..0x01A7A2 move.w #$27, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01A7A6:
    wr16(m, a2 + 0x5Au, 0x001Du);                                      /* 0x01A7A6..0x01A7AC move.w #$1d, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01A7B0:
    if (play_sound(m, r, 0xB2u, 0x01A7BEu) < 0) return -1;             /* 0x01A7B0..0x01A7BE jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01A7D0u) < 0) return -1;             /* 0x01A7C2..0x01A7D0 jsr $7c16.l, sound 0x40 */
    push_long(m, r, 0x01A7D8u);                                        /* 0x01A7D4 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A7DCu);                                        /* 0x01A7D8 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x56) goto L_01A7EC;             /* 0x01A7DC..0x01A7E0 cmpi.w #$56, d0 ; ble.b $1a7ec */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01A7E2..0x01A7E8 move.w #$28, $5a(a2) ; bra.w $1a926 */
    r->pc = 0x01A926u; return 0;
L_01A7EC:
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x01A7EC..0x01A7F2 move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}

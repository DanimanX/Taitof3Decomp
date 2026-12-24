/* ROM 0x012A6E: fighter move code reached through the jump table at 0x012392: 0x012A6E (animation 0x25/0x1B, sound
 * 0xB0). */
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

int Kk_012A6E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x012A72u);                                        /* 0x012A6E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012A84;             /* 0x012A72..0x012A78 btst.b #$5, $1(a2) ; beq.b $12a84 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012A7A..0x012A80 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012A84:
    push_long(m, r, 0x012A88u);                                        /* 0x012A84 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x4C) goto L_012A9C;              /* 0x012A88..0x012A8C cmpi.w #$4c, d0 ; bgt.b $12a9c */
    r->d[0] = 0x9u;                                                    /* 0x012A8E moveq #$9, d0 */
    r->d[1] = 0x0u;                                                    /* 0x012A90 moveq #$0, d1 */
    push_long(m, r, 0x012A96u);                                        /* 0x012A92 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0131F6u; return 0; } /* 0x012A96..0x012A98 tst.w d0 ; bpl.w $131f6 */
L_012A9C:
    if (play_sound(m, r, 0xB0u, 0x012AAAu) < 0) return -1;             /* 0x012A9C..0x012AAA jsr $7c16.l, sound 0xB0 */
    push_long(m, r, 0x012AB2u);                                        /* 0x012AAE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012AB6u);                                        /* 0x012AB2 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x40) goto L_012AC6;             /* 0x012AB6..0x012ABA cmpi.w #$40, d0 ; ble.b $12ac6 */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x012ABC..0x012AC2 move.w #$25, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_012AC6:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x012AC6..0x012ACC move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}

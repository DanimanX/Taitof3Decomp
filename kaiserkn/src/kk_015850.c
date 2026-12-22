/* ROM 0x015850: attack 0x33 (0x3D when it moves sideways) of a fighter in the air; on the ground it goes to 0x015552, the
 * ground form 0x15. Kk_015552 keeps its older captures, which cross several frames. */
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

int Kk_015850(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015552u: goto L_015552;
    default: goto L_015850;
    }
L_015552:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_015850;                     /* 0x015552..0x015558 btst.b #$7, $0(a2) ; bne.w $15850 */
    push_long(m, r, 0x015560u);                                        /* 0x01555C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_015572;             /* 0x015560..0x015566 btst.b #$5, $1(a2) ; beq.b $15572 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x015568..0x01556E bclr.b #$5, $1(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
L_015572:
    if (play_sound(m, r, 0xABu, 0x015580u) < 0) return -1;             /* 0x015572..0x015580 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x015584..0x01558A move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_015850:
    if ((int8_t)rd8(m, a2) >= 0) goto L_015552;                        /* 0x015850..0x015852 tst.b (a2) ; bpl.w $15552 */
    if (play_sound(m, r, 0xABu, 0x015864u) < 0) return -1;             /* 0x015856..0x015864 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_015878;                      /* 0x015868..0x01586C tst.l $34(a2) ; bne.b $15878 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01586E..0x015874 move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_015878:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x015878..0x01587E move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
}

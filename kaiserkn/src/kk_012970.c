/* ROM 0x012970: fighter move code reached after 0x01296A: one entry per handler: 0x012970 (animation 0x35/0x3F, sound
 * 0xB1), 0x01299C (animation 0x36/0x40, sound 0xB2/0x04), 0x0129E0 (animation 0x37/0x41, sound 0xB2/0x06). */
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

int Kk_012970(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01299Cu: goto L_01299C;
    case 0x0129E0u: goto L_0129E0;
    default: goto L_012970;
    }
L_012970:
    if (play_sound(m, r, 0xB1u, 0x01297Eu) < 0) return -1;             /* 0x012970..0x01297E jsr $7c16.l, sound 0xB1 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012992;                      /* 0x012982..0x012986 tst.l $34(a2) ; bne.b $12992 */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x012988..0x01298E move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_012992:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x012992..0x012998 move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01299C:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01271Cu; return 0; }      /* 0x01299C..0x01299E tst.b (a2) ; bpl.w $1271c */
    if (play_sound(m, r, 0xB2u, 0x0129B0u) < 0) return -1;             /* 0x0129A2..0x0129B0 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x04u, 0x0129C2u) < 0) return -1;             /* 0x0129B4..0x0129C2 jsr $7c16.l, sound 0x04 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0129D6;                      /* 0x0129C6..0x0129CA tst.l $34(a2) ; bne.b $129d6 */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x0129CC..0x0129D2 move.w #$36, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_0129D6:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x0129D6..0x0129DC move.w #$40, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_0129E0:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012782u; return 0; }      /* 0x0129E0..0x0129E2 tst.b (a2) ; bpl.w $12782 */
    if (play_sound(m, r, 0xB2u, 0x0129F4u) < 0) return -1;             /* 0x0129E6..0x0129F4 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x06u, 0x012A06u) < 0) return -1;             /* 0x0129F8..0x012A06 jsr $7c16.l, sound 0x06 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012A1A;                      /* 0x012A0A..0x012A0E tst.l $34(a2) ; bne.b $12a1a */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x012A10..0x012A16 move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_012A1A:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x012A1A..0x012A20 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}

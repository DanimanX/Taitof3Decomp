/* ROM 0x013F74: aerial attack 0x34/0x3E */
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

int Kk_013F74(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x013C46u; return 0; }      /* 0x013F74..0x013F76 tst.b (a2) ; bpl.w $13c46 */
    push_long(m, r, 0x013F7Eu);                                        /* 0x013F7A jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013F90;             /* 0x013F7E..0x013F84 btst.b #$5, $1(a2) ; beq.b $13f90 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013F86..0x013F8C bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013F90:
    if (play_sound(m, r, 0xACu, 0x013F9Eu) < 0) return -1;             /* 0x013F90..0x013F9E jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_013FB2;                      /* 0x013FA2..0x013FA6 tst.l $34(a2) ; bne.b $13fb2 */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x013FA8..0x013FAE move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_013FB2:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x013FB2..0x013FB8 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}

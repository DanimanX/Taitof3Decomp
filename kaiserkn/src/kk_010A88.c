/* ROM 0x010A88: aerial attack 0x37/0x41 with the command throw checked first */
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

int Kk_010A88(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01072Eu; return 0; }      /* 0x010A88..0x010A8A tst.b (a2) ; bpl.w $1072e */
    push_long(m, r, 0x010A92u);                                        /* 0x010A8E jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_010AA4;             /* 0x010A92..0x010A98 btst.b #$5, $1(a2) ; beq.b $10aa4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x010A9A..0x010AA0 bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_010AA4:
    push_long(m, r, 0x010AA8u);                                        /* 0x010AA4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_010AE4;              /* 0x010AA8..0x010AAC cmpi.w #$48, d0 ; bgt.b $10ae4 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x010AAE move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x010AB6 sub.w $8(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] < -0x30) goto L_010AE4;             /* 0x010ABA..0x010ABE cmpi.w #$ffd0, d0 ; blt.b $10ae4 */
    if ((int16_t)(uint16_t)r->d[0] > 0x10) goto L_010AE4;              /* 0x010AC0..0x010AC4 cmpi.w #$10, d0 ; bgt.b $10ae4 */
    r->a[0] = 0x010B10u;                                               /* 0x010AC6 lea.l $10b10(pc), a0 ; DATA 0x010B10-0x010B1B: two command strings of 6 bytes, read by 0x0077E4 */
    r->a[1] = 0x010B16u;                                               /* 0x010ACA lea.l $10b16(pc), a1 */
    push_long(m, r, 0x010AD2u);                                        /* 0x010ACE jsr $77e4.w */
    if (Kk_0077E4(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_010AE4;                 /* 0x010AD2..0x010AD4 tst.w d0 ; bmi.b $10ae4 */
    r->d[0] = 0x6u;                                                    /* 0x010AD6 moveq #$6, d0 */
    r->d[1] = 0x2u;                                                    /* 0x010AD8 moveq #$2, d1 */
    push_long(m, r, 0x010ADEu);                                        /* 0x010ADA jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0115F0u; return 0; } /* 0x010ADE..0x010AE0 tst.w d0 ; bpl.w $115f0 */
L_010AE4:
    if (play_sound(m, r, 0xB2u, 0x010AF2u) < 0) return -1;             /* 0x010AE4..0x010AF2 jsr $7c16.l, sound 0xB2 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_010B06;                      /* 0x010AF6..0x010AFA tst.l $34(a2) ; bne.b $10b06 */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x010AFC..0x010B02 move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_010B06:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x010B06..0x010B0C move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}

/* ROM 0x0173B6: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x0173B6
 * (animation 0x2F, sound 0xAC), 0x0173E8 (animation 0x30, sound 0xAD), 0x01741A (animation 0x31, sound 0xAE/0x5B). */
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

int Kk_0173B6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0173E8u: goto L_0173E8;
    case 0x01741Au: goto L_01741A;
    default: goto L_0173B6;
    }
L_0173B6:
    push_long(m, r, 0x0173BAu);                                        /* 0x0173B6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0173CC;             /* 0x0173BA..0x0173C0 btst.b #$5, $1(a2) ; beq.b $173cc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0173C2..0x0173C8 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_0173CC:
    if (play_sound(m, r, 0xACu, 0x0173DAu) < 0) return -1;             /* 0x0173CC..0x0173DA jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x0173DE..0x0173E4 move.w #$2f, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_0173E8:
    push_long(m, r, 0x0173ECu);                                        /* 0x0173E8 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0173FE;             /* 0x0173EC..0x0173F2 btst.b #$5, $1(a2) ; beq.b $173fe */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0173F4..0x0173FA bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_0173FE:
    if (play_sound(m, r, 0xADu, 0x01740Cu) < 0) return -1;             /* 0x0173FE..0x01740C jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x017410..0x017416 move.w #$30, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01741A:
    push_long(m, r, 0x01741Eu);                                        /* 0x01741A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_017430;             /* 0x01741E..0x017424 btst.b #$5, $1(a2) ; beq.b $17430 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x017426..0x01742C bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_017430:
    if (play_sound(m, r, 0xAEu, 0x01743Eu) < 0) return -1;             /* 0x017430..0x01743E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x5Bu, 0x017450u) < 0) return -1;             /* 0x017442..0x017450 jsr $7c16.l, sound 0x5B */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x017454..0x01745A move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}

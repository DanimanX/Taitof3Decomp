/* ROM 0x01271C: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x01271C
 * (animation 0x22/0x18, sound 0xB2/0x04), 0x012782 (animation 0x23/0x19, sound 0xB2/0x06), 0x0127E8 (animation 0x29,
 * sound 0xAF), 0x01281A (animation 0x2A, sound 0xB0), 0x01284C (animation 0x2B, sound 0xB1). */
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

int Kk_01271C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012782u: goto L_012782;
    case 0x0127E8u: goto L_0127E8;
    case 0x01281Au: goto L_01281A;
    case 0x01284Cu: goto L_01284C;
    default: goto L_01271C;
    }
L_01271C:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01299Cu; return 0; }   /* 0x01271C..0x012722 btst.b #$7, $0(a2) ; bne.w $1299c */
    push_long(m, r, 0x01272Au);                                        /* 0x012726 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01273C;             /* 0x01272A..0x012730 btst.b #$5, $1(a2) ; beq.b $1273c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012732..0x012738 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_01273C:
    if (play_sound(m, r, 0xB2u, 0x01274Au) < 0) return -1;             /* 0x01273C..0x01274A jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x04u, 0x01275Cu) < 0) return -1;             /* 0x01274E..0x01275C jsr $7c16.l, sound 0x04 */
    push_long(m, r, 0x012764u);                                        /* 0x012760 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012768u);                                        /* 0x012764 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x57) goto L_012778;             /* 0x012768..0x01276C cmpi.w #$57, d0 ; ble.b $12778 */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x01276E..0x012774 move.w #$22, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_012778:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x012778..0x01277E move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_012782:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x0129E0u; return 0; }   /* 0x012782..0x012788 btst.b #$7, $0(a2) ; bne.w $129e0 */
    push_long(m, r, 0x012790u);                                        /* 0x01278C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0127A2;             /* 0x012790..0x012796 btst.b #$5, $1(a2) ; beq.b $127a2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012798..0x01279E bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_0127A2:
    if (play_sound(m, r, 0xB2u, 0x0127B0u) < 0) return -1;             /* 0x0127A2..0x0127B0 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x06u, 0x0127C2u) < 0) return -1;             /* 0x0127B4..0x0127C2 jsr $7c16.l, sound 0x06 */
    push_long(m, r, 0x0127CAu);                                        /* 0x0127C6 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0127CEu);                                        /* 0x0127CA jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x57) goto L_0127DE;             /* 0x0127CE..0x0127D2 cmpi.w #$57, d0 ; ble.b $127de */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x0127D4..0x0127DA move.w #$23, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_0127DE:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x0127DE..0x0127E4 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_0127E8:
    push_long(m, r, 0x0127ECu);                                        /* 0x0127E8 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0127FE;             /* 0x0127EC..0x0127F2 btst.b #$5, $1(a2) ; beq.b $127fe */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0127F4..0x0127FA bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_0127FE:
    if (play_sound(m, r, 0xAFu, 0x01280Cu) < 0) return -1;             /* 0x0127FE..0x01280C jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x012810..0x012816 move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01281A:
    push_long(m, r, 0x01281Eu);                                        /* 0x01281A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012830;             /* 0x01281E..0x012824 btst.b #$5, $1(a2) ; beq.b $12830 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012826..0x01282C bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012830:
    if (play_sound(m, r, 0xB0u, 0x01283Eu) < 0) return -1;             /* 0x012830..0x01283E jsr $7c16.l, sound 0xB0 */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x012842..0x012848 move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01284C:
    push_long(m, r, 0x012850u);                                        /* 0x01284C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012862;             /* 0x012850..0x012856 btst.b #$5, $1(a2) ; beq.b $12862 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012858..0x01285E bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012862:
    if (play_sound(m, r, 0xB1u, 0x012870u) < 0) return -1;             /* 0x012862..0x012870 jsr $7c16.l, sound 0xB1 */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x012874..0x01287A move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
}

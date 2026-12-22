/* ROM 0x016E24: ground attack and close throw check. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_016E24(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x016E32u: goto L_016E32;
    case 0x016E48u: goto L_016E48;
    case 0x016E56u: goto L_016E56;
    case 0x016E6Au: goto L_016E6A;
    case 0x016E72u: goto L_016E72;
    case 0x016E76u: goto L_016E76;
    default: goto L_016E24;
    }

L_016E24:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x0170F0u);   /* 0x016E24 btst.b #$7, $0(a2); 0x016E2A bne.w $170f0 */
    push_long(m, r, 0x016E32u);                                        /* 0x016E2E jsr $6a32.w */
    return leave(r, 0x006A32u);
L_016E32:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x016E32 btst.b #$5, $1(a2); 0x016E38 beq.b $16e44 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x016E3A bclr.b #$5, $1(a2) */
        return leave(r, 0x016B3Eu);                                    /* 0x016E40 bra.w $16b3e */
    }
    push_long(m, r, 0x016E48u);                                        /* 0x016E44 jsr $7722.w */
    return leave(r, 0x007722u);
L_016E48:
    if ((int16_t)r->d[0] > 0x42) goto L_016E5C;                        /* 0x016E48 cmpi.w #$42, d0; 0x016E4C bgt.b $16e5c */
    r->d[0] = 0x12u;                                                   /* 0x016E4E moveq #$12, d0 */
    r->d[1] = 0u;                                                      /* 0x016E50 moveq #$0, d1 */
    push_long(m, r, 0x016E56u);                                        /* 0x016E52 jsr $7a58.w */
    return leave(r, 0x007A58u);
L_016E56:
    if ((int16_t)r->d[0] >= 0) return leave(r, 0x0179B4u);             /* 0x016E56 tst.w d0; 0x016E58 bpl.w $179b4 */
L_016E5C:
    push_long(m, r, r->d[0]);                                          /* 0x016E5C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xADu);                                /* 0x016E60 move.w #$ad, d0 */
    push_long(m, r, 0x016E6Au);                                        /* 0x016E64 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016E6A:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016E6A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x016E72u);                                        /* 0x016E6E jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_016E72:
    push_long(m, r, 0x016E76u);                                        /* 0x016E72 jsr $7722.w */
    return leave(r, 0x007722u);
L_016E76:
    if ((int16_t)r->d[0] <= 0x50) return leave(r, 0x016E86u);          /* 0x016E76 cmpi.w #$50, d0; 0x016E7A ble.b $16e86 */
    wr16(m, r->a[2] + 0x5Au, 0x21u);                                   /* 0x016E7C move.w #$21, $5a(a2) */
    return leave(r, 0x016E82u);
}

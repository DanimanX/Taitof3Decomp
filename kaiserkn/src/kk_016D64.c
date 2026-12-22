/* ROM 0x016D64: ground attack selection and cancellation. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_016D64(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x016D72u: goto L_016D72;
    case 0x016D92u: goto L_016D92;
    case 0x016D9Au: goto L_016D9A;
    case 0x016D9Eu: goto L_016D9E;
    default: goto L_016D64;
    }

L_016D64:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x01708Cu);   /* 0x016D64 btst.b #$7, $0(a2); 0x016D6A bne.w $1708c */
    push_long(m, r, 0x016D72u);                                        /* 0x016D6E jsr $6a32.w */
    return leave(r, 0x006A32u);
L_016D72:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x016D72 btst.b #$5, $1(a2); 0x016D78 beq.b $16d84 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x016D7A bclr.b #$5, $1(a2) */
        return leave(r, 0x016B3Eu);                                    /* 0x016D80 bra.w $16b3e */
    }
    push_long(m, r, r->d[0]);                                          /* 0x016D84 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xABu);                                /* 0x016D88 move.w #$ab, d0 */
    push_long(m, r, 0x016D92u);                                        /* 0x016D8C jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016D92:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016D92 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x016D9Au);                                        /* 0x016D96 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_016D9A:
    push_long(m, r, 0x016D9Eu);                                        /* 0x016D9A jsr $7722.w */
    return leave(r, 0x007722u);
L_016D9E:
    if ((int16_t)r->d[0] > 0x46) {                                     /* 0x016D9E cmpi.w #$46, d0; 0x016DA2 ble.b $16dae */
        wr16(m, r->a[2] + 0x5Au, 0x1Fu);                               /* 0x016DA4 move.w #$1f, $5a(a2) */
        return leave(r, 0x005BF0u);                                    /* 0x016DAA jmp $5bf0.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x15u);                                   /* 0x016DAE move.w #$15, $5a(a2) */
    return leave(r, 0x005BF0u);                                        /* 0x016DB4 jmp $5bf0.w */
}

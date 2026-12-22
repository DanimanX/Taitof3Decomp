/* ROM 0x01C7F0, 0x01C7FE: moves 59, 60 of the fighter move table 0x01B8C6. */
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

int Kk_01C7F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C7FEu: goto L_01C7FE;
    case 0x01C890u: goto L_01C890;
    default: goto L_01C7F0;
    }
L_01C7F0:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x01C7F0 move.w #$5d, $5a(a2) */
    r->d[6] = 0x60000u;                                                /* 0x01C7F6..0x01C7FC move.l #$60000, d6 ; bra.b $1c80a */
    goto L_01C80A;
L_01C7FE:
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x01C7FE move.w #$5e, $5a(a2) */
    r->d[6] = 0x90000u;                                                /* 0x01C804 move.l #$90000, d6 */
L_01C80A:
    push_long(m, r, 0x01C80Eu);                                        /* 0x01C80A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x6Eu, 0x01C81Cu) < 0) return -1;             /* 0x01C80E..0x01C81C jsr $7c16.l, sound 0x6E */
    if (play_sound(m, r, 0xAEu, 0x01C82Eu) < 0) return -1;             /* 0x01C820..0x01C82E jsr $7c16.l, sound 0xAE */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C832 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C836 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C83A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C83E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                      /* 0x01C842 move.w #$2, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C848 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C84C clr.w $54(a2) */
    push_long(m, r, 0x01C854u);                                        /* 0x01C850 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[7] = 0x0u;                                                    /* 0x01C854 moveq #$0, d7 */
L_01C856:
    if ((uint16_t)r->d[7] != 0u) goto L_01C882;                        /* 0x01C856..0x01C858 tst.w d7 ; bne.b $1c882 */
    if (rd32(m, a2 + 0x40u) != 0u) goto L_01C888;                      /* 0x01C85A..0x01C85E tst.l $40(a2) ; bne.b $1c888 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01C888;                  /* 0x01C860..0x01C864 tst.b $6(a4) ; beq.b $1c888 */
    wr32(m, a2 + 0x3Cu, r->d[6]);                                      /* 0x01C866 move.l d6, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x01C86A move.l #$ffffa000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01C872 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x01C878 move.w #$30, $a8(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01C87E..0x01C880 moveq #$ff, d7 ; bra.b $1c888 */
    goto L_01C888;
L_01C882:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01C896;                      /* 0x01C882..0x01C886 tst.l $8(a2) ; beq.b $1c896 */
L_01C888:
    push_long(m, r, r->d[6]);                                          /* 0x01C888 movem.l d6, -(a7) */
    push_long(m, r, 0x01C890u);                                        /* 0x01C88C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C890:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01C890 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01C856;                                                     /* 0x01C894 bra.b $1c856 */
L_01C896:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01C896..0x01C89A clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}

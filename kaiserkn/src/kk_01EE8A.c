/* ROM 0x01EE8A: initialize fighter state 0x4F on A2 (sounds 0xB5/0x69 via Kk_007C16, anim via Kk_0066D0, facing via Kk_0076F0), run Kk_0066DE until A2+0x5E != 0, clear A2+0x5C, and tail-jump via ($78,A2). */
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

int Kk_01EE8A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01EEF0u: goto L_01EEF0;
    default: goto L_01EE8A;
    }
L_01EE8A:
    wr16(m, a2 + 0x5Au, 0x004Fu);                                      /* 0x01EE8A move.w #$4f, $5a(a2) */
    if (play_sound(m, r, 0xB5u, 0x01EE9Eu) < 0) return -1;             /* 0x01EE90..0x01EE9E jsr $7c16.l, sound 0xB5 */
    if (play_sound(m, r, 0x69u, 0x01EEB0u) < 0) return -1;             /* 0x01EEA2..0x01EEB0 jsr $7c16.l, sound 0x69 */
    push_long(m, r, 0x01EEB8u);                                        /* 0x01EEB4 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01EEBCu);                                        /* 0x01EEB8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01EEBC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01EEC0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01EEC4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01EEC8 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01EECC clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01EED0 clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01EED4 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01EED8 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01EEDC clr.w $5e(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01EEE0 move.w #$b, $10(a2) */
L_01EEE6:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01EEF2;                      /* 0x01EEE6..0x01EEEA tst.w $5e(a2) ; bne.b $1eef2 */
    push_long(m, r, 0x01EEF0u);                                        /* 0x01EEEC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01EEF0:
    goto L_01EEE6;                                                     /* 0x01EEF0 bra.b $1eee6 */
L_01EEF2:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01EEF2 clr.w $5c(a2) */
    r->pc = rd32(m, a2 + 0x78u);                                       /* 0x01EEF6 jmp ([$78, a2]) */
    return 0;
}

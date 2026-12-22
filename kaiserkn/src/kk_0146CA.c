/* ROM 0x0146CA: init fighter anim 0x48 (height 0x58, state 6, prio 0xB), loop Kk_0066DE applying SFX 0x19/0xAE & jump velocity when A4+6 != 0 or X-step table 0x0147AE when A4+0 == A2+0x62, exiting via 0x005A70/0x005D4A. */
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

int Kk_0146CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014796u: goto L_014796;
    default: goto L_0146CA;
    }
L_0146CA:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x0146CA move.w #$48, $5a(a2) */
    push_long(m, r, 0x0146D4u);                                        /* 0x0146D0 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0146D4 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x0146DA move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0146E0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0146E4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0146E8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0146EC clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x0146F0 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0146F6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0146FA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x014700 clr.w $54(a2) */
    r->a[1] = 0x0147AEu;                                               /* 0x014704 lea.l $147ae(pc), a1 */
L_014708:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_0147A6;                      /* 0x014708..0x01470C tst.w $54(a2) ; bne.w $147a6 */
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01479E;              /* 0x014710..0x014714 tst.l $8(a2) ; ble.w $1479e */
    if (rd16(m, a2 + 0x3Cu) != 0u) goto L_01478E;                      /* 0x014718..0x01471C tst.w $3c(a2) ; bne.b $1478e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_014772;                  /* 0x01471E..0x014722 tst.b $6(a4) ; beq.b $14772 */
    if (play_sound(m, r, 0x19u, 0x014732u) < 0) return -1;             /* 0x014724..0x014732 jsr $7c16.l, sound 0x19 */
    if (play_sound(m, r, 0xAEu, 0x014744u) < 0) return -1;             /* 0x014736..0x014744 jsr $7c16.l, sound 0xAE */
    wr32(m, a2 + 0x08u, 0x600000u);                                    /* 0x014748 move.l #$600000, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFC0000u);                                  /* 0x014750 move.l #$fffc0000, $3c(a2) */
    wr32(m, a2 + 0x34u, 0xFFFC0000u);                                  /* 0x014758 move.l #$fffc0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01478E;             /* 0x014760..0x014766 btst.b #$0, $c(a2) ; bne.b $1478e */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x014768..0x014770 move.l #$40000, $34(a2) ; bra.b $1478e */
    goto L_01478E;
L_014772:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x014772 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01478E;       /* 0x014776..0x01477A cmp.w $62(a2), d0 ; bne.b $1478e */
    r->a[1] += 0x0002u;                                                /* 0x01477C addq.w #$2, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x01477E move.w (a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01478A;             /* 0x014780..0x014786 btst.b #$0, $c(a2) ; bne.b $1478a */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x014788 neg.w d0 */
L_01478A:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x01478A add.w d0, $4(a2) */
L_01478E:
    push_long(m, r, r->a[1]);                                          /* 0x01478E movem.l a1, -(a7) */
    push_long(m, r, 0x014796u);                                        /* 0x014792 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_014796:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x014796 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_014708;                                                     /* 0x01479A bra.w $14708 */
L_01479E:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01479E..0x0147A2 clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_0147A6:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0147A6..0x0147AA clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}

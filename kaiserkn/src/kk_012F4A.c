/* ROM 0x012F4A: init fighter anim 0x48 (height 0x58, state 6, prio 0xB), loop Kk_0066DE applying SFX 6/0xB2 & launch velocity when A4+6 != 0 or X-step table 0x013034 when A4+0 == A2+0x62, exiting via 0x005A70/0x005D4A. */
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

int Kk_012F4A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01301Cu: goto L_01301C;
    default: goto L_012F4A;
    }
L_012F4A:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x012F4A move.w #$48, $5a(a2) */
    push_long(m, r, 0x012F54u);                                        /* 0x012F50 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x012F54 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x012F5A move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x012F60 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x012F64 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x012F68 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x012F6C clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x012F70 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x012F76 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x012F7A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x012F80 clr.w $54(a2) */
    r->a[1] = 0x013034u;                                               /* 0x012F84 lea.l $13034(pc), a1 */
L_012F88:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01302C;                      /* 0x012F88..0x012F8C tst.w $54(a2) ; bne.w $1302c */
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_013024;              /* 0x012F90..0x012F94 tst.l $8(a2) ; ble.w $13024 */
    if (rd16(m, a2 + 0x40u) != 0u) goto L_013014;                      /* 0x012F98..0x012F9C tst.w $40(a2) ; bne.b $13014 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_012FF8;                  /* 0x012F9E..0x012FA2 tst.b $6(a4) ; beq.b $12ff8 */
    if (play_sound(m, r, 0x06u, 0x012FB2u) < 0) return -1;             /* 0x012FA4..0x012FB2 jsr $7c16.l, sound 0x06 */
    if (play_sound(m, r, 0xB2u, 0x012FC4u) < 0) return -1;             /* 0x012FB6..0x012FC4 jsr $7c16.l, sound 0xB2 */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0030u));    /* 0x012FC8 addi.w #$30, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x012FCE move.l #$80000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                                  /* 0x012FD6 move.l #$ffff8000, $40(a2) */
    wr32(m, a2 + 0x34u, 0xFFFC0000u);                                  /* 0x012FDE move.l #$fffc0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_013014;             /* 0x012FE6..0x012FEC btst.b #$0, $c(a2) ; bne.b $13014 */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x012FEE..0x012FF6 move.l #$40000, $34(a2) ; bra.b $13014 */
    goto L_013014;
L_012FF8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x012FF8 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_013014;       /* 0x012FFC..0x013000 cmp.w $62(a2), d0 ; bne.b $13014 */
    r->a[1] += 0x0002u;                                                /* 0x013002 addq.w #$2, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x013004 move.w (a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_013010;             /* 0x013006..0x01300C btst.b #$0, $c(a2) ; bne.b $13010 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01300E neg.w d0 */
L_013010:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x013010 add.w d0, $4(a2) */
L_013014:
    push_long(m, r, r->a[1]);                                          /* 0x013014 movem.l a1, -(a7) */
    push_long(m, r, 0x01301Cu);                                        /* 0x013018 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01301C:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01301C movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_012F88;                                                     /* 0x013020 bra.w $12f88 */
L_013024:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x013024..0x013028 clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01302C:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01302C..0x013030 clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}

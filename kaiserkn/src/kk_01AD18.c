/* ROM 0x01AD18: diving attack 0x48 of a fighter in the air: starts 0x58 above the floor, shifts X with the table at A1 while the script
 * waits, then falls (sounds 0x41 and 0xB2); it ends on the floor (0x005A70) or when it is hit (0x005D4A). */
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

int Kk_01AD18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01ADE0u: goto L_01ADE0;
    default: goto L_01AD18;
    }
L_01AD18:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x01AD18 move.w #$48, $5a(a2) */
    push_long(m, r, 0x01AD22u);                                        /* 0x01AD1E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01AD22 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x01AD28 move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01AD2E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01AD32 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01AD36 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01AD3A clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01AD3E move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01AD44 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01AD48 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01AD4E clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00A2u);                                      /* 0x01AD52 move.w #$a2, $6a(a2) */
    r->a[1] = 0x01ADF8u;                                               /* 0x01AD58 lea.l $1adf8(pc), a1 */
L_01AD5C:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01ADF0;                      /* 0x01AD5C..0x01AD60 tst.w $54(a2) ; bne.w $1adf0 */
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01ADE8;              /* 0x01AD64..0x01AD68 tst.l $8(a2) ; ble.b $1ade8 */
    if (rd16(m, a2 + 0x3Cu) != 0u) goto L_01ADD8;                      /* 0x01AD6A..0x01AD6E tst.w $3c(a2) ; bne.b $1add8 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01ADBC;                  /* 0x01AD70..0x01AD74 tst.b $6(a4) ; beq.b $1adbc */
    if (play_sound(m, r, 0x41u, 0x01AD84u) < 0) return -1;             /* 0x01AD76..0x01AD84 jsr $7c16.l, sound 0x41 */
    if (play_sound(m, r, 0xB2u, 0x01AD96u) < 0) return -1;             /* 0x01AD88..0x01AD96 jsr $7c16.l, sound 0xB2 */
    wr32(m, a2 + 0x3Cu, 0xFFFB0000u);                                  /* 0x01AD9A move.l #$fffb0000, $3c(a2) */
    wr32(m, a2 + 0x34u, 0xFFFC0000u);                                  /* 0x01ADA2 move.l #$fffc0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01ADD8;             /* 0x01ADAA..0x01ADB0 btst.b #$0, $c(a2) ; bne.b $1add8 */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x01ADB2..0x01ADBA move.l #$40000, $34(a2) ; bra.b $1add8 */
    goto L_01ADD8;
L_01ADBC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01ADBC move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01ADD8;       /* 0x01ADC0..0x01ADC4 cmp.w $62(a2), d0 ; bne.b $1add8 */
    r->a[1] += 0x0002u;                                                /* 0x01ADC6 addq.w #$2, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x01ADC8 move.w (a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01ADD4;             /* 0x01ADCA..0x01ADD0 btst.b #$0, $c(a2) ; bne.b $1add4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01ADD2 neg.w d0 */
L_01ADD4:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x01ADD4 add.w d0, $4(a2) */
L_01ADD8:
    push_long(m, r, r->a[1]);                                          /* 0x01ADD8 movem.l a1, -(a7) */
    push_long(m, r, 0x01ADE0u);                                        /* 0x01ADDC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01ADE0:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01ADE0 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_01AD5C;                                                     /* 0x01ADE4 bra.w $1ad5c */
L_01ADE8:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01ADE8..0x01ADEC clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01ADF0:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01ADF0..0x01ADF4 clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}

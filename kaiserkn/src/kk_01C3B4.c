/* ROM 0x01C3B4, 0x01C3B8: moves 43, 44 of the fighter move table 0x01B8C6. */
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

int Kk_01C3B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C3B8u: goto L_01C3B8;
    case 0x01C44Eu: goto L_01C44E;
    default: goto L_01C3B4;
    }
L_01C3B4:
    r->pc = 0x00609Cu; return 0;                                       /* 0x01C3B4 jmp $609c.w */
L_01C3B8:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x01C3B8 move.w #$48, $5a(a2) */
    push_long(m, r, 0x01C3C2u);                                        /* 0x01C3BE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01C3C2 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x01C3C8 move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C3CE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C3D2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C3D6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C3DA clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01C3DE move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C3E4 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C3E8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C3EE clr.w $54(a2) */
L_01C3F2:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01C450;                      /* 0x01C3F2..0x01C3F6 tst.w $54(a2) ; bne.b $1c450 */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01C458;                      /* 0x01C3F8..0x01C3FC tst.l $8(a2) ; beq.b $1c458 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01C44A;                      /* 0x01C3FE..0x01C402 tst.l $34(a2) ; bne.b $1c44a */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01C44A;                  /* 0x01C404..0x01C408 tst.b $6(a4) ; beq.b $1c44a */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x01C40A move.l #$60000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xFFFA0000u);                                  /* 0x01C412 move.l #$fffa0000, $3c(a2) */
    if (play_sound(m, r, 0x6Au, 0x01C428u) < 0) return -1;             /* 0x01C41A..0x01C428 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01C43Au) < 0) return -1;             /* 0x01C42C..0x01C43A jsr $7c16.l, sound 0xAE */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01C44A;             /* 0x01C43E..0x01C444 btst.b #$0, $c(a2) ; beq.b $1c44a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01C446 neg.l $34(a2) */
L_01C44A:
    push_long(m, r, 0x01C44Eu);                                        /* 0x01C44A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C44E:
    goto L_01C3F2;                                                     /* 0x01C44E bra.b $1c3f2 */
L_01C450:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01C450..0x01C454 clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
L_01C458:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01C458..0x01C45C clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}

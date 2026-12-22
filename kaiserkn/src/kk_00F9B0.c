/* ROM 0x00F9B0: move of the character with the table at 0x00EE64, number 0x2C: dive: waits 0x48 above the floor, then falls; sound 0xAE at frame 15. */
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

int Kk_00F9B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00FA30u: goto L_00FA30;
    default: goto L_00F9B0;
    }
L_00F9B0:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x00F9B0 move.w #$48, $5a(a2) */
    push_long(m, r, 0x00F9BAu);                                        /* 0x00F9B6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x80u, 0x00F9C8u) < 0) return -1;             /* 0x00F9BA..0x00F9C8 jsr $7c16.l, sound 0x80 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x00F9CC bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x08u, 0x480000u);                                    /* 0x00F9D2 move.l #$480000, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00F9DA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00F9DE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00F9E2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00F9E6 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x00F9EA move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00F9F0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00F9F4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x00F9FA clr.w $54(a2) */
L_00F9FE:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_00FA32;              /* 0x00F9FE..0x00FA02 tst.l $8(a2) ; ble.b $fa32 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_00FA12;                  /* 0x00FA04..0x00FA08 tst.b $6(a4) ; beq.b $fa12 */
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x00FA0A move.l #$ffffd000, $40(a2) */
L_00FA12:
    if (rd16(m, a2 + 0x62u) != 0x000Fu) goto L_00FA2C;                 /* 0x00FA12..0x00FA18 cmpi.w #$f, $62(a2) ; bne.b $fa2c */
    if (play_sound(m, r, 0xAEu, 0x00FA28u) < 0) return -1;             /* 0x00FA1A..0x00FA28 jsr $7c16.l, sound 0xAE */
L_00FA2C:
    push_long(m, r, 0x00FA30u);                                        /* 0x00FA2C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00FA30:
    goto L_00F9FE;                                                     /* 0x00FA30 bra.b $f9fe */
L_00FA32:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x00FA32..0x00FA36 clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
}

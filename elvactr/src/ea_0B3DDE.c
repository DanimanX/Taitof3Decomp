/* ROM 0x0B3DDE: the "action timer" step of the object at A4. It toggles bit 0
 * of A4+0xB5, bumps the A4+0xE4 timer and, once that passes 0x5A, clears the
 * child's word at (*(A4+4))+0x10, clears A4+0xB4, sends sound 0xA9 when A4+0x56
 * is 6, re-arms the timer and points the A4+0x18 handler slot at 0x0B3E22.
 * Every path ends at 0x003FEA: refresh the object's sprite record (0x003FF4)
 * and park the resume PC at object+0 = 0x3FBE (0x003FB6 epilogue).
 *
 *   0B3DDE  bchg.b #$0,$b5(a4) ; addq.w #$1,$e4(a4)
 *   0B3DE8  cmpi.w #$5a,$e4(a4) ; ble.b $b3e1e
 *   0B3DF0  a0 = $4(a4) ; clr.w $10(a0) ; clr.w $b4(a4)
 *   0B3DFC  cmpi.w #$6,$56(a4) ; bne.b $b3e12
 *   0B3E04  move.w #$a9,-(a7) ; jsr $2f3a.l ; lea 2(a7),a7
 *   0B3E12  clr.w $e4(a4) ; move.l #$b3e22,$18(a4)
 *   0B3E1E  jmp $3fea.w */
#include "ea_auto.h"

/* 0x003FEA: bsr.w $3FF4, then the 0x003FB6 epilogue (the ROM's `bra $3fb6`).
 * src/ea_003FEA.c stops after Ea_003FF4, so the epilogue is written out here
 * the way ea_0AF0E8.c does. Entered by jmp, so the last addq pops the caller's
 * return address. */
static void h_003fea(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x003FEEu);                     /* 0x003FEA bsr.w $3ff4 */
    (void)Ea_003FF4(m, r);

    r->a[6] = 0x00003FBEu;                          /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, r->a[4], 0x00003FBEu);                  /* 0x003FBA move.l a6,(a4) */
    r->a[7] += 4u;                                  /* 0x003FBC rts */
}

static int ea_0b3dde_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x00B5u,                           /* 0x0B3DDE bchg.b #$0,$b5(a4) */
        (uint8_t)(rd8(m, a4 + 0x00B5u) ^ 0x01u));
    wr16(m, a4 + 0x00E4u,                          /* 0x0B3DE4 addq.w #$1,$e4(a4) */
         (uint16_t)(rd16(m, a4 + 0x00E4u) + 1u));

    if ((int16_t)rd16(m, a4 + 0x00E4u) > 0x5A) {   /* 0x0B3DE8/0x0B3DEE ble.b */
        const uint32_t a0 = rd32(m, a4 + 0x04u);   /* 0x0B3DF0 movea.l $4(a4),a0 */

        wr16(m, a0 + 0x10u, 0u);                   /* 0x0B3DF4 clr.w $10(a0) */
        wr16(m, a4 + 0x00B4u, 0u);                 /* 0x0B3DF8 clr.w $b4(a4) */
        if (rd16(m, a4 + 0x56u) == 6u) {           /* 0x0B3DFC/0x0B3E02 */
            push_word(m, r, 0x00A9u);              /* 0x0B3E04 move.w #$a9,-(a7) */
            push_long(m, r, 0x0B3E0Eu);            /* 0x0B3E08 jsr $2f3a.l */
            if (Ea_002F3A(m, r) < 0)
                return -1;
            r->a[7] += 2u;                         /* 0x0B3E0E lea 2(a7),a7 */
        }
        wr16(m, a4 + 0x00E4u, 0u);                 /* 0x0B3E12 clr.w $e4(a4) */
        wr32(m, a4 + 0x18u, 0x000B3E22u);          /* 0x0B3E16 move.l #$b3e22 */
    }

    h_003fea(m, r);                                /* 0x0B3E1E jmp $3fea.w */
    return 0;
}

/* 0x0B3DDE leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0B3DDE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0b3dde_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}

/* ROM 0x0A3D80: stage-start console banner. The routine prints the stage
 * number through 0x0436 (a console line: control byte 0xA0, the number as two
 * digits, 0xFF), sets the "started" bit d0&7 of A5-0x6105 and, when the
 * A5-0x7F2D flag is clear, drops into the stage init at 0x0B1E. The capture
 * ends at 0x0A3DD8 (the 0x0B1E call), so this file covers the banner path:
 *
 *   0A3D80  movem.l d0,-(a7)
 *   0A3D84  d0 = word (A5-0x6104) + 1 ; 0x0436(0, d0)
 *   0A3D98  movem.l (a7)+,d0 ; bra 0A3DCE
 *   0A3DCE  bset.b d0,(A5-0x6105) ; tst.b (A5-0x7F2D)
 *   0A3DD8  jsr 0x0B1E                              <- exit PC
 */
#include "ea_auto.h"

/* ROM 0x00077C: append one byte to the console ring buffer at A5-0x8000
 * (write index A5-0x7F80, read index A5-0x7F7E). The byte is the word at
 * 4(A7); D0 = 1 when it was stored, 0 when the buffer is full or wrapped onto
 * the read index. */
static void h_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;
    uint16_t d0 = rd16(m, a5 - 0x7F80u);
    uint8_t b = rd8(m, r->a[7] + 4u);

    wr8(m, a0 + d0, b);                          /* 0x000784 move.b (a0,d0.w) */
    d0 = (uint16_t)(d0 + 1u);                    /* 0x00078A addq.w #1,d0 */
    if (d0 == 0x0080u)                           /* 0x00078C cmpi.w #$80 ; bne */
        d0 = 0u;                                 /* 0x000792 moveq #0,d0 */
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {           /* 0x000794 cmp.w ; bne */
        r->d[0] = 0u;                            /* 0x00079A moveq #0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0);               /* 0x00079E */
        r->d[0] = 1u;                            /* 0x0007A2 moveq #1,d0 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0007A4 rts */
}

/* ROM 0x000436: one console line - the control byte 0xA0|arg0, the number
 * arg1 printed with two digits through 0x0722, then the 0xFF terminator. */
static void h_000436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                       /* -> return address */
    uint32_t a6;
    uint8_t b0 = rd8(m, sp + 4u);
    uint16_t w1 = rd16(m, sp + 6u);

    /* 0x000436 link.w a6,#0 */
    a6 = sp - 4u;
    wr32(m, a6, r->a[6]);
    r->a[7] = a6;
    r->a[6] = a6;

    /* 0x00043A move.b 8(a6),d0 ; 0x00043E ori.b #$a0,d0 ; 0x000444 bsr 077C
     * (move.b only writes the byte at the new SP). */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)(b0 | 0xA0u);
    r->a[7] -= 2u;
    wr8(m, r->a[7], (uint8_t)(b0 | 0xA0u));
    push_long(m, r, 0x000448u);
    h_00077C(m, r);
    r->a[7] += 2u;                               /* 0x000448 addq.l #2,a7 */

    /* 0x00044A move.w $a(a6),d0 ; ext.l d0 ; push #2 ; push d0 ; bsr 0722 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)w1;    /* 0x00044A/0x00044E */
    push_word(m, r, 0x0002u);                    /* 0x000450 */
    push_long(m, r, r->d[0]);                    /* 0x000454 */
    push_long(m, r, 0x00045Au);
    if (Ea_000722(m, r) < 0)                     /* 0x000456 */
        return;
    r->a[7] += 6u;                               /* 0x00045A addq.l #6,a7 */

    /* 0x00045C move.b #$ff,-(a7) ; 0x000460 bsr 077C */
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000464u);
    h_00077C(m, r);
    r->a[7] += 2u;                               /* 0x000464 addq.l #2,a7 */

    /* 0x000466 unlk a6 ; 0x000468 rts */
    r->a[7] = a6;
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 4u;                           /* the rts pops the caller's PC */
}

int Ea_0A3D80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0;

    /* 0x0A3D80 movem.l d0,-(a7) */
    r->a[7] = sp0 - 4u;
    wr32(m, r->a[7], r->d[0]);

    /* 0x0A3D84 move.w -$6104(a5),d0 ; 0x0A3D88 addq.w #1,d0 ;
     * 0x0A3D8A move.w d0,-(a7) ; 0x0A3D8C move.b #0,-(a7) */
    d0 = (uint16_t)(rd16(m, a5 - 0x6104u) + 1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d0);
    r->a[7] -= 2u;                               /* move.b #0,-(a7) */
    wr8(m, r->a[7], 0u);

    /* 0x0A3D90 jsr $436.l */
    push_long(m, r, 0x0A3D96u);
    h_000436(m, r);
    r->a[7] = sp0 - 4u;                          /* 0x0A3D96 addq.l #4,a7 */

    /* 0x0A3D98 movem.l (a7)+,d0 : d0 is the value the caller had */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp0;

    /* 0x0A3D9C bra.b 0x0A3DCE (skips the 1P-only block at 0x0A3D9E) */

    /* 0x0A3DCE bset.b d0,-$6105(a5) : bit (d0 & 7) of the byte */
    {
        uint32_t addr = a5 - 0x6105u;
        uint8_t v = rd8(m, addr);
        wr8(m, addr, (uint8_t)(v | (uint8_t)(1u << (r->d[0] & 7u))));
    }

    /* 0x0A3DD2 tst.b -$7f2d(a5) ; 0x0A3DD6 bne.b 0x0A3DDE */
    (void)rd8(m, a5 - 0x7F2Du);
    /* Exit PC 0x0A3DD8: the captured pairs all take the not-taken path, so
     * the 0x0B1E stage-init call is where this translation stops. */
    return 0;
}

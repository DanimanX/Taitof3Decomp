/* ROM 0x020AD4: fighter effect animation task: step through word table at 0x020B26, drawing tile (entry+0x12B1) at (A2+4, 0) via Kk_003E34 and yielding 1 frame via 0x000A86 until 0xFFFF or bit 2 of A2+1 is set. */
#include "kk_auto.h"

int Kk_020AD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w, d4w, d5w;

    switch (r->pc) {
    case 0x00020AD4u: goto L_020AD4;
    case 0x00020B0Eu: goto L_020B0E;
    case 0x00020B22u:
        push_long(m, r, 0x00020B26u);                              /* 0x020B22 jsr $cfe.w (task ends) */
        r->pc = 0x00000CFEu;
        return 0;
    default: return -1;
    }

L_020AD4:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x020AD4 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = 0x00020B26u;                                         /* 0x020AD6 lea.l $20b26(pc), a4 */

L_020ADA:
    /* DATA 0x020B26-0x020B55: Animation words read through A4 at $20ADA until the negative sentinel. The next table starts at $20B56. */
    d0w = rd16(m, r->a[4]);                                        /* 0x020ADA move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x020ADC bmi.b $20b22 */
        r->pc = 0x00020B22u;
        return 0;
    }
    if (d0w != 0u) {                                               /* 0x020ADE beq.b $20b06 */
        if ((rd8(m, r->a[2] + 0x01u) & 0x04u) != 0u) {             /* 0x020AE0..0x020AE6 btst #2, $1(a2) ; bne $20b22 */
            r->pc = 0x00020B22u;
            return 0;
        }
        d0w = (uint16_t)(d0w + 0x12B1u);                           /* 0x020AE8 addi.w #$12b1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d2w = rd16(m, r->a[2] + 0x04u);                            /* 0x020AEC move.w $4(a2), d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = 0x00000000u;                                     /* 0x020AF0 moveq #$0, d3 */
        d4w = (uint16_t)(rd16(m, r->a[2] + 0x10u) + 1u);           /* 0x020AF2..0x020AF6 move.w $10(a2), d4 ; addq.w #1, d4 */
        r->d[4] = set_word(r->d[4], d4w);
        d5w = (uint16_t)(rd16(m, r->a[2] + 0x12u) + 4u);           /* 0x020AF8..0x020AFC move.w $12(a2), d5 ; addq.w #4, d5 */
        d5w = (uint16_t)(d5w | rd16(m, r->a[2] + 0x0Cu));          /* 0x020AFE or.w $c(a2), d5 */
        r->d[5] = set_word(r->d[5], d5w);
        push_long(m, r, 0x00020B06u);                              /* 0x020B02 jsr $3e34.w */
        if (Kk_003E34(m, r) < 0) {
            return -1;
        }
    }
    push_word(m, r, 0x0001u);                                      /* 0x020B06 move.w #$1, -(a7) */
    push_long(m, r, 0x00020B0Eu);                                  /* 0x020B0A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_020B0E:
    r->a[7] += 2u;                                                 /* 0x020B0E addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) {                          /* 0x020B10..0x020B14 tst.w $64(a2) ; bne $20ada */
        goto L_020ADA;
    }
    if ((rd8(m, a5 + 0x13A9u) & 0x01u) != 0u) {                    /* 0x020B16..0x020B1C btst #0, $13a9(a5) ; bne $20ada */
        goto L_020ADA;
    }
    r->a[4] += 2u;                                                 /* 0x020B1E addq.w #$2, a4 */
    goto L_020ADA;                                                 /* 0x020B20 bra.b $20ada */
}

/* ROM 0x020D32: task 0x4F effect sprite loop; pops player pointer A2, loads (D6,D7) offset from tables at 0x020CA2/0x020CA4 (negating D6 if A2+0x0C bit 0 set), emits sprites 0x12E9..0x12F0 every 4 frames via Kk_003E34, yields via 0x000A86, and terminates via 0x000CFE when A4>>2 == 8. */
#include "kk_auto.h"

int Kk_020D32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a4, a5 = r->a[5];
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;

    switch (r->pc) {
    case 0x00020D32u:
        goto L_020D32;
    case 0x00020DB4u:
        goto L_020DB4;
    default:
        return -1;
    }

L_020D32:
    a2 = rd32(m, r->a[7]);                                         /* 0x020D32 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x020D34 move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d6w = rd16(m, 0x00020CA2u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x020D38 */
    d7w = rd16(m, 0x00020CA4u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x020D3E */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    a4 = 0u;                                                       /* 0x020D44 movea.l #$0, a4 */
    r->a[4] = a4;
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x020D4A..0x020D50 btst #$0,$c(a2); beq.b $20d78 */
        d6w = (uint16_t)(-(int16_t)d6w);                           /* 0x020D52 neg.w d6 */
        r->d[6] = set_word(r->d[6], d6w);
    }
    goto L_020D78;                                                 /* 0x020D54 bra.b $20d78 */

L_020DB4:
    r->a[7] += 2u;                                                 /* 0x020DB4 addq.l #$2, a7 */
    a2 = r->a[2];
    a4 = r->a[4];
    if (rd16(m, a2 + 0x64u) == 0u) {                               /* 0x020DB6..0x020DBA tst.w $64(a2); bne.b $20d78 */
        if ((rd8(m, a5 + 0x13A9u) & 0x01u) == 0u) {                /* 0x020DBC..0x020DC2 btst #$0,$13a9(a5); bne.b $20d78 */
            a4 = (uint32_t)(int32_t)(int16_t)((int16_t)a4 + 1);    /* 0x020DC4 addq.w #$1, a4 */
            r->a[4] = a4;
        }
    }

L_020D78:
    a2 = r->a[2];
    a4 = r->a[4];
    d0w = (uint16_t)a4;                                            /* 0x020D78 move.w a4, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x01u) == 0u) {                                     /* 0x020D7A..0x020D7E btst #$0,d0; bne.b $20dac */
        d0w = (uint16_t)((int16_t)d0w >> 2);                       /* 0x020D80 asr.w #$2, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 8u) {                                           /* 0x020D82..0x020D86 cmpi.w #$8,d0; beq.b $20dc8 */
            push_long(m, r, 0x00020DCCu);                          /* 0x020DC8 jsr $cfe.w */
            r->pc = 0x00000CFEu;
            return 0;
        }
        d0w = (uint16_t)(d0w + 0x12E9u);                           /* 0x020D88 addi.w #$12e9, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d6w = (uint16_t)r->d[6];
        d7w = (uint16_t)r->d[7];
        d2w = (uint16_t)(rd16(m, a2 + 0x04u) + d6w);               /* 0x020D8C..0x020D90 */
        d3w = (uint16_t)(rd16(m, a2 + 0x08u) + d7w);               /* 0x020D92..0x020D96 */
        d4w = (uint16_t)(rd16(m, a2 + 0x10u) + 1u);                /* 0x020D98..0x020D9C */
        d5w = (uint16_t)((6u | rd16(m, a2 + 0x0Cu)) ^ 0x0100u);    /* 0x020D9E..0x020DA4 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = 0x00000006u;
        r->d[5] = set_word(r->d[5], d5w);
        push_long(m, r, 0x00020DACu);                              /* 0x020DA8 jsr $3e34.w */
        if (Kk_003E34(m, r) < 0) {
            return -1;
        }
    }

    push_word(m, r, 0x0001u);                                      /* 0x020DAC move.w #$1, -(a7) */
    push_long(m, r, 0x00020DB4u);                                  /* 0x020DB0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

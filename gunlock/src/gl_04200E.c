/* ROM 0x04200E: queue a 0x02D184 effect sprite when +0x40 >= 0 and +0x60 >= 0,
 * positioned at (+0x64,+0x66)<<8 (plus +0x60->+0x08/+0x0C when +0x40 != 0) with
 * frame indexed by +0x74-1 in 0x04208A; clear +0x60 to -1 when +0x74 == 7. */
#include "gl_auto.h"

int Gl_04200E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t mode = rd8(m, a4 + 0x40u);
    uint32_t p60;
    int32_t d0, d1;
    uint16_t d3w, d5w;
    uint8_t b74;

    if ((int8_t)mode < 0) {                             /* 0x04200E tst.b $40(a4) ; 0x042012 bmi.b $42088 */
        r->a[7] += 4u;
        return 0;
    }
    p60 = rd32(m, a4 + 0x60u);                          /* 0x042014 tst.l $60(a4) ; 0x042018 bmi.b $42088 */
    if ((int32_t)p60 < 0) {
        r->a[7] += 4u;
        return 0;
    }

    d0 = (int32_t)(int16_t)rd16(m, a4 + 0x64u);         /* 0x04201A move.w $64(a4), d0 */
    d1 = (int32_t)(int16_t)rd16(m, a4 + 0x66u);         /* 0x04201E move.w $66(a4), d1 */
    d0 <<= 8;                                           /* 0x042022..0x042026 ext.l d0 ; lsl.l #$8, d0 */
    d1 <<= 8;                                           /* 0x042024..0x042028 ext.l d1 ; lsl.l #$8, d1 */
    if (mode != 0u) {                                   /* 0x04202A tst.b $40(a4) ; 0x04202E beq.b $4203c */
        r->a[1] = p60;                                  /* 0x042030 movea.l $60(a4), a1 */
        d0 += (int32_t)rd32(m, p60 + 0x08u);            /* 0x042034 add.l $8(a1), d0 */
        d1 += (int32_t)rd32(m, p60 + 0x0Cu);            /* 0x042038 add.l $c(a1), d1 */
    }

    d3w = (mode == 2u) ? 0x0032u : 0x000Cu;             /* 0x04203C..0x042048 */
    b74 = rd8(m, a4 + 0x74u);                           /* 0x04204C move.b $74(a4), d5 */
    d5w = (uint16_t)(int16_t)(int8_t)(b74 - 1u);        /* 0x042050..0x042052 subq.b #$1, d5 ; ext.w d5 */
    r->a[1] = 0x0004208Au;                              /* 0x042054 lea.l $4208a(pc), a1 */
    d5w = rd16(m, 0x0004208Au + (uint32_t)((int32_t)(int16_t)d5w * 2)); /* 0x04205A move.w (a1, d5.w * 2), d5 */

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = (mode == 2u) ? 0x000C05AEu : 0x000C0598u; /* 0x04205E..0x04206C */

    push_long(m, r, 0x00042078u);                       /* 0x042072 jsr $2d184.l */
    if (Gl_02D184(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x74u) == 7u) {                     /* 0x042078 cmpi.b #$7, $74(a4) ; 0x04207E bne.b $42088 */
        wr32(m, a4 + 0x60u, 0xFFFFFFFFu);               /* 0x042080 move.l #$ffffffff, $60(a4) */
    }
    r->a[7] += 4u;                                      /* 0x042088 rts */
    return 0;
}

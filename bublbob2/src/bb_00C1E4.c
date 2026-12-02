/* ROM 0x00C1E4: clear sprites via 0x00D29C, set up the sprite/object table via
 * 0x017578(0x00C28C), and populate 0x20-byte HUD/text entries at A5-0x7038 from
 * the per-player table at 0x00C250[A5+0x1FC] with colour from 0x00C288. */
#include "bb_auto.h"

int Bb_00C1E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[14];
    uint32_t d4, d5, a0, a1;
    uint16_t d0;
    int i;

    r->a[7] = sp - 56u;                        /* 0x00C1E4 movem.l d0-d7/a0-a4/a6,-(a7) */
    for (i = 0; i < 8; i++) {
        sv[i] = r->d[i];
        wr32(m, r->a[7] + (uint32_t)(i * 4), sv[i]);
    }
    for (i = 0; i < 5; i++) {
        sv[8 + i] = r->a[i];
        wr32(m, r->a[7] + (uint32_t)((8 + i) * 4), sv[8 + i]);
    }
    sv[13] = r->a[6];
    wr32(m, r->a[7] + 52u, sv[13]);

    push_long(m, r, 0x0000C1ECu);              /* 0x00C1E8 bsr.w $d29c */
    Bb_00D29C(m, r);

    for (i = 0; i < 8; i++)                    /* 0x00C1EC movem.l (a7)+,d0-d7/a0-a4/a6 */
        r->d[i] = sv[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv[8 + i];
    r->a[6] = sv[13];
    r->a[7] = sp;

    push_long(m, r, 0x0000C28Cu);              /* 0x00C1F0 pea.l $c28c(pc) */
    push_long(m, r, 0x0000C1FAu);              /* 0x00C1F4 jsr $17578.l */
    Bb_017578(m, r);
    r->a[7] += 4u;                             /* 0x00C1FA adda.w #4,a7 */

    d4 = rd8(m, a5 + 0x01FCu);                 /* 0x00C1FE-0x00C200 */
    r->d[4] = d4;
    d5 = (d4 & 0xFFFFu) * 0x80u;               /* 0x00C204-0x00C206 mulu.w #$80,d5 */
    d5 = (d5 & 0xFFFF0000u) | rd16(m, (uint32_t)((int32_t)(a5 - 0x36CAu) + (int16_t)d5)); /* 0x00C20A */
    d5 = (d5 & 0xFFFFFF00u) | rd8(m, (uint32_t)((int32_t)0x0000C288u + (int16_t)d5));     /* 0x00C210 */
    r->d[5] = d5;

    a1 = rd32(m, (uint32_t)((int32_t)0x0000C250u + (int16_t)d4 * 4)); /* 0x00C214 */
    a0 = a5 - 0x7038u;                         /* 0x00C218 lea -$7038(a5),a0 */

    for (;;) {
        d0 = rd16(m, a1);                      /* 0x00C21C move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                     /* 0x00C21E-0x00C222 */
            break;
        wr8(m, a0, 0x84u);                     /* 0x00C224 */
        wr16(m, a0 + 0x10u, 0u);               /* 0x00C228 */
        wr16(m, a0 + 0x06u, d0);               /* 0x00C22E */
        wr16(m, a0 + 0x0Au, rd16(m, a1));      /* 0x00C232 */
        a1 += 2u;
        wr16(m, a0 + 0x04u, rd16(m, a1));      /* 0x00C236 */
        a1 += 2u;
        a1 += 2u;                              /* 0x00C23A adda.w #2,a1 */
        wr8(m, a0 + 0x0Eu, (uint8_t)d5);       /* 0x00C23E */
        wr16(m, a0 + 0x12u, (uint16_t)(rd16(m, a1) + 0xF800u)); /* 0x00C242-0x00C246 */
        a1 += 2u;
        a0 += 0x20u;                           /* 0x00C24C */
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00C252 rts */
    return 0;
}

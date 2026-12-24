/* ROM 0x0060C0: fighter stun/recovery loop updating A2+0x1C/0x1E and A2+0x88 timer, exiting at 0x0060FA or yielding inside 0x0066DE (at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x0066DE: advance fighter animation script (A4) up to yield at 0x006906 (returns 1 with r->pc=0x000A86) or end at 0x0069E8 (returns 0). */
static int sKk_0066DE(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

int Kk_0060C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0000690Au) {                                    /* resumed inside 0x0066DE: finish it, then loop */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x0000614Cu) return 0;                        /* rts to another caller of 0x0066DE */
        goto L_614C;                                               /* 0x00614C bra.w $60cc */
    }
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x0060C0 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0060C6 move.w $20(a2), $1e(a2) */

    for (;;) {
        if ((rd8(m, a2 + 3u) & 0x10u) == 0u) {                     /* 0x0060CC..0x0060D2 btst.b #$4, $3(a2) ; bne.w $6148 */
            if (rd8(m, a5 + 0x139Au) != 0u) {                      /* 0x0060D6..0x0060DA tst.b $139a(a5) ; bne.b $60e4 */
                wr16(m, a2 + 0x58u, 0u);                           /* 0x0060E4 clr.w $58(a2) */
            } else {
                uint16_t w = (uint16_t)(rd16(m, a2 + 0x88u) - 2u); /* 0x0060DC subq.w #$2, $88(a2) */
                wr16(m, a2 + 0x88u, w);
                if ((int16_t)(w + 2u) > 2) {                              /* 0x0060E0 bgt.b $60fc */
                    uint8_t d0b, d1b;

                    d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x0Fu);   /* 0x0060FC..0x006104 */
                    d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x0Fu);   /* 0x006100..0x006108 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x00610C..0x00610E */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006110 */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006114 */
                    }

                    d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x70u);   /* 0x006118..0x006120 */
                    d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x70u);   /* 0x00611C..0x006124 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x006128..0x00612A */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x00612C */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006130 */
                    }

                    d0b = rd8(m, a2 + 0x68u);                      /* 0x006134 */
                    d1b = rd8(m, a2 + 0x69u);                      /* 0x006138 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d0b != d1b) {                              /* 0x00613C..0x00613E */
                        wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006140 */
                        wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006144 */
                    }
                    goto L_6148;
                }
            }
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));  /* 0x0060E8 bclr.b #$4, $2(a2) */
            wr16(m, a2 + 0x88u, 0u);                               /* 0x0060EE clr.w $88(a2) */
            wr16(m, a2 + 0x86u, 0u);                               /* 0x0060F2 clr.w $86(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x0060F6 movea.l $78(a2), a0 */
            r->pc = r->a[0];                                           /* 0x0060FA jmp (a0) */
            return 0;
        }
L_6148:
        push_long(m, r, 0x0000614Cu);                              /* 0x006148 jsr $66de(pc) */
        {
            int q = sKk_0066DE(m, r);
            if (q < 0)
                return -1;
            if (q > 0)
                return 0;                                          /* yielded at 0x000A86 */
        }
L_614C:
        continue;                                                  /* 0x00614C bra.w $60cc */
    }
}

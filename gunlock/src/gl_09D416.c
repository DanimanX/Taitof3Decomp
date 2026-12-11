/* ROM 0x09D416: clear animation phase A4+0x60, set handler to 0x09D422, and
 * when A5-0x7F62 is non-zero advance phase and draw sprite 0xB2 via Gl_029F3A. */
#include "gl_auto.h"

int Gl_09D416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, d5;

    wr32(m, a4 + 0x60u, 0u);                                   /* 0x09D416 clr.l $60(a4) */
    wr32(m, a4 + 0x04u, 0x0009D422u);                          /* 0x09D41A move.l #$9d422,$4(a4) */

    if (rd16(m, a5 - 0x7F62u) == 0u) {                         /* 0x09D422 tst.w -$7f62(a5) ; beq.b $9d46c */
        r->a[7] += 4u;                                         /* 0x09D46C rts */
        return 0;
    }

    d5 = rd32(m, a4 + 0x60u) + 0x2000u;                        /* 0x09D428..09D42C */
    r->d[5] = d5;
    if (d5 >= 0x00080000u) {                                   /* 0x09D432 cmpi.l #$80000,d5 ; bcc.b $9d412 */
        wr16(m, a4, 0u);                                       /* 0x09D412 clr.w (a4) */
        r->a[7] += 4u;                                         /* 0x09D414 rts */
        return 0;
    }

    wr32(m, a4 + 0x60u, d5);                                   /* 0x09D43A move.l d5,$60(a4) */
    d0 = rd32(m, a4 + 0x08u);                                  /* 0x09D43E movem.l $8(a4),d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu);
    d2 = rd32(m, a4 + 0x10u);
    d3 = rd32(m, a5 - 0x294Cu);                                /* 0x09D444 move.l -$294c(a5),d3 */
    d3 += d3;                                                  /* 0x09D448 add.l d3,d3 */
    d1 += d3;                                                  /* 0x09D44A add.l d3,d1 */
    wr32(m, a4 + 0x0Cu, d1);                                   /* 0x09D44C move.l d1,$c(a4) */

    d3 = set_word(d3, 0x00B2u);                                /* 0x09D450 move.w #$b2,d3 */
    d4 = rd32(m, a4 + 0x60u) << 3;                             /* 0x09D45A..09D45E */
    d4 = (d4 >> 16) | (d4 << 16);                              /* 0x09D460 swap d4 */
    d4 = set_word(d4, (uint16_t)(d4 + 0x0060u));               /* 0x09D462 addi.w #$60,d4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = 0x000C49C4u;                                     /* 0x09D454 lea.l $c49c4.l,a0 */

    push_long(m, r, 0x0009D46Cu);                              /* 0x09D466 jsr $29f3a.l */
    if (Gl_029F3A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x09D46C rts */
    return 0;
}

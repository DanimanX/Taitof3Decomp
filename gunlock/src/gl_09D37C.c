/* ROM 0x09D37C: initialize fade/scale particle state from A4+0x02, set handler
 * to 0x09D39E, and run its first expanding-sprite frame via Gl_029FF2. */
#include "gl_auto.h"

int Gl_09D37C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d2, d3, d4, d5, d6;

    wr32(m, a4 + 0x60u, 0u);                                   /* 0x09D37C clr.l $60(a4) */
    d0 = (uint32_t)rd16(m, a4 + 0x02u) & 7u;                   /* 0x09D380..09D384 */
    d0 = (d0 << 8) + 0x2000u;                                  /* 0x09D38A..09D38C */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, d0);                                   /* 0x09D392 move.l d0,$64(a4) */
    wr32(m, a4 + 0x04u, 0x0009D39Eu);                          /* 0x09D396 move.l #$9d39e,$4(a4) */

    if (rd16(m, a5 - 0x7F62u) != 0u) {                         /* 0x09D39E tst.w -$7f62(a5) ; bne.b $9d410 */
        r->a[7] += 4u;                                         /* 0x09D410 rts */
        return 0;
    }

    d5 = rd32(m, a4 + 0x60u) + rd32(m, a4 + 0x64u);            /* 0x09D3A4..09D3A8 */
    r->d[5] = d5;
    if (d5 >= 0x00080000u) {                                   /* 0x09D3AC cmpi.l #$80000,d5 ; bcc.b $9d412 */
        wr16(m, a4, 0u);                                       /* 0x09D412 clr.w (a4) */
        r->a[7] += 4u;                                         /* 0x09D414 rts */
        return 0;
    }

    wr32(m, a4 + 0x60u, d5);                                   /* 0x09D3B4 move.l d5,$60(a4) */
    d5 = (d5 >> 16) | (d5 << 16);                              /* 0x09D3B8 swap d5 */
    r->d[5] = d5;

    d0 = rd32(m, a4 + 0x08u);                                  /* 0x09D3BA movem.l $8(a4),d0-d1 */
    uint32_t d1 = rd32(m, a4 + 0x0Cu);

    d2 = rd32(m, a4 + 0x18u);                                  /* 0x09D3C0 move.l $18(a4),d2 */
    d3 = (uint32_t)((int32_t)d2 >> 6);                         /* 0x09D3C4..09D3C6 */
    d2 += d3;                                                  /* 0x09D3C8 add.l d3,d2 */
    wr32(m, a4 + 0x18u, d2);                                   /* 0x09D3CA move.l d2,$18(a4) */
    d0 += d2;                                                  /* 0x09D3CE add.l d2,d0 */

    d2 = rd32(m, a4 + 0x1Cu);                                  /* 0x09D3D0 move.l $1c(a4),d2 */
    d3 = (uint32_t)((int32_t)d2 >> 6);                         /* 0x09D3D4..09D3D6 */
    d2 += d3;                                                  /* 0x09D3D8 add.l d3,d2 */
    wr32(m, a4 + 0x1Cu, d2);                                   /* 0x09D3DA move.l d2,$1c(a4) */
    d1 += d2;                                                  /* 0x09D3DE add.l d2,d1 */
    d1 += rd32(m, a5 - 0x294Cu);                               /* 0x09D3E0 add.l -$294c(a5),d1 */
    d1 += rd32(m, a5 - 0x294Cu);                               /* 0x09D3E4 add.l -$294c(a5),d1 */
    wr32(m, a4 + 0x08u, d0);                                   /* 0x09D3E8 movem.l d0-d1,$8(a4) */
    wr32(m, a4 + 0x0Cu, d1);

    d4 = rd32(m, a4 + 0x60u) << 4;                             /* 0x09D3FC..09D400 */
    d6 = (uint32_t)((int32_t)d4 >> 1);                         /* 0x09D402..09D404 */
    d4 += d6;                                                  /* 0x09D406 add.l d6,d4 */
    d4 = (d4 >> 16) | (d4 << 16);                              /* 0x09D408 swap d4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, a4 + 0x10u);                             /* 0x09D3EE move.l $10(a4),d2 */
    r->d[3] = set_word(d3, 0x00B2u);                           /* 0x09D3F2 move.w #$b2,d3 */
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[0] = 0x000C63CCu;                                     /* 0x09D3F6 lea.l $c63cc.l,a0 */

    push_long(m, r, 0x0009D410u);                              /* 0x09D40A jsr $29ff2.l */
    if (Gl_029FF2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x09D410 rts */
    return 0;
}

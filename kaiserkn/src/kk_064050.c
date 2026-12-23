/* ROM 0x064050: task segment; set bit 5 of A5+0x67C2 and yield 1 frame via jsr $A86; on resume, run 0x0640CE fade-out, clear bits 5 and 6 of A5+0x67C2, and kill the task via 0x000CFE (exiting at 0x000A92). */
#include "kk_auto.h"

int Kk_064050(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x064064u: goto L_064064;
    case 0x00064050u:
        goto L_064050;
    case 0x0006405Eu:
        goto L_06405E;
    default:
        return -1;
    }

L_064050:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x064050 bset.b #$5, $67c2(a5) */
    push_word(m, r, 0x0001u);                                      /* 0x064056 move.w #$1, -(a7) */
    push_long(m, r, 0x0006405Eu);                                  /* 0x06405A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_06405E:
    r->a[7] += 2u;                                                 /* 0x06405E addq.l #$2, a7 */
    push_long(m, r, 0x00064064u);                                  /* 0x064060 jsr $640ce(pc) */
    r->pc = 0x000640CEu;
    rc = Kk_0640CE(m, r);
    if (rc < 0) {
        return rc;
    }
    if (r->pc == 0x00000A86u) {
        return 0;
    }
    r->a[7] += 4u;                                                 /* 0x064102 rts */

L_064064:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u));/* 0x064064 bclr.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u));/* 0x06406A bclr.b #$6, $67c2(a5) */
    push_long(m, r, 0x00064074u);                                  /* 0x064070 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}

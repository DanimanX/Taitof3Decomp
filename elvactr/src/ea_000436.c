/* ROM 0x000436: queue two sound-command bytes through the 0x77C ring writer,
 * between them forwarding the sign-extended word argument (with a group word
 * 2) to 0x000722. Frame: link A6 (args at A6+8 / A6+0xA). */
#include "ea_auto.h"

/* 0x00077C: append the byte at 4(A7) to the A5-0x8000 ring at index
 * A5-0x7F80 (wrapping at 0x80), skipping the write when the index equals
 * A5-0x7F7E; returns D0 = 1 when it stored, 0 when the byte was a duplicate. */
static void s_00077c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, d0;
    uint16_t w;

    a0 = a5 - 0x8000u;                              /* 0x00077C lea -0x8000(a5) */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x7F80u));  /* 0x000780 */
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x000784 */
    w = (uint16_t)((uint16_t)d0 + 1u);              /* 0x00078A addq.w #1 */
    if (w == 0x0080u)                               /* 0x00078C cmpi.w #0x80 */
        w = 0u;                                     /* 0x000792 moveq #0 */
    if (rd16(m, a5 - 0x7F7Eu) != w) {               /* 0x000794 cmp.w ; bne */
        wr16(m, a5 - 0x7F80u, w);                   /* 0x00079E */
        d0 = 1u;                                    /* 0x0007A2 moveq #1 */
    } else {
        d0 = 0u;                                    /* 0x00079A moveq #0 */
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0007A4 rts */
}

int Ea_000436(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];                    /* link A6 -> args at SP+4/+6 */
    uint32_t d0;
    uint8_t cmd;

    /* 0x00043A move.b 8(a6),d0 ; 0x00043E ori.b #0xA0,d0 */
    cmd = (uint8_t)(rd8(m, sp + 4u) | 0xA0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    /* 0x000442 move.b d0,-(a7) ; 0x000444 bsr 0x77C */
    r->a[7] -= 2u;
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x000448u);
    s_00077c(m, r);
    r->a[7] += 2u;                                  /* 0x000448 addq.l #2,a7 */

    /* 0x00044A move.w 0xA(a6),d0 ; 0x00044E ext.l d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 6u);
    r->d[0] = d0;
    /* 0x000450 move.w #2,-(a7) ; 0x000454 move.l d0,-(a7) ; 0x000456 bsr 0x722 */
    push_word(m, r, 2u);
    push_long(m, r, d0);
    push_long(m, r, 0x00045Au);
    Ea_000722(m, r);
    r->a[7] += 6u;                                  /* 0x00045A addq.l #6,a7 */

    /* 0x00045C move.b #0xFF,-(a7) ; 0x000460 bsr 0x77C */
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000464u);
    s_00077c(m, r);
    r->a[7] += 2u;                                  /* 0x000464 addq.l #2,a7 */

    r->a[7] = sp + 4u;                              /* 0x000466 unlk ; 0x000468 rts */
    return 0;
}

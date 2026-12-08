/* ROM 0x052400: if bit (D1 & 7) of the byte at 0x15(A3) is set, do nothing.
 * Otherwise take the word at 0x8(A3) as D0, the per-index word from the ROM
 * table at 0x52470 indexed by D1.w (scale 2) as D1, and tail-jump to the
 * staging spawn 0x2A814 with D3=0x14, D4=0x78, D5=3, A0=0x000C1A58. */
#include "gl_auto.h"

int Gl_052400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    int32_t idx;

    /* 0x052400 btst d1,$15(a3) ; 0x052404 bne.s $52424 */
    if (rd8(m, a3 + 0x15u) & (uint8_t)(1u << (r->d[1] & 7u))) {
        r->a[7] += 4u;                          /* 0x052424 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x8u)); /* 0x052406 move.w $8(a3),d0 */

    /* 0x05240A move.w $52470(pc,d1.w),d1 (ext word at 0x05240C, word index *2) */
    idx = (int32_t)(int16_t)(r->d[1] & 0xFFFFu);
    r->d[1] = set_word(r->d[1], rd16(m, 0x52470u + (uint32_t)(idx * 2)));

    /* 0x05240E nop */
    r->d[3] = set_word(r->d[3], 0x0014u);       /* 0x052410 move.w #$14,d3 */
    r->d[4] = 0x00000078u;                      /* 0x052414 moveq #$78,d4 */
    r->d[5] = 0x00000003u;                      /* 0x052416 moveq #$3,d5 */
    r->a[0] = 0x000C1A58u;                      /* 0x052418 lea $c1a58.l,a0 */
    return Gl_02A814(m, r);                     /* 0x05241E jmp $2a814.l */
}

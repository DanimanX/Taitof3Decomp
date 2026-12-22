/* ROM 0x05425E: set bit 7 of A5+0x6317 when a button of A0 or A1 has just been pressed */
#include "kk_auto.h"

int Kk_05425E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->a[4]);                                          /* 0x05425E movem.l d0-d2/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], 0x0002u);                              /* 0x054262 move.w #$2, d0 */
    r->d[1] = set_word(r->d[1], 0x0004u);                              /* 0x054266 move.w #$4, d1 */
L_05426A:
    if ((rd8(m, r->a[0]) & (1u << (r->d[1] & 7u))) == 0u) goto L_054274; /* 0x05426A..0x05426C btst.l d1, (a0) ; beq.b $54274 */
    if ((rd8(m, r->a[0] + 0x1u) & (1u << (r->d[1] & 7u))) == 0u) goto L_054296; /* 0x05426E..0x054272 btst.l d1, $1(a0) ; beq.b $54296 */
L_054274:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x054274 addq.w #$1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x054276 dbra d0, $5426a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05426A;
    r->d[0] = set_word(r->d[0], 0x0002u);                              /* 0x05427A move.w #$2, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);                              /* 0x05427E move.w #$0, d1 */
L_054282:
    if ((rd8(m, r->a[1]) & (1u << (r->d[1] & 7u))) == 0u) goto L_05428C; /* 0x054282..0x054284 btst.l d1, (a1) ; beq.b $5428c */
    if ((rd8(m, r->a[1] + 0x1u) & (1u << (r->d[1] & 7u))) == 0u) goto L_054296; /* 0x054286..0x05428A btst.l d1, $1(a1) ; beq.b $54296 */
L_05428C:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x05428C addq.w #$1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05428E dbra d0, $54282 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_054282;
    goto L_05429C;                                                     /* 0x054292 bra.w $5429c */
L_054296:
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x80u));     /* 0x054296 bset.b #$7, $6317(a5) */
L_05429C:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05429C movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0542A0 rts  */
    return 0;
}

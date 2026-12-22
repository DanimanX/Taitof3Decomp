/* ROM 0x042E4C: ease-in bar width and emit foreground/background HUD sprite for layer 1 or 3 via Kk_003E3C. */
#include "kk_auto.h"

int Kk_042E4C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x4u));               /* 0x042E4C move.w -$4(a6),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u) + 0x6u)); /* 0x042E50 move.w ([$3f1ac,d0.w*4],$6),d0 */
    r->d[5] = 0xFFF00000u;                                              /* 0x042E58 move.l #$fff00000,d5 */
    r->d[4] = rd32(m, r->a[6] - 0x10u);                                 /* 0x042E5E move.l -$10(a6),d4 */
    r->d[5] = r->d[5] - r->d[4];                                        /* 0x042E62 sub.l d4,d5 */
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 2);                        /* 0x042E64 asr.l #2,d5 */
    r->d[4] = r->d[4] + r->d[5];                                        /* 0x042E66 add.l d5,d4 */
    if ((int32_t)r->d[4] >= 0) goto L_042E6C;                           /* 0x042E68 bpl $42e6c */
    r->d[4] = 0u;                                                       /* 0x042E6A moveq #$0,d4 */
L_042E6C:
    wr32(m, r->a[6] - 0x10u, r->d[4]);                                  /* 0x042E6C move.l d4,-$10(a6) */
    r->d[4] = set_word(r->d[4], 0xC000u);                               /* 0x042E70 move.w #$c000,d4 */
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042E88;                  /* 0x042E74 tst.w -$20(a6); 0x042E78 bne $42e88 */
    r->d[2] = set_word(r->d[2], 0x0108u);                               /* 0x042E7A move.w #$108,d2 */
    r->d[3] = set_word(r->d[3], 0x0048u);                               /* 0x042E7E move.w #$48,d3 */
    r->d[5] = set_word(r->d[5], 0x0320u);                               /* 0x042E82 move.w #$320,d5 */
    goto L_042E94;                                                      /* 0x042E86 bra $42e94 */
L_042E88:
    r->d[2] = set_word(r->d[2], 0x0038u);                               /* 0x042E88 move.w #$38,d2 */
    r->d[3] = set_word(r->d[3], 0x0048u);                               /* 0x042E8C move.w #$48,d3 */
    r->d[5] = set_word(r->d[5], 0x0322u);                               /* 0x042E90 move.w #$322,d5 */
L_042E94:
    if (rd32(m, r->a[6] - 0xCu) == 0u) return Kk_003E3C(m, r);        /* 0x042E94 tst.l -$c(a6); 0x042E98 beq $3e3c */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] - 0xCu));               /* 0x042E9E move.w -$c(a6),d1 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[1])); /* 0x042EA2 sub.w d1,d3 */
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042EAC;                  /* 0x042EA4 tst.w -$20(a6); 0x042EA8 bne $42eac */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));    /* 0x042EAA neg.w d1 */
L_042EAC:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x042EAC add.w d1,d2 */
    return Kk_003E3C(m, r);                                             /* 0x042EAE jmp $3e3c.w */
}

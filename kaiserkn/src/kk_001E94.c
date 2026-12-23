/* ROM 0x001E94: set and print the game speed A5-0x1E42: 1.00, 1.25, 1.50, 1.75, 2.00, 4.00 or 0.50. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

int Kk_001E94(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x1E42u));         /* 0x001E94 move.w -$1e42(a5), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x001EA4u + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x001E98 move.w $1ea4(pc, d2.w), d2 */
    r->pc = 0x001EA4u + (uint32_t)(int32_t)(int16_t)r->d[2];         /* 0x001E9C nop ; 0x001E9E nop ; 0x001EA0 jmp ($1ea4(pc, d2.w)); DATA 0x001EA4-0x001EB1: 7 offsets */
    if (r->pc == 0x001EB2u) goto L_001EB2;
    if (r->pc == 0x001ED4u) goto L_001ED4;
    if (r->pc == 0x001EFCu) goto L_001EFC;
    if (r->pc == 0x001F24u) goto L_001F24;
    if (r->pc == 0x001F4Cu) goto L_001F4C;
    if (r->pc == 0x001F74u) goto L_001F74;
    if (r->pc == 0x001F9Cu) goto L_001F9C;
    return -1; /* not counted: impossible, the table holds only the handlers above */
L_001EB2:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001EB2 move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001EB6 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001EC0u);                              /* DATA 0x001EC0-0x001EC5: inline text "1.00" read by 0x0022B2 */ /* 0x001EBC jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0u);                                  /* 0x001EC6 clr.w -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001ECA clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0u);                                  /* 0x001ECE clr.l $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001ED2 rts */
    r->a[7] += 4u;
    return 0;
L_001ED4:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001ED4 move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001ED8 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001EE2u);                              /* DATA 0x001EE2-0x001EE7: inline text "1.25" read by 0x0022B2 */ /* 0x001EDE jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0x400u);                              /* 0x001EE8 move.w #$400, -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001EEE clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x4000000u);                          /* 0x001EF2 move.l #$4000000, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001EFA rts */
    r->a[7] += 4u;
    return 0;
L_001EFC:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001EFC move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001F00 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001F0Au);                              /* DATA 0x001F0A-0x001F0F: inline text "1.50" read by 0x0022B2 */ /* 0x001F06 jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0x300u);                              /* 0x001F10 move.w #$300, -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001F16 clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x3000000u);                          /* 0x001F1A move.l #$3000000, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001F22 rts */
    r->a[7] += 4u;
    return 0;
L_001F24:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001F24 move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001F28 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001F32u);                              /* DATA 0x001F32-0x001F37: inline text "1.75" read by 0x0022B2 */ /* 0x001F2E jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0x200u);                              /* 0x001F38 move.w #$200, -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001F3E clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x2000000u);                          /* 0x001F42 move.l #$2000000, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001F4A rts */
    r->a[7] += 4u;
    return 0;
L_001F4C:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001F4C move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001F50 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001F5Au);                              /* DATA 0x001F5A-0x001F5F: inline text "2.00" read by 0x0022B2 */ /* 0x001F56 jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0x100u);                              /* 0x001F60 move.w #$100, -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001F66 clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x1000000u);                          /* 0x001F6A move.l #$1000000, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001F72 rts */
    r->a[7] += 4u;
    return 0;
L_001F74:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001F74 move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001F78 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001F82u);                              /* DATA 0x001F82-0x001F87: inline text "4.00" read by 0x0022B2 */ /* 0x001F7E jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0x101u);                              /* 0x001F88 move.w #$101, -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x001F8E clr.w -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x1010000u);                          /* 0x001F92 move.l #$1010000, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001F9A rts */
    r->a[7] += 4u;
    return 0;
L_001F9C:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x001F9C move.w #$8300, d6 */
    r->a[0] = 0x61CB46u;                                             /* 0x001FA0 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x001FAAu);                              /* DATA 0x001FAA-0x001FAF: inline text "0.50" read by 0x0022B2 */ /* 0x001FA6 jsr $22b2.w */
    wr16(m, r->a[5] - 0x1E96u, 0u);                                  /* 0x001FB0 clr.w -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0x100u);                              /* 0x001FB4 move.w #$100, -$1e90(a5) */
    wr32(m, r->a[5] + 0x13C2u, 0x100u);                              /* 0x001FBA move.l #$100, $13c2(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001FC2 rts */
    r->a[7] += 4u;
    return 0;
}

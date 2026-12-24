/* ROM 0x00702E: check fighter special-move inputs (0x00749E/0x007904, 0x007408/0x007864/0x00786A, 0x007420/0x0078C8) and set move ID at A2+0x58 with bit 5 of A2+1.
 * ROM 0x0070C2: Ghidra's separate entry for the displacement word ($0058) of the add.w d7,$58(a2) at 0x0070C0, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x007408: edge-detect upper 3 bits of A2+0x66 vs A2+0x67. */
static int sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b0 = (uint8_t)(rd8(m, a2 + 0x66u) >> 4);                /* 0x007408, 0x007410 */
    uint8_t b1 = (uint8_t)(rd8(m, a2 + 0x67u) >> 4);                /* 0x00740C, 0x007412 */
    uint16_t d0w = (uint16_t)(b0 & 7u);                            /* 0x007414 */
    uint16_t d1w = (uint16_t)(b1 & 7u);                            /* 0x007418 */
    d0w ^= d1w;                                                    /* 0x00741C eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                 /* 0x00741E rts */
    return 0;
}

/* ROM 0x007434: map button mask D7.w through word table at 0x007440. */
static int sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)((r->d[7] & 0xFFFFu) << 1);           /* 0x007434 add.w d7,d7 */
    d7w = rd16(m, 0x00007440u + (uint32_t)(int16_t)d7w) & 0x00FFu; /* 0x007436..0x00743A */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[7] += 4u;                                                 /* 0x00743E rts */
    return 0;
}

int Kk_00702E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    uint16_t d7w;

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x0022) {                  /* 0x00702E..0x007034 cmpi.w #$22,$60(a2) ; bgt.b $705a */
        push_long(m, r, 0x0000703Au);                              /* 0x007036 jsr $749e(pc) */
        if (Kk_00749E(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] != 0u) {                             /* 0x00703A beq.b $705a */
            r->a[0] = 0x00006B27u;                                 /* 0x00703C lea.l $6b27(pc),a0 */
            r->a[1] = 0x00006B2Fu;                                 /* 0x007040 lea.l $6b2f(pc),a1 */
            push_long(m, r, 0x00007048u);                          /* 0x007044 jsr $7904(pc) */
            if ((r->pc = 0x007904u, Kk_007904(m, r)) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007048..0x00704A tst.w d0 ; bmi.b $705a */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x00704C bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x0049u);                      /* 0x007052 move.w #$49,$58(a2) */
                r->a[7] += 4u;                                     /* 0x007058 rts */
                return 0;
            }
        }
    }

    push_long(m, r, 0x0000705Eu);                                  /* 0x00705A jsr $7408(pc) */
    if (sKk_007408(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x00705E beq.b $70c6 */
        d7w = (uint16_t)r->d[0];                                   /* 0x007060 move.w d0,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0w = rd16(m, 0x00006B7Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x007062..0x007068 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x00706C beq.w $708e */
            push_long(m, r, 0x00007074u);                          /* 0x007070 jsr $7864(pc) */
            if (Kk_007864(m, r) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007074..0x007076 tst.w d0 ; bmi.b $708e */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x007078 bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x002Eu);                      /* 0x00707E move.w #$2e,$58(a2) */
                push_long(m, r, 0x00007088u);                      /* 0x007084 jsr $7434(pc) */
                if (sKk_007434(m, r) < 0) {
                    return -1;
                }
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x007088 add.w d7,$58(a2) */
                r->a[7] += 4u;                                     /* 0x00708C rts */
                return 0;
            }
        }
        /* 0x00708E */
        if (rd16(m, rd32(m, a2 + 0x2Cu) + 0x58u) != 0u) {          /* 0x00708E..0x007096 tst.w ([$2c,a2],$58) ; bne.w $6a6e */
            r->a[7] += 4u;                                         /* 0x006A6E */
            return 0;
        }
        d0w = rd16(m, 0x00006BACu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x00709A..0x0070A0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0u) {                                           /* 0x0070A4 beq.w $6a6e */
            r->a[7] += 4u;                                         /* 0x006A6E */
            return 0;
        }
        push_long(m, r, 0x000070ACu);                              /* 0x0070A8 jsr $786a(pc) */
        if (Kk_00786A(m, r) < 0) {
            return -1;
        }
        if ((int16_t)r->d[0] >= 0) {                               /* 0x0070AC..0x0070AE tst.w d0 ; bmi.b $70c6 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));   /* 0x0070B0 bset.b #$5,$1(a2) */
            wr16(m, a2 + 0x58u, 0x003Eu);                          /* 0x0070B6 move.w #$3e,$58(a2) */
            push_long(m, r, 0x000070C0u);                          /* 0x0070BC jsr $7434(pc) */
            if (sKk_007434(m, r) < 0) {
                return -1;
            }
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x0070C0 add.w d7,$58(a2) */
            r->a[7] += 4u;                                         /* 0x0070C4 rts */
            return 0;
        }
    }

    /* 0x0070C6 */
    push_long(m, r, 0x000070CAu);                                  /* 0x0070C6 jsr $7420(pc) */
    if (Kk_007420(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0070CA beq.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E rts */
        return 0;
    }
    d7w = (uint16_t)r->d[0];                                       /* 0x0070CE move.w d0,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0028u;                   /* 0x0070D0 move.w #$28,d0 */
    push_long(m, r, 0x000070D8u);                                  /* 0x0070D4 jsr $7864(pc) */
    if (Kk_007864(m, r) < 0) {
        return -1;
    }
    if ((int16_t)r->d[0] >= 0) {                                   /* 0x0070D8..0x0070DA tst.w d0 ; bmi.b $70ea */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));       /* 0x0070DC bset.b #$5,$1(a2) */
        wr16(m, a2 + 0x58u, 0x0038u);                              /* 0x0070E2 move.w #$38,$58(a2) */
        r->a[7] += 4u;                                             /* 0x0070E8 rts */
        return 0;
    }

    /* 0x0070EA */
    if (rd16(m, rd32(m, a2 + 0x30u) + 0x5Au) == 0u) {              /* 0x0070EA..0x0070F2 tst.w ([$30,a2],$5a) ; bne.b $7120 */
        d0w = rd16(m, 0x00006B7Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x0070F4..0x0070FA */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x0070FE beq.w $7120 */
            push_long(m, r, 0x00007106u);                          /* 0x007102 jsr $786a(pc) */
            if (Kk_00786A(m, r) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007106..0x007108 */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x00710A */
                wr16(m, a2 + 0x58u, 0x0043u);                      /* 0x007110 */
                push_long(m, r, 0x0000711Au);                      /* 0x007116 */
                if (sKk_007434(m, r) < 0) {
                    return -1;
                }
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x00711A */
                r->a[7] += 4u;                                     /* 0x00711E rts */
                return 0;
            }
        }
    }

    /* 0x007120 */
    d0w = rd16(m, 0x00006B6Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x007120..0x007126 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                               /* 0x00712A beq.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E */
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d7w;                       /* 0x00712E move.w d7,d1 */
    push_long(m, r, 0x00007134u);                                  /* 0x007130 jsr $78c8(pc) */
    if (Kk_0078C8(m, r) < 0) {
        return -1;
    }
    if ((int16_t)r->d[0] < 0) {                                    /* 0x007134..0x007136 tst.w d0 ; bmi.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E */
        return 0;
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));           /* 0x00713A bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0039u);                                  /* 0x007140 move.w #$39,$58(a2) */
    push_long(m, r, 0x0000714Au);                                  /* 0x007146 jsr $7434(pc) */
    if (sKk_007434(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x00714A add.w d7,$58(a2) */
    r->a[7] += 4u;                                                 /* 0x00714E rts */
    return 0;
}

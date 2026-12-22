/* ROM 0x040FFA: tasks started by 0x040F28 for player 1 (0x040FFA) and 2 (0x04100A): lay out the 8 flying pieces of the frame A6 (table 0x040FBA), then run 0x0410FC */
#include "kk_auto.h"

int Kk_040FFA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040FFAu: goto L_040FFA;
    case 0x0004100Au: goto L_04100A;
    default: return -1;
    }
L_040FFA:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 0x110u;     /* 0x040FFA link.w a6,#-272 */
    wr16(m, r->a[6] - 0x10u, 0u);                                       /* 0x040FFE clr.w -$10(a6) */
    wr16(m, r->a[6] - 0xEu, 0x012Au);                                   /* 0x041002 move.w #$12a,-$e(a6) */
    goto L_04101A;                                                      /* 0x041008 bra $4101a */
L_04100A:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 0x110u;     /* 0x04100A link.w a6,#-272 */
    wr16(m, r->a[6] - 0x10u, 0x0001u);                                  /* 0x04100E move.w #$1,-$10(a6) */
    wr16(m, r->a[6] - 0xEu, 0x032Au);                                   /* 0x041014 move.w #$32a,-$e(a6) */
L_04101A:
    wr32(m, r->a[6] - 0xCu, 0xFFFFFEA0u);                               /* 0x04101A move.l #$fffffea0,-$c(a6) */
    wr32(m, r->a[6] - 0x8u, 0xFFFFFEE0u);                               /* 0x041022 move.l #$fffffee0,-$8(a6) */
    r->d[6] = 0u;                                                       /* 0x04102A moveq #$0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x4566u);      /* 0x04102C move.b $4566(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 2));    /* 0x041030 lsl.w #2,d6 */
    wr8(m, r->a[5] + 0x4566u, (uint8_t)(rd8(m, r->a[5] + 0x4566u) + 0x2Au)); /* 0x041032 addi.b #$2a,$4566(a5) */
    push_long(m, r, 0x0004103Eu); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x041038 jsr $1ffa.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x04103E andi.w #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0008u)); /* 0x041042 subq.w #8,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[0])); /* 0x041044 add.w d0,d6 */
    r->d[7] = 7u;                                                       /* 0x041046 moveq #$7,d7 */
    r->a[4] = r->a[6] - 0x110u;                                         /* 0x041048 lea -$110(a6),a4 */
    r->a[3] = 0x00040FBAu;                                              /* 0x04104C lea $40fba(pc),a3 */
L_041050:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x041050 move.w (a3)+,d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x041052 move.w (a3)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x041054 move.w d1,d0 */
    push_long(m, r, 0x0004105Cu); if (Kk_02A182(m, r) < 0) return -1;   /* 0x041056 jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[2]); /* 0x04105C muls.w d2,d0 */
    r->d[3] = r->d[0];                                                  /* 0x04105E move.l d0,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 1);                        /* 0x041060 asr.l #1,d3 */
    r->d[0] = r->d[0] + r->d[3];                                        /* 0x041062 add.l d3,d0 */
    wr32(m, r->a[4] + 0x8u, r->d[0]);                                   /* 0x041064 move.l d0,$8(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x041068 move.w d1,d0 */
    push_long(m, r, 0x00041070u); if (Kk_02A1E0(m, r) < 0) return -1;   /* 0x04106A jsr $2a1e0.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[2]); /* 0x041070 muls.w d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                        /* 0x041072 asr.l #6,d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                     /* 0x041074 move.w d0,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x041076 move.w d6,d0 */
    push_long(m, r, 0x0004107Eu); if (Kk_02A1E0(m, r) < 0) return -1;   /* 0x041078 jsr $2a1e0.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[2]); /* 0x04107E muls.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x041080 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                      /* 0x041082 ext.l d0 */
    r->d[0] = r->d[0] + 0x00000A00u;                                    /* 0x041084 addi.l #$a00,d0 */
    wr32(m, r->a[4] + 0x10u, r->d[0]);                                  /* 0x04108A move.l d0,$10(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[6];               /* 0x04108E move.b d6,d0 */
    push_long(m, r, 0x00041096u); if (Kk_02A182(m, r) < 0) return -1;   /* 0x041090 jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[2]); /* 0x041096 muls.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x041098 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                      /* 0x04109A ext.l d0 */
    r->d[0] = r->d[0] + 0x00000400u;                                    /* 0x04109C addi.l #$400,d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]);                                  /* 0x0410A2 move.l d0,$18(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x10u);                                 /* 0x0410A6 move.l $10(a4),d0 */
    r->d[0] = r->d[0] << 2;                                             /* 0x0410AA asl.l #2,d0 */
    r->d[2] = r->d[0];                                                  /* 0x0410AC move.l d0,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 2);                        /* 0x0410AE asr.l #2,d2 */
    r->d[0] = r->d[0] + r->d[2];                                        /* 0x0410B0 add.l d2,d0 */
    r->d[0] = r->d[0] + 0xFFFE8000u;                                    /* 0x0410B2 addi.l #$fffe8000,d0 */
    wr32(m, r->a[4] + 0x14u, r->d[0]);                                  /* 0x0410B8 move.l d0,$14(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u);                                 /* 0x0410BC move.l $18(a4),d0 */
    r->d[0] = r->d[0] << 3;                                             /* 0x0410C0 asl.l #3,d0 */
    r->d[2] = r->d[0];                                                  /* 0x0410C2 move.l d0,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 2);                        /* 0x0410C4 asr.l #2,d2 */
    r->d[0] = r->d[0] - r->d[2];                                        /* 0x0410C6 sub.l d2,d0 */
    r->d[0] = r->d[0] - 0x00002000u;                                    /* 0x0410C8 subi.l #$2000,d0 */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);                                  /* 0x0410CE move.l d0,$1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x8u);                                  /* 0x0410D2 move.l $8(a4),d0 */
    r->d[0] = r->d[0] + 0x03000000u;                                    /* 0x0410D6 addi.l #$3000000,d0 */
    wr32(m, r->a[4] + 0xCu, r->d[0]);                                   /* 0x0410DC move.l d0,$c(a4) */
    wr16(m, r->a[4] + 0x4u, rd16(m, r->a[3])); r->a[3] += 2u;           /* 0x0410E0 move.w (a3)+,$4(a4) */
    wr16(m, r->a[4] + 0x2u, rd16(m, r->a[3])); r->a[3] += 2u;           /* 0x0410E4 move.w (a3)+,$2(a4) */
    wr16(m, r->a[4], 0u);                                               /* 0x0410E8 clr.w (a4) */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0055u)); /* 0x0410EA addi.w #$55,d6 */
    r->a[4] = r->a[4] + 0x20u;                                          /* 0x0410EE lea $20(a4),a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0410F2 dbra d7,$41050 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_041050;                    /* dbra taken */
    wr16(m, r->a[6] - 0x4u, 0x0007u);                                   /* 0x0410F6 move.w #$7,-$4(a6) */
    r->pc = 0x000410FCu;
    return Kk_0410FC(m, r);                                             /* falls into 0x0410FC */
}

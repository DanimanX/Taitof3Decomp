/* ROM 0x042A7E: spawn 0x041F22 at priority 0x0A, set up 2P HUD/portrait frame (0x042ACE), run 0x042AEA, and yield at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x040E46: retry Kk_0027FA until Z=1 (a free DMA slot existed at A5-0x28C), yielding a frame between attempts. */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t slot = a5 - 0x028Cu;
    int has_free = 0;
    for (int i = 0; i < 16; i++, slot += 0x12u) {
        if (rd32(m, slot) == 0u) { has_free = 1; break; }
    }
    push_long(m, r, 0x00040E4Au);                                    /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!has_free) {                                                 /* 0x040E4A beq.b $40e58 */
        /* 0x040E4C..0x040E56 (no capture reaches it yet) */
        return -1;
    }
    r->a[7] += 4u;                                                   /* 0x040E58 rts */
    return 0;
}

int Kk_042A7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x042A7Eu: break;
    default: return -1;
    }

    push_long(m, r, 0x00041F22u);                                    /* 0x042A7E move.l #$41f22, -(a7) */
    push_word(m, r, 0x000Au);                                        /* 0x042A84 move.w #$a, -(a7) */
    push_long(m, r, 0x00042A8Cu);                                    /* 0x042A88 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                   /* 0x042A8C addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                        /* 0x042A8E link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x20u;
    wr32(m, r->a[6] - 0x0Cu, 0x00070000u);                           /* 0x042A92 move.l #$70000, -$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0xFFu);                                  /* 0x042A9A st.b -$2(a6) */

    /* 0x042A9E bra.b $42ace */
    wr16(m, r->a[6] - 0x20u, 0x0001u);                               /* 0x042ACE move.w #$1, -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140EAu);                           /* 0x042AD4 move.l #$4140ea, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00613620u);                           /* 0x042ADC move.l #$613620, -$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C4u);                               /* 0x042AE4 move.w #$c6c4, -$14(a6) */

    /* 0x042AEA */
    if (rd8(m, a5 + 0x4560u) != 0u) {                                /* 0x042AEA tst.b $4560(a5); 0x042AEE beq.b $42af4 */
        /* 0x042AF0 jsr $cfe.w (no capture reaches it yet) */
        return -1;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));           /* 0x042AF4 move.w -$20(a6), d0 */
    wr16(m, r->a[6] - 0x1Eu, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042AF8 */
    wr8(m, r->a[6] - 0x01u, 0x00u);                                  /* 0x042B00 sf.b -$1(a6) */
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x10u);                         /* 0x042B04 move.b #$10, ([$ffe4, a6]) */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] - 0x20u));           /* 0x042B0C move.w -$20(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x042B10 */
    r->a[3] = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x042B16 */
    r->a[0] = rd32(m, r->a[3] + 0x08u);                              /* 0x042B1C movea.l $8(a3), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);                  /* 0x042B20 move.w d6, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));           /* 0x042B22 move.w -$20(a6), d0 */
    push_long(m, r, 0x00042B2Au);                                    /* 0x042B26 jsr $432ca(pc) */
    if (Kk_0432CA(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));           /* 0x042B2A move.w -$14(a6), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x01FFu));      /* 0x042B2E andi.w #$1ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));           /* 0x042B32 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x042B34 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                            /* 0x042B36 move.w #$1f, d0 */
    push_long(m, r, 0x00042B3Eu);                                    /* 0x042B3A jsr $40e46(pc) */
    if (sKk_040E46(m, r) < 0) return -1;

    r->a[0] = rd32(m, r->a[3] + 0x10u);                              /* 0x042B3E movea.l $10(a3), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));           /* 0x042B42 move.w -$20(a6), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 5));           /* 0x042B46 lsl.w #$5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1200u));      /* 0x042B48 addi.w #$1200, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x042B4C swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                            /* 0x042B4E move.w #$1f, d0 */
    push_long(m, r, 0x00042B56u);                                    /* 0x042B52 jsr $40e46(pc) */
    if (sKk_040E46(m, r) < 0) return -1;

    wr32(m, r->a[6] - 0x10u, 0x00C00000u);                           /* 0x042B56 move.l #$c00000, -$10(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));           /* 0x042B5E move.w -$20(a6), d0 */
    wr16(m, r->a[6] - 0x04u, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042B62 */
    wr32(m, r->a[6] - 0x08u, 0x00600000u);                           /* 0x042B6A move.l #$600000, -$8(a6) */
    push_long(m, r, 0x00042B76u);                                    /* 0x042B72 jsr $42dea(pc) */
    if (Kk_042DEA(m, r) < 0) return -1;

    push_word(m, r, 0x0001u);                                        /* 0x042B76 move.w #$1, -(a7) */
    push_long(m, r, 0x00042B7Eu);                                    /* 0x042B7A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

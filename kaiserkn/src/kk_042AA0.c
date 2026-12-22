/* ROM 0x042AA0: P2 character-select portrait task; spawns 0x041F18 at priority 0x0A, allocates frame, initializes slot 1 locals, and runs 0x042AEA portrait/palette setup until yielding via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x040E46: retry Kk_0027FA until a free DMA slot exists (Z=1), yielding a frame otherwise. */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t slot = a5 - 0x028Cu;
    int has_free = 0;

    for (int i = 0; i < 16; i++, slot += 0x12u) {
        if (rd32(m, slot) == 0u) {
            has_free = 1;
            break;
        }
    }
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }
    if (!has_free) {                                               /* 0x040E4A beq.b $40e58 */
        /* 0x040E4C..0x040E56 (no capture reaches it yet) */
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x040E58 rts */
    return 0;
}

int Kk_042AA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0w, d6w;
    uint32_t d0l;

    switch (r->pc) {
    case 0x00042AA0u:
        goto L_042AA0;
    default:
        return -1;
    }

L_042AA0:
    push_long(m, r, 0x00041F18u);                                  /* 0x042AA0 move.l #$41f18, -(a7) */
    push_word(m, r, 0x000Au);                                      /* 0x042AA6 move.w #$a, -(a7) */
    push_long(m, r, 0x00042AAEu);                                  /* 0x042AAA jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x042AAE addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                      /* 0x042AB0 link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    wr32(m, a6 - 0x0Cu, 0x00070000u);                              /* 0x042AB4 move.l #$70000, -$c(a6) */
    wr8(m, a6 - 0x02u, 0x00u);                                     /* 0x042ABC sf.b -$2(a6) ; 0x042AC0 bra.b $42ace */

    /* 0x042ACE */
    wr16(m, a6 - 0x20u, 0x0001u);                                  /* 0x042ACE move.w #$1, -$20(a6) */
    wr32(m, a6 - 0x1Cu, 0x004140EAu);                              /* 0x042AD4 move.l #$4140ea, -$1c(a6) */
    wr32(m, a6 - 0x18u, 0x00613620u);                              /* 0x042ADC move.l #$613620, -$18(a6) */
    wr16(m, a6 - 0x14u, 0xC6C4u);                                  /* 0x042AE4 move.w #$c6c4, -$14(a6) */

    /* 0x042AEA */
    if (rd8(m, a5 + 0x4560u) != 0u) {                              /* 0x042AEA tst.b $4560(a5); 0x042AEE beq.b $42af4 */
        /* 0x042AF0 jsr $cfe.w (no capture reaches it yet) */
        return -1;
    }
    d0w = rd16(m, a6 - 0x20u);                                     /* 0x042AF4 move.w -$20(a6), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a6 - 0x1Eu, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x042AF8 */
    wr8(m, a6 - 0x01u, 0x00u);                                     /* 0x042B00 sf.b -$1(a6) */
    wr8(m, rd32(m, a6 - 0x1Cu), 0x10u);                            /* 0x042B04 move.b #$10, ([$ffe4, a6]) */

    d6w = rd16(m, a6 - 0x20u);                                     /* 0x042B0C move.w -$20(a6), d6 */
    d6w = rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d6w * 2u); /* 0x042B10 */
    r->d[6] = set_word(r->d[6], d6w);
    r->a[3] = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d6w * 4u); /* 0x042B16 */
    r->a[0] = rd32(m, r->a[3] + 0x08u);                            /* 0x042B1C movea.l $8(a3), a0 */
    r->d[1] = set_word(r->d[1], d6w);                              /* 0x042B20 move.w d6, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x20u));              /* 0x042B22 move.w -$20(a6), d0 */
    push_long(m, r, 0x00042B2Au);                                  /* 0x042B26 jsr $432ca(pc) */
    if (Kk_0432CA(m, r) < 0) {
        return -1;
    }

    d0w = rd16(m, a6 - 0x14u);                                     /* 0x042B2A move.w -$14(a6), d0 */
    d0w = (uint16_t)((d0w & 0x01FFu) << 4);                        /* 0x042B2E..0x042B32 */
    d0l = (r->d[0] & 0xFFFF0000u) | d0w;
    d0l = (d0l << 16) | (d0l >> 16);                               /* 0x042B34 swap d0 */
    d0l = set_word(d0l, 0x001Fu);                                  /* 0x042B36 move.w #$1f, d0 */
    r->d[0] = d0l;
    push_long(m, r, 0x00042B3Eu);                                  /* 0x042B3A jsr $40e46(pc) */
    if (sKk_040E46(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, r->a[3] + 0x10u);                            /* 0x042B3E movea.l $10(a3), a0 */
    d0w = rd16(m, a6 - 0x20u);                                     /* 0x042B42 move.w -$20(a6), d0 */
    d0w = (uint16_t)((d0w << 5) + 0x1200u);                        /* 0x042B46..0x042B48 */
    d0l = (r->d[0] & 0xFFFF0000u) | d0w;
    d0l = (d0l << 16) | (d0l >> 16);                               /* 0x042B4C swap d0 */
    d0l = set_word(d0l, 0x001Fu);                                  /* 0x042B4E move.w #$1f, d0 */
    r->d[0] = d0l;
    push_long(m, r, 0x00042B56u);                                  /* 0x042B52 jsr $40e46(pc) */
    if (sKk_040E46(m, r) < 0) {
        return -1;
    }

    wr32(m, a6 - 0x10u, 0x00C00000u);                              /* 0x042B56 move.l #$c00000, -$10(a6) */
    d0w = rd16(m, a6 - 0x20u);                                     /* 0x042B5E move.w -$20(a6), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a6 - 0x04u, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x042B62 */
    wr32(m, a6 - 0x08u, 0x00600000u);                              /* 0x042B6A move.l #$600000, -$8(a6) */
    push_long(m, r, 0x00042B76u);                                  /* 0x042B72 jsr $42dea(pc) */
    if (Kk_042DEA(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0001u);                                      /* 0x042B76 move.w #$1, -(a7) */
    push_long(m, r, 0x00042B7Eu);                                  /* 0x042B7A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x08C622: set layer 4 cols 0..0xDF palette/color index to 0xF via 0x08C222 and priority/flip flags to 7 via 0x08C3D2. */
#include "pb_auto.h"

/* ROM 0x08BA40: map layer index D0.w & 3 to dirty-bit index long in D0. */
static int sub_08BA40(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);             /* 0x08BA40 andi.w #$3, d0 */
    r->d[0] = rd32(m, 0x08BA4Eu + (uint32_t)d0 * 4u);   /* 0x08BA44 move.l $8ba4e(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                      /* 0x08BA4C rts */
    return 0;
}

/* ROM 0x08BB36: compute tilemap base address A0 for layer D0.w & 7 at word offset D1.w plus A5-0x626. */
static int sub_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 7u);             /* 0x08BB36 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x08BB4Cu + (uint32_t)d0 * 4u); /* 0x08BB3A movea.l $8bb4c(pc, d0.w*4), a0 */
    int16_t d1 = (int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BB42 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)d1;                        /* 0x08BB46 adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)d1;                        /* 0x08BB48 adda.w d1, a0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x08BB4A rts */
    return 0;
}

/* ROM 0x08C222: mark layer dirty bit in A5+0x2E18 and set low 4 bits (bits 3:0) of tilemap words arg1..arg2 to arg3. */
static int sub_08C222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x08C222 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint16_t arg0, arg1, arg2, arg3, d0w, d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x08C226 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                      /* 0x08C22A move.w $8(a6), d0 */
    r->d[0] = set_word(r->d[0], arg0);
    push_long(m, r, 0x0008C232u);                       /* 0x08C22E bsr.w $8ba40 */
    sub_08BA40(m, r);

    r->a[7] -= 12u;                                     /* 0x08C232 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->a[0] = a5 + 0x2E18u;                             /* 0x08C236 lea.l $2e18(a5), a0 */
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    push_word(m, r, d0w);                               /* 0x08C23A move.w d0, -(a7) */
    d0w = rd16(m, r->a[7]);                             /* 0x08C23C move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                         /* 0x08C23E..0x08C240 move.w d0, d1 ; lsr.w #$3, d1 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)d1w;         /* 0x08C242 adda.w d1, a0 */
    d0w &= 7u;                                          /* 0x08C244 andi.w #$7, d0 */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) | (uint8_t)(1u << (d0w & 7u)))); /* 0x08C248 bset.b d0, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x08C24A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    arg1 = rd16(m, a6_frame + 10u);
    r->d[0] = set_word(r->d[0], arg0);                  /* 0x08C24E move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], arg1);                  /* 0x08C252 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C25Au);                       /* 0x08C256 bsr.w $8bb36 */
    sub_08BB36(m, r);

    arg2 = rd16(m, a6_frame + 12u);                     /* 0x08C25A move.w $c(a6), d2 */
    d2w = (uint16_t)(arg2 - arg1);                      /* 0x08C25E sub.w d1, d2 */
    arg3 = rd16(m, a6_frame + 14u);                     /* 0x08C260 move.w $e(a6), d0 */
    for (;;) {                                          /* 0x08C264..0x08C26C */
        d1w = rd16(m, r->a[0]);
        d1w = (uint16_t)((d1w & 0xFFF0u) | (arg3 & 0x000Fu)); /* 0x08C266 bfins d0, d1{28:4} */
        wr16(m, r->a[0], d1w);
        r->a[0] += 2u;
        if (d2w == 0u) {
            break;
        }
        d2w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x08C270 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x08C274 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x08C276 rts */
    return 0;
}

/* ROM 0x08C3D2: mark layer dirty bit in A5+0x2E18 and set bits [15:13] of tilemap words arg1..arg2 to (arg3 ^ 6) & 7. */
static int sub_08C3D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x08C3D2 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint16_t arg0, arg1, arg2, arg3, d0w, d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x08C3D6 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                      /* 0x08C3DA move.w $8(a6), d0 */
    r->d[0] = set_word(r->d[0], arg0);
    push_long(m, r, 0x0008C3E2u);                       /* 0x08C3DE bsr.w $8ba40 */
    sub_08BA40(m, r);

    r->a[7] -= 12u;                                     /* 0x08C3E2 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->a[0] = a5 + 0x2E18u;                             /* 0x08C3E6 lea.l $2e18(a5), a0 */
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    push_word(m, r, d0w);                               /* 0x08C3EA move.w d0, -(a7) */
    d0w = rd16(m, r->a[7]);                             /* 0x08C3EC move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                         /* 0x08C3EE..0x08C3F0 move.w d0, d1 ; lsr.w #$3, d1 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)d1w;         /* 0x08C3F2 adda.w d1, a0 */
    d0w &= 7u;                                          /* 0x08C3F4 andi.w #$7, d0 */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) | (uint8_t)(1u << (d0w & 7u)))); /* 0x08C3F8 bset.b d0, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x08C3FA movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    arg1 = rd16(m, a6_frame + 10u);
    r->d[0] = set_word(r->d[0], arg0);                  /* 0x08C3FE move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], arg1);                  /* 0x08C402 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C40Au);                       /* 0x08C406 bsr.w $8bb36 */
    sub_08BB36(m, r);

    arg2 = rd16(m, a6_frame + 12u);                     /* 0x08C40A move.w $c(a6), d2 */
    d2w = (uint16_t)(arg2 - arg1);                      /* 0x08C40E sub.w d1, d2 */
    arg3 = (uint16_t)(rd16(m, a6_frame + 14u) ^ 6u);    /* 0x08C410..0x08C414 move.w $e(a6), d0 ; bfchg d0{29:2} */
    for (;;) {                                          /* 0x08C418..0x08C420 */
        d1w = rd16(m, r->a[0]);
        d1w = (uint16_t)((d1w & 0x1FFFu) | ((arg3 & 7u) << 13)); /* 0x08C41A bfins d0, d1{16:3} */
        wr16(m, r->a[0], d1w);
        r->a[0] += 2u;
        if (d2w == 0u) {
            break;
        }
        d2w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x08C424 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x08C428 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x08C42A rts */
    return 0;
}

int Pb_08C622(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x000Fu);                           /* 0x08C622 move.w #$f, -(a7) */
    push_word(m, r, 0x00DFu);                           /* 0x08C626 move.w #$df, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08C62A move.w #$0, -(a7) */
    push_word(m, r, 0x0004u);                           /* 0x08C62E move.w #$4, -(a7) */
    push_long(m, r, 0x0008C638u);                       /* 0x08C632 jsr $8c222.l */
    sub_08C222(m, r);
    r->a[7] += 8u;                                      /* 0x08C638 lea.l $8(a7), a7 */

    push_word(m, r, 0x0007u);                           /* 0x08C63C move.w #$7, -(a7) */
    push_word(m, r, 0x00DFu);                           /* 0x08C640 move.w #$df, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08C644 move.w #$0, -(a7) */
    push_word(m, r, 0x0004u);                           /* 0x08C648 move.w #$4, -(a7) */
    push_long(m, r, 0x0008C652u);                       /* 0x08C64C jsr $8c3d2.l */
    sub_08C3D2(m, r);
    r->a[7] += 8u;                                      /* 0x08C652 lea.l $8(a7), a7 */
    r->a[7] += 4u;                                      /* 0x08C656 rts */
    return 0;
}

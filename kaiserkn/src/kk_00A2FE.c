/* ROM 0x00A2FE: palette viewer of the test menu: read the two joysticks and buttons, find the edges and make the directions repeat (first after A5+0x301E frames, then every A5+0x3020). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00A2FE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00A35Eu: goto L_00A35E;          /* after reading the ports */
    default: break;
    }
    wr8(m, r->a[5] + 0x3017u, rd8(m, r->a[5] + 0x3016u));            /* 0x00A2FE move.b $3016(a5), $3017(a5) */
    wr8(m, r->a[5] + 0x301Bu, rd8(m, r->a[5] + 0x301Au));            /* 0x00A304 move.b $301a(a5), $301b(a5) */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x4A0002u)));       /* 0x00A30A move.b $4a0002.l, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, 0x4A0003u)));       /* 0x00A310 move.b $4a0003.l, d1 */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, 0x4A0007u)));       /* 0x00A316 move.b $4a0007.l, d2 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] << 3));            /* 0x00A31C lsl.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x80u));         /* 0x00A31E andi.b #$80, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] << 4));            /* 0x00A322 lsl.b #$4, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0x70u));         /* 0x00A324 andi.b #$70, d1 */
    r->d[2] = set_byte(r->d[2], (uint8_t)(r->d[2] & 0xFu));          /* 0x00A328 andi.b #$f, d2 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[1]));       /* 0x00A32C or.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[2]));       /* 0x00A32E or.b d2, d0 */
    wr8(m, r->a[5] + 0x3016u, (uint8_t)r->d[0]);                     /* 0x00A330 move.b d0, $3016(a5) */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x4A0002u)));       /* 0x00A334 move.b $4a0002.l, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, 0x4A0003u)));       /* 0x00A33A move.b $4a0003.l, d1 */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, 0x4A0007u)));       /* 0x00A340 move.b $4a0007.l, d2 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] << 2));            /* 0x00A346 lsl.b #$2, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x80u));         /* 0x00A348 andi.b #$80, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0x70u));         /* 0x00A34C andi.b #$70, d1 */
    r->d[2] = set_byte(r->d[2], (uint8_t)((uint8_t)r->d[2] >> 4));   /* 0x00A350 lsr.b #$4, d2 */
    r->d[2] = set_byte(r->d[2], (uint8_t)(r->d[2] & 0xFu));          /* 0x00A352 andi.b #$f, d2 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[1]));       /* 0x00A356 or.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[2]));       /* 0x00A358 or.b d2, d0 */
    wr8(m, r->a[5] + 0x301Au, (uint8_t)r->d[0]);                     /* 0x00A35A move.b d0, $301a(a5) */
L_00A35E:
    r->a[0] = r->a[5] + 0x3016u;                                     /* 0x00A35E lea.l $3016(a5), a0 */
    r->a[1] = r->a[5] + 0x3022u;                                     /* 0x00A362 lea.l $3022(a5), a1 */
    r->d[2] = 0u;                                                    /* 0x00A366 moveq #$0, d2 */
L_00A368:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A368 move.b (a0, d2.w * 4), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0] + 1u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A36C move.b $1(a0, d2.w), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x00A370 not.b d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[1]));       /* 0x00A372 or.b d1, d0 */
    wr8(m, r->a[0] + 2u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, (uint8_t)r->d[0]); /* 0x00A374 move.b d0, $2(a0, d2.w) */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A378 move.b (a0, d2.w * 4), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x00A37C andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0xFu) goto L_00A3CA;                     /* 0x00A380 cmpi.b #$f, d0 ; 0x00A384 beq.b $a3ca */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x00A386 move.w (a1, d2.w * 2), d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_00A3A0;                      /* 0x00A38A beq.b $a3a0 */
    if ((uint16_t)r->d[1] == rd16(m, r->a[5] + 0x301Eu)) goto L_00A3A0; /* 0x00A38C cmp.w $301e(a5), d1 ; 0x00A390 beq.b $a3a0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[0] + 2u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A392 move.b $2(a0, d2.w), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | 0xFu));          /* 0x00A396 ori.b #$f, d0 */
    wr8(m, r->a[0] + 3u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, (uint8_t)r->d[0]); /* 0x00A39A move.b d0, $3(a0, d2.w) */
    goto L_00A3B6;                                                   /* 0x00A39E bra.b $a3b6 */
L_00A3A0:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A3A0 move.b (a0, d2.w * 4), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x00A3A4 andi.b #$f, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0] + 2u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A3A8 move.b $2(a0, d2.w), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xF0u));         /* 0x00A3AC andi.b #$f0, d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[1]));       /* 0x00A3B0 or.b d1, d0 */
    wr8(m, r->a[0] + 3u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, (uint8_t)r->d[0]); /* 0x00A3B2 move.b d0, $3(a0, d2.w) */
L_00A3B6:
    if (rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u) == 0u) goto L_00A3C2; /* 0x00A3B6 tst.w (a1, d2.w * 2) ; 0x00A3BA beq.b $a3c2 */
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u, rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u) - 1u); /* 0x00A3BC subq.w #$1, (a1, d2.w * 2) */
    goto L_00A3DE;                                                   /* 0x00A3C0 bra.b $a3de */
L_00A3C2:
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u, rd16(m, r->a[5] + 0x3020u)); /* 0x00A3C2 move.w $3020(a5), (a1, d2.w * 2) */
    goto L_00A3DE;                                                   /* 0x00A3C8 bra.b $a3de */
L_00A3CA:
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u, rd16(m, r->a[5] + 0x301Eu)); /* 0x00A3CA move.w $301e(a5), (a1, d2.w * 2) */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0] + 2u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u))); /* 0x00A3D0 move.b $2(a0, d2.w), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xF0u));         /* 0x00A3D4 andi.b #$f0, d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] | r->d[1]));       /* 0x00A3D8 or.b d1, d0 */
    wr8(m, r->a[0] + 3u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, (uint8_t)r->d[0]); /* 0x00A3DA move.b d0, $3(a0, d2.w) */
L_00A3DE:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u));           /* 0x00A3DE addq.w #$1, d2 */
    if ((uint16_t)r->d[2] < 2u) goto L_00A368;                       /* 0x00A3E0 cmpi.w #$2, d2 ; 0x00A3E4 bcs.b $a368 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00A3E6 rts */
    r->a[7] += 4u;
    return 0;
}

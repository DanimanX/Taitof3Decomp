/* ROM 0x0A68C0: attract/title prompt flash and start-button handler; toggles prompt via Gl_0A62B0/Gl_0A62E0, triggers sound 0x6B via 0x0B594C and clears prompt via Gl_0A6266/Gl_0A6288 on start, then yields via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x005A5A: look up default byte at offset +2 of sound descriptor D0.w. */
static void s005A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t ptr;
    uint8_t val;

    push_long(m, r, r->a[0]);                               /* 0x005A5A move.l a0, -(a7) */
    a0 = rd32(m, r->a[5] + 0x709Cu);                        /* 0x005A5C movea.l $709c(a5), a0 */
    ptr = rd32(m, a0 + (int32_t)(int16_t)r->d[0] * 4);
    val = rd8(m, ptr + 2u);                                 /* 0x005A60 move.b ([a0,d0.w*4],$2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)val);             /* 0x005A66 andi.w #$ff, d0 */
    r->a[0] = rd32(m, r->a[7]);                             /* 0x005A6A movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x005A6C rts */
}

/* ROM 0x0B594C: queue sound command packet 0x0789 into DPRAM ring buffer. */
static int s0B594C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t saved_sp;
    uint16_t d0w;
    uint32_t a0, a1;

    push_movem(m, r, 0x0703u);                              /* 0x0B594C movem.l d0-d1/a0-a2, -(a7) */
    saved_sp = r->a[7];

    d0w = rd16(m, saved_sp + 0x18u);                        /* 0x0B5950 move.w $18(a7), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a5 + 0x709Cu);                             /* 0x0B5954 movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (int32_t)(int16_t)d0w * 4);           /* 0x0B5958 movea.l (a0,d0.w*4), a0 */
    a0 += 1u;                                               /* 0x0B595C adda.w #$1, a0 */
    r->a[0] = a0;

    d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);                   /* 0x0B5960..0x0B5964 */
    r->d[0] = (uint32_t)d0w;
    a1 = a5 + 0x70A2u;                                      /* 0x0B5968 lea.l $70a2(a5), a1 */
    r->a[1] = a1;
    if (rd8(m, a1 + (int32_t)(int16_t)d0w) != 0u) {         /* 0x0B596C..0x0B5970 */
        /* 0x0B5972..0x0B59B6 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, saved_sp + 0u);                       /* 0x0B59BA movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, saved_sp + 4u);
    r->a[0] = rd32(m, saved_sp + 8u);
    r->a[1] = rd32(m, saved_sp + 12u);
    r->a[2] = rd32(m, saved_sp + 16u);
    r->a[7] = sp + 4u;                                      /* 0x0B59BE rts */
    return 0;
}

int Gl_0A68C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a2 - 0x64u);                     /* 0x0A68C0 move.w -$64(a2), d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                        /* 0x0A68C4 beq.b $a68f0 */
        uint8_t flags = rd8(m, a2 - 0x65u);                 /* 0x0A68C6 move.b -$65(a2), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | flags;
        if ((flags & 1u) != 0u) {                           /* 0x0A68CA..0x0A68D0 btst #$0,-$65(a2); beq */
            push_long(m, r, 0x000A68D6u);                   /* 0x0A68D2 jsr $a62b0(pc) */
            if (Gl_0A62B0(m, r) < 0)
                return -1;
        } else {
            push_long(m, r, 0x000A68DCu);                   /* 0x0A68D8 jsr $a62e0(pc) */
            if (Gl_0A62E0(m, r) < 0)
                return -1;
        }
        d0w = rd16(m, a2 - 0x66u);                          /* 0x0A68DC move.w -$66(a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                    /* 0x0A68E0 beq.b $a68e8 */
            wr16(m, a2 - 0x66u, (uint16_t)(d0w - 1u));      /* 0x0A68E2 subq.w #$1, -$66(a2) */
        } else {
            wr16(m, a2 - 0x64u, 0xFFFFu);                   /* 0x0A68E8 move.w #$ffff, -$64(a2) */
        }
    } else {
        uint8_t b = (uint8_t)~rd8(m, a5 - 0x7F64u);         /* 0x0A68F0..0x0A68F4 */
        b &= 0x30u;                                         /* 0x0A68F6 andi.b #$30, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 0u) {                                      /* 0x0A68FA bne.b $a6910 */
            b = rd8(m, a5 - 0x5D52u);                       /* 0x0A68FC move.b -$5d52(a5), d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b != 0u)                                    /* 0x0A6900 bne.b $a693e */
                goto yield;
            b = (uint8_t)~rd8(m, a5 - 0x7F63u);             /* 0x0A6902..0x0A6906 */
            b &= 0x30u;                                     /* 0x0A6908 andi.b #$30, d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b == 0u)                                    /* 0x0A690C bne.b $a6910 */
                goto yield;                                 /* 0x0A690E bra.b $a693e */
        }

        r->d[0] = set_word(r->d[0], 0x006Bu);               /* 0x0A6910 move.w #$6b, d0 */
        push_long(m, r, 0x000A691Au);                       /* 0x0A6914 jsr $5a5a.l */
        s005A5A(m, r);

        push_word(m, r, 0x0000u);                           /* 0x0A691A move.w #$0, -(a7) */
        push_word(m, r, (uint16_t)r->d[0]);                 /* 0x0A691E move.w d0, -(a7) */
        push_word(m, r, 0x002Du);                           /* 0x0A6920 move.w #$2d, -(a7) */
        push_word(m, r, 0x006Bu);                           /* 0x0A6924 move.w #$6b, -(a7) */
        push_long(m, r, 0x000A692Eu);                       /* 0x0A6928 jsr $b594c.l */
        if (s0B594C(m, r) < 0)
            return -1;
        r->a[7] += 8u;                                      /* 0x0A692E addq.l #$8, a7 */

        wr16(m, a2 - 0x64u, 0x0001u);                       /* 0x0A6930 move.w #$1, -$64(a2) */
        push_long(m, r, 0x000A693Au);                       /* 0x0A6936 jsr $a6266(pc) */
        if (Gl_0A6266(m, r) < 0)
            return -1;
        push_long(m, r, 0x000A693Eu);                       /* 0x0A693A jsr $a6288(pc) */
        if (Gl_0A6288(m, r) < 0)
            return -1;
    }

yield:
    push_word(m, r, 1u);                                    /* 0x0A693E move.w #$1, -(a7) */
    push_long(m, r, 0x000A6948u);                           /* 0x0A6942 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A6948u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A6948..0x0A694A (no capture reaches it yet, not counted) */
    return -1;
}

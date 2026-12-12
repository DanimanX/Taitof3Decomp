/* ROM 0x09C06A: release lock-on layers, add score, play explosion sound 0x55,
 * reset the 16 particle slots, arm handler 0x09C098, and run the explosion
 * shrink/sparkle/smoke tick. */
#include "gl_auto.h"

/* ROM 0x0308A4: release marked slots in one lock-on bank. */
static int sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1w = 0u;                                         /* 0x0308A4 moveq #$0,d1 */
    uint16_t d2w = (uint16_t)r->d[2];

    for (;;) {
        if ((r->d[0] & (1u << (d1w & 31u))) != 0u) {           /* 0x0308A6 btst.l d1,d0 ; beq */
            wr8(m, a1, 0xFFu);                                 /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                          /* 0x0308AC lea.l $1c0(a1),a1 */
        d1w = (uint16_t)(d1w + 1u);                            /* 0x0308B0 addq.w #$1,d1 */
        if (!(d1w < d2w)) {                                    /* 0x0308B2 cmp.w d2,d1 ; bcs */
            break;
        }
    }
    r->d[1] = set_word(0u, d1w);
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0308B6 rts */
    return 0;
}

/* ROM 0x030880: release the object's lock-on collision layers and zero A4+0x3C. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;                             /* 0x030880 lea.l $3c(a4),a0 */
    uint8_t d0b;

    r->a[0] = a0;
    r->d[2] = 8u;                                              /* 0x030884 moveq #$8,d2 */
    d0b = rd8(m, a0);                                          /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                           /* 0x030888 beq.b $30892 */
        r->a[1] = a5 + 0x464Au;                                /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x00030892u);                          /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    d0b = rd8(m, a0 + 2u);                                     /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                           /* 0x030896 beq.b $308a0 */
        r->a[1] = a5 + 0x544Au;                                /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x000308A0u);                          /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                           /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                             /* 0x0308A2 rts */
    return 0;
}

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes into DPRAM ring buffer A1+D1. */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }
    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA. */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    switch (0x0B568Eu + (int32_t)off) {
    case 0x0B5698u:
        if (Gl_0B5698(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0B574Eu:
        if (sGl_0B574E(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0B57D0u:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x09C278: reset the 16 particle slots at A4+0x80 (stride 0x10). */
static int sGl_09C278(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x80u;                             /* 0x09C278 lea.l $80(a4),a0 */
    uint16_t d1w = 0x000Fu;                                    /* 0x09C27C moveq #$f,d1 */

    r->d[0] = 0xFFFFFFFFu;                                     /* 0x09C27E moveq #$ff,d0 */
    do {
        wr16(m, a0, 0xFFFFu);                                  /* 0x09C280 move.w d0,(a0) */
        a0 += 0x10u;                                           /* 0x09C282 lea.l $10(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                            /* 0x09C286 dbra d1,$9c280 */
    } while (d1w != 0xFFFFu);
    r->d[1] = set_word(0u, d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                             /* 0x09C28A rts */
    return 0;
}

/* ROM 0x09C37E: render the particle pool via Gl_02941E. */
static int sGl_09C37E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)r->d[0] >> 8);           /* 0x09C37E asr.l #$8,d0 */

    r->d[0] = set_word(d0, (uint16_t)d0 + 0x0100u);            /* 0x09C380 addi.w #$100,d0 */
    r->a[0] = 0x0009C38Eu;                                     /* 0x09C384 lea.l $9c38e(pc),a0 */
    return Gl_02941E(m, r);                                    /* 0x09C388 jmp $2941e.l */
}

int Gl_09C06A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint16_t age, d0w, d3w, d4w, d6w;

    r->d[0] = 0x2000u;                                         /* 0x09C06A move.l #$2000,d0 */
    push_long(m, r, 0x0009C076u);                              /* 0x09C070 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0009C07Cu);                              /* 0x09C076 jsr $30880.l */
    if (sGl_030880(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x09C07C addq.w #$2,-$4732(a5) */
    push_word(m, r, 0x0055u);                                  /* 0x09C080 move.w #$55,-(a7) */
    push_long(m, r, 0x0009C08Au);                              /* 0x09C084 jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                             /* 0x09C08A addq.l #$2,a7 */

    push_long(m, r, 0x0009C090u);                              /* 0x09C08C jsr $9c278(pc) */
    if (sGl_09C278(m, r) < 0) {
        return -1;
    }

    wr32(m, a4 + 0x04u, 0x0009C098u);                          /* 0x09C090 move.l #$9c098,$4(a4) */

    /* 0x09C098: advance world position */
    d0 = rd32(m, a4 + 0x08u) + 0x320u + rd32(m, a5 + 0x6908u); /* 0x09C098..09C0AA */
    d1 = rd32(m, a4 + 0x0Cu) + 0xFFFFFE00u + rd32(m, a5 + 0x690Cu); /* 0x09C0A4..09C0AE */
    d2 = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x08u, d0);                                   /* 0x09C0B2 movem.l d0-d1,$8(a4) */
    wr32(m, a4 + 0x0Cu, d1);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    age = rd16(m, a4 + 0x6Au);                                 /* 0x09C0B8 cmpi.w #$5c,$6a(a4) */
    if (age < 0x005Cu) {                                       /* 0x09C0BE bcc.b $9c10c */
        r->a[0] = rd32(m, a4 + 0x60u);                         /* 0x09C0C0 movea.l $60(a4),a0 */
        d3w = rd16(m, a4 + 0x46u);                             /* 0x09C0C4 move.w $46(a4),d3 */
        d4w = rd16(m, a4 + 0x44u);                             /* 0x09C0C8 move.w $44(a4),d4 */
        d6w = (uint16_t)(age - 0x000Cu);                       /* 0x09C0CC..09C0D0 */
        if ((int16_t)d6w >= 0) {                               /* 0x09C0D4 bmi.b $9c100 */
            d6w = (uint16_t)(d6w >> 2);                        /* 0x09C0D6 lsr.w #$2,d6 */
            if (d6w == 0u) {                                   /* 0x09C0D8 beq.b $9c0ea */
                d3w &= 0x00C0u;                                /* 0x09C0EA andi.w #$c0,d3 */
                d2 -= 0x300u;                                  /* 0x09C0EE subi.l #$300,d2 */
            } else if (d6w < 9u) {                             /* 0x09C0DA..09C0DE */
                d3w = (uint16_t)(d6w * 2u + 0x009Eu);          /* 0x09C0E0..09C0E4 */
                d2 -= 0x300u;                                  /* 0x09C0EE subi.l #$300,d2 */
            }
            d4w = (uint16_t)(d4w + d6w);                       /* 0x09C0F4 add.w d6,d4 */
            if (d4w >= 0x00FFu) {                              /* 0x09C0F6..09C0FA */
                d4w = 0x00FFu;                                 /* 0x09C0FC move.w #$ff,d4 */
            }
        }
        r->d[2] = d2;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[6] = set_word(r->d[6], d6w);
        push_long(m, r, 0x0009C106u);                          /* 0x09C100 jsr $29f3a.l */
        if (Gl_029F3A(m, r) < 0) {
            return -1;
        }
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x09C106 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    }

    d0w = rd16(m, a4 + 0x6Au);                                 /* 0x09C10C move.w $6a(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 1u) == 0u) {                                    /* 0x09C110..09C114 */
        uint32_t d4;
        uint16_t sc;
        d0w >>= 1;                                             /* 0x09C116 lsr.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w > 0x0037u) {                                   /* 0x09C118..09C11C bhi.w $9c18e */
            return -1; /* 0x09C18E (no capture reaches it yet, not counted) */
        }
        d4 = rd8(m, 0x0009C032u + (uint32_t)d0w);              /* 0x09C120..09C122 */
        d4 = set_word(d4, (uint16_t)(0x0100u - (uint16_t)d4)); /* 0x09C128..09C12A */
        sc = (uint16_t)(0x0100u - rd16(m, a4 + 0x44u));        /* 0x09C12E..09C134 */
        r->d[0] = set_word(r->d[0], sc);
        d4 = (uint32_t)((uint16_t)d4 * (uint32_t)sc);          /* 0x09C138 mulu.w d0,d4 */
        d4 >>= 8;                                              /* 0x09C13A lsr.l #$8,d4 */
        d4 = set_word(d4, (uint16_t)(0x0100u - (uint16_t)d4)); /* 0x09C13C..09C13E */
        r->d[4] = d4;
        r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x09C142 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u) - 0x200u;                /* 0x09C148 subi.l #$200,d2 */
        r->a[0] = 0x000C4E94u;                                 /* 0x09C14E lea.l $c4e94.l,a0 */
        r->d[3] = set_word(r->d[3], 0x00CAu);                  /* 0x09C154 move.w #$ca,d3 */
        r->d[5] = 2u;                                          /* 0x09C158 moveq #$2,d5 */
        push_long(m, r, 0x0009C160u);                          /* 0x09C15A jsr $2a04e.l */
        if (Gl_02A04E(m, r) < 0) {
            return -1;
        }
    }

    if (rd16(m, a4 + 0x6Au) >= 0x004Eu) {                      /* 0x09C160..09C166 bcs.b $9c188 */
        r->d[2] = 1u;                                          /* 0x09C168 moveq #$1,d2 */
        r->d[3] = 1u;                                          /* 0x09C16A moveq #$1,d3 */
        r->d[4] = 1u;                                          /* 0x09C16C moveq #$1,d4 */
        push_long(m, r, 0x0009C172u);                          /* 0x09C16E jsr $9c2a6(pc) */
        if (Gl_09C2A6(m, r) < 0) {
            return -1;
        }
        if ((rd8(m, a4 + 0x6Bu) & 1u) != 0u) {                 /* 0x09C172..09C178 */
            r->d[0] = rd32(m, a4 + 0x10u) - 0x100u;            /* 0x09C17A..09C17E */
            push_long(m, r, 0x0009C188u);                      /* 0x09C184 jsr $9c37e(pc) */
            if (sGl_09C37E(m, r) < 0) {
                return -1;
            }
        }
    }

    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + 1u)); /* 0x09C188 addq.w #$1,$6a(a4) */
    r->a[7] += 4u;                                             /* 0x09C18C rts */
    return 0;
}

/* Exported entry for the differential test of 0x09C37E (its own capture). */
int Gl_09C37E(const f3mem_t *m, f3regs_t *r)
{
    return sGl_09C37E(m, r);
}

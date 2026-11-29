/* ROM 0x006866: XOR blit of a row/column-counted block. 8(A6) = source,
 * 0xC(A6) = destination, 0x10(A6) = flag long. The source starts with a row
 * word, a column word, then rows*cols longs. The four direction fixups at the
 * table 0x68B0 are picked by the flag's top two bits (0x68C0/0x68CA/0x68D8/
 * 0x68EA); each sets the column stride D2.w, the row stride D3.w and the first
 * destination, and the flag's low word is cleared so every long copied is
 * XORed with the flag's high word. Only the destination longs change; the
 * movem/unlk restore every register used.
 */
#include "ea_auto.h"

/* 0x68C0: rows down, columns left to right. */
static void Sub_68C0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[2] = set_word(r->d[2], 0x0004u);              /* 0x68C0 move.w #$4,d2 */
    r->d[3] = set_word(r->d[3], 0x0100u);              /* 0x68C4 move.w #$100,d3 */
    r->a[7] += 4u;                                     /* 0x68C8 rts */
}

/* 0x68CA: rows down, columns right to left. */
static void Sub_68CA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[2] = set_word(r->d[2], 0xFFFCu);              /* 0x68CA move.w #$fffc,d2 */
    r->d[3] = set_word(r->d[3], 0x0100u);              /* 0x68CE move.w #$100,d3 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u
              - 4u;                                /* 0x68D2 lea.l -$4(a1,d1.w*4),a1 */
    r->a[7] += 4u;                                     /* 0x68D6 rts */
}

/* 0x68D8: rows up, columns left to right. */
static void Sub_68D8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint16_t d4;

    r->d[2] = set_word(r->d[2], 0x0004u);              /* 0x68D8 move.w #$4,d2 */
    r->d[3] = set_word(r->d[3], 0xFF00u);              /* 0x68DC move.w #$ff00,d3 */
    d4 = (uint16_t)((uint16_t)r->d[0] - 1u);           /* 0x68E0 move.w d0,d4 ; 0x68E2 subq.w #1 */
    r->d[4] = set_word(r->d[4], d4);
    d4 = (uint16_t)(d4 << 7);                          /* 0x68E4 lsl.w #$7,d4 */
    r->d[4] = set_word(r->d[4], d4);
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)d4; /* 0x68E6 adda.w d4,a1 */
    r->a[7] += 4u;                                     /* 0x68E8 rts */
}

/* 0x68EA: rows up, columns right to left. */
static void Sub_68EA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint16_t d4;

    r->d[2] = set_word(r->d[2], 0xFFFCu);              /* 0x68EA move.w #$fffc,d2 */
    r->d[3] = set_word(r->d[3], 0xFF00u);              /* 0x68EE move.w #$ff00,d3 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u
              - 4u;                                /* 0x68F2 lea.l -$4(a1,d1.w*4),a1 */
    d4 = (uint16_t)((uint16_t)r->d[0] - 1u);           /* 0x68F6 move.w d0,d4 ; 0x68F8 subq.w #1 */
    r->d[4] = set_word(r->d[4], d4);
    d4 = (uint16_t)(d4 << 7);                          /* 0x68FA lsl.w #$7,d4 */
    r->d[4] = set_word(r->d[4], d4);
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)d4; /* 0x68FC adda.w d4,a1 */
    r->a[7] += 4u;                                     /* 0x68FE rts */
}

int Ea_006866(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0, a1, a2, d0, d1, d4, d5, d6;
    uint32_t target;

    /* 0x006866 link.w a6,#$0 */
    wr32(m, a6, r->a[6]);
    r->a[6] = a6;

    /* 0x00686A movem.l d0-d6/a0-a2,-(a7) : 10 longs */
    r->a[7] = a6 - 40u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->a[0]);
    wr32(m, r->a[7] + 32u, r->a[1]);
    wr32(m, r->a[7] + 36u, r->a[2]);

    a0 = rd32(m, a6 + 8u);                             /* 0x00686E movea.l $8(a6),a0 */
    a1 = rd32(m, a6 + 12u);                            /* 0x006872 movea.l $c(a6),a1 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);        /* 0x006876 move.w (a0)+,d0 */
    a0 += 2u;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a0);        /* 0x006878 move.w (a0)+,d1 */
    a0 += 2u;
    d5 = rd32(m, a6 + 16u);                            /* 0x00687A move.l $10(a6),d5 */
    d5 = d5 & 0xFFFF0000u;                             /* 0x00687E clr.w d5 */
    d4 = (d5 >> 30) & 3u;                              /* 0x006880 bfextu d5{0:2},d4 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;

    a2 = 0x000068B0u;                                  /* 0x006884 lea.l $68b0.l,a2 */
    target = rd32(m, a2 + d4 * 4u);                     /* 0x00688A movea.l (a2,d4.w*4),a2 */
    r->a[2] = target;
    push_long(m, r, 0x00006890u);                      /* 0x00688E jsr (a2) */
    switch (target) {
    case 0x000068C0u: Sub_68C0(m, r); break;
    case 0x000068CAu: Sub_68CA(m, r); break;
    case 0x000068D8u: Sub_68D8(m, r); break;
    case 0x000068EAu: Sub_68EA(m, r); break;
    default:
        return -1;
    }

    d0 = r->d[0];
    d1 = r->d[1];
    d4 = r->d[4];
    a1 = r->a[1];                                      /* the fixup moved the destination */
    for (;;) {                                         /* 0x006890 row loop */
        a2 = a1;                                       /* 0x006890 movea.l a1,a2 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)d1;        /* 0x006892 move.w d1,d4 */
        for (;;) {                                     /* 0x006894 column loop */
            d6 = rd32(m, a0);                          /* 0x006894 move.l (a0)+,d6 */
            a0 += 4u;
            d6 ^= d5;                                  /* 0x006896 eor.l d5,d6 */
            wr32(m, a1, d6);                           /* 0x006898 move.l d6,(a1) */
            a1 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2]; /* 0x00689A adda.w d2,a1 */
            d4 = (d4 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d4 - 1u);        /* 0x00689C subq.w #1,d4 */
            if ((int16_t)(uint16_t)d4 <= 0)            /* 0x00689E bgt.b $6894 */
                break;
        }
        a1 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]; /* 0x0068A0 lea (a2,d3.w) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x0068A4 subq.w #1,d0 */
        if ((int16_t)(uint16_t)d0 <= 0)                /* 0x0068A6 bgt.b $6890 */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    /* 0x0068A8 movem.l (a7)+,d0-d6/a0-a2 */
    {
        uint32_t p = a6 - 40u;
        r->d[0] = rd32(m, p + 0u);
        r->d[1] = rd32(m, p + 4u);
        r->d[2] = rd32(m, p + 8u);
        r->d[3] = rd32(m, p + 12u);
        r->d[4] = rd32(m, p + 16u);
        r->d[5] = rd32(m, p + 20u);
        r->d[6] = rd32(m, p + 24u);
        r->a[0] = rd32(m, p + 28u);
        r->a[1] = rd32(m, p + 32u);
        r->a[2] = rd32(m, p + 36u);
    }
    r->a[6] = rd32(m, a6);                             /* 0x0068AC unlk a6 */
    r->a[7] = sp + 4u;                                 /* 0x0068AE rts */
    return 0;
}

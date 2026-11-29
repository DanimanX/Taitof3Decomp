/* ROM 0x15A1C8: queue a 3-long record (0x15AA20, 0x5B50, 6) through the
 * 0x000C58 ring writer (8-byte records at 0x416000, count at 0x417240), then
 * arm the script pointer at A4+0xE2 and its mode word 3. */
#include "ea_auto.h"

/* 0x000C58: append the record (ptr=8(a6), word=0xC(a6), word=0x10(a6)) to the
 * 0x416000 table indexed by the 0x417240 count; returns D0 = 0, or -1 (and
 * stores nothing) when the count reached 0x30. */
static void s_000c58(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a0, a2, d0, d1, d2;
    uint16_t n;

    r->a[7] = sp - 4u;                              /* 0x000C5C link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 16u;                                 /* 0x000C60 movem.l d1-d2/a0/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[2]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[1]);

    a0 = rd32(m, r->a[6] + 8u);                     /* 0x000C64 */
    d0 = rd32(m, r->a[6] + 0x0Cu);                  /* 0x000C68 */
    d1 = rd32(m, r->a[6] + 0x10u);                  /* 0x000C6C */
    d2 = set_word(r->d[2], rd16(m, 0x417240u));     /* 0x000C70 */

    if ((int16_t)(uint16_t)d2 >= 0x30) {            /* 0x000C76 cmpi.w #$30 ; bge */
        d0 = 0xFFFFFFFFu;                           /* 0x000CAC moveq #$FF,d0 */
    } else {
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 3)); /* 0x000C7C lsl.w #3 */
        a2 = 0x00416000u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x000C7E..0x000C84 */
        wr16(m, a2, (uint16_t)d1);                  /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                       /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2 + 6u, (uint16_t)d0);             /* 0x000C8C move.w d0,$6(a2) */
        wr16(m, 0x417242u, 2u);                     /* 0x000C90 */
        n = (uint16_t)(rd16(m, 0x417240u) + 1u);    /* 0x000C98 addq.w #1 */
        wr16(m, 0x417240u, n);
        d0 = 0u;                                    /* 0x000C9E moveq #0,d0 */
    }

    r->a[2] = rd32(m, r->a[7] + 0u);                /* 0x000CA0 movem.l (a7)+,d1-d2/a0/a2 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[6] = rd32(m, r->a[7]);                     /* 0x000CA4 unlk a6 */
    r->a[7] += 4u;
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x000CAA rts */
}

int Ea_15A1C8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    push_long(m, r, 6u);                            /* 0x15A1C8 */
    push_long(m, r, 0x5B50u);                       /* 0x15A1CE */
    push_long(m, r, 0x15AA20u);                     /* 0x15A1D4 */
    push_long(m, r, 0x15A1E0u);                     /* 0x15A1DA jsr $C58 */
    s_000c58(m, r);
    r->a[7] += 12u;                                 /* 0x15A1E0 lea.l $C(a7),a7 */

    wr32(m, a4 + 0xE2u, 0x0015A79Cu);               /* 0x15A1E4 */
    wr16(m, a4 + 0xE6u, 3u);                        /* 0x15A1EC */
    r->a[7] += 4u;                                  /* 0x15A1F2 rts */
    return 0;
}

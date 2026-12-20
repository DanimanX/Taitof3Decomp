/* ROM 0x056006: Game Over screen task: clear tilemap/color RAM (0x0024D6), set layer scroll (0x05609A), wait 8 frames, draw "GAME" and "OVER" text (0x04813E), and enter scroll-in helper 0x0560BE (which yields via 0x000A86). */
#include "kk_auto.h"

/* ROM 0x0024D6: clear 0x610000 (0x1000 longs) and fill 0x62A000 (0x200 longs) with 0x003F. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                           /* 0x0024D6 lea $610000.l,a0 */
    r->d[1] = 0x00001000u;                                           /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                    /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                           /* 0x0024E8 lea $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                           /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                            /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                          /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x04813E: draw a NUL-terminated ASCII string from A1 into tilemap at A0 using font table 0x048092 / 0x10671E. */
static void sKk_04813E(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t ch;

        r->d[0] = set_word(r->d[0], 0u);                             /* 0x04813E clr.w d0 */
        ch = rd8(m, r->a[1]); r->a[1] += 1u;                         /* 0x048140 move.b (a1)+,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                              /* 0x048142 bne.b $4813c */
            break;
        }
        push_long(m, r, 0x0004813Eu);                                /* 0x04813C bsr.b $48146 */
        {
            uint32_t d1 = r->a[1];                                   /* 0x048146 move.l a1,d1 */
            uint16_t idx = (uint16_t)(((uint16_t)r->d[0] - 0x0020u) & 0x003Fu); /* 0x048148..0x04814C */
            int16_t off = (int16_t)rd16(m, 0x00048092u + (uint32_t)idx * 2u);   /* 0x048150 */
            uint32_t a1 = (uint32_t)((int32_t)0x0010671Eu + (int32_t)off);      /* 0x048156..0x04815C */
            uint32_t d0 = (r->d[0] & 0xFFFF0000u) | idx;

            r->d[1] = d1;
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a1);                   /* 0x04815E move.w (a1),d0 */
            r->a[0] -= 4u; wr32(m, r->a[0], d0);                     /* 0x048160 move.l d0,-(a0) */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x28u);           /* 0x048162 move.w $28(a1),d0 */
            wr32(m, r->a[0] - 0x80u, d0);                            /* 0x048166 move.l d0,-$80(a0) */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x02u);           /* 0x04816A move.w $2(a1),d0 */
            r->a[0] -= 4u; wr32(m, r->a[0], d0);                     /* 0x04816E move.l d0,-(a0) */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x2Au);           /* 0x048170 move.w $2a(a1),d0 */
            wr32(m, r->a[0] - 0x80u, d0);                            /* 0x048174 move.l d0,-$80(a0) */
            r->d[0] = d0;
            r->a[1] = d1;                                            /* 0x048178 movea.l d1,a1 */
            r->a[7] += 4u;                                           /* 0x04817A rts */
        }
    }
    r->a[7] += 4u;                                                   /* 0x048144 rts */
}

int Kk_056006(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x056006u: break;
    case 0x056018u: goto L_056018;
    default: return -1;
    }

    push_long(m, r, 0x0005600Cu);                                    /* 0x056006 jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) return -1;
    push_long(m, r, 0x00056010u);                                    /* 0x05600C jsr $5609a(pc) */
    if (Kk_05609A(m, r) < 0) return -1;
    push_word(m, r, 0x0008u);                                        /* 0x056010 move.w #$8,-(a7) */
    push_long(m, r, 0x00056018u);                                    /* 0x056014 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056018:
    r->a[7] += 2u;                                                   /* 0x056018 addq.l #$2,a7 */
    r->d[0] = 0xC66A0000u;                                           /* 0x05601A move.l #$c66a0000,d0 */
    r->a[0] = 0x006104C8u;                                           /* 0x056020 lea $6104c8.l,a0 */
    r->a[1] = 0x0005604Eu;                                           /* 0x056026 lea $5604e(pc),a1 */
    push_long(m, r, 0x00056030u);                                    /* 0x05602A jsr $4813e.l */
    sKk_04813E(m, r);
    r->d[0] = 0xC66A0000u;                                           /* 0x056030 move.l #$c66a0000,d0 */
    r->a[0] = 0x006104A4u;                                           /* 0x056036 lea $6104a4.l,a0 */
    r->a[1] = 0x00056053u;                                           /* 0x05603C lea $56053(pc),a1 */
    push_long(m, r, 0x00056046u);                                    /* 0x056040 jsr $4813e.l */
    sKk_04813E(m, r);
    push_long(m, r, 0x0005604Au);                                    /* 0x056046 jsr $560be(pc) */
    /* ROM 0x0560BE: start scroll-in loop and yield first frame via 0x000A86 */
    r->d[5] = 0u;                                                    /* 0x0560BE moveq #$0,d5 */
    push_word(m, r, 0x0001u);                                        /* 0x0560C0 move.w #$1,-(a7) */
    push_long(m, r, 0x000560C8u);                                    /* 0x0560C4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

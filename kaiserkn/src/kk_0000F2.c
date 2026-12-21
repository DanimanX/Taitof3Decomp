/* ROM 0x0000F2: reset the board, clear video memory and jump to the RAM test. */
#include "kk_auto.h"

int Kk_0000F2(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                            /* 0x0000F2 ori.w #$700,sr */
    r->d[0] = 0;                                 /* 0x0000F6 moveq */
    /* 0x0000F8 movec d0,cacr disables the cache, outside f3regs_t. */
    wr16(m, 0x4A0000u, 0);                       /* 0x0000FC clr.w */
    wr8(m, 0xC80000u, 0xFFu);                    /* 0x000102 st */
    wr16(m, 0x4C0000u, 0x0100u);                 /* 0x000108 move.w */
    r->a[0] = 0x4A0000u;                         /* 0x000110 lea */
    wr16(m, r->a[0] + 6u, 0x8800u);              /* 0x000116 move.w */
    wr16(m, r->a[0] + 0x16u, 0xFF00u);           /* 0x00011C move.w */
    wr16(m, r->a[0] + 2u, 0x0088u);              /* 0x000122 move.w */
    wr16(m, r->a[0] + 0x12u, 0);                 /* 0x000128 move.w */

    r->a[0] = 0x660000u;                         /* 0x00012E movea.l */
    r->d[1] = 15u;                               /* 0x000134 moveq */
    r->d[0] = 0;                                 /* 0x000136 moveq */
    do {
        wr16(m, r->a[0], 0);                     /* 0x000138 move.w */
        r->a[0] += 2u;
        r->d[1] = (uint16_t)(r->d[1] - 1u);      /* 0x00013A dbra */
    } while (r->d[1] != 0xFFFFu);

    r->a[0] = 0x600000u;                         /* 0x00013E movea.l */
    r->d[1] = 0xFFFFu;                           /* 0x000144 move.w */
    r->d[0] = 0;                                 /* 0x000148 moveq */
    do {
        /* 0x00014A move.l: the last $10000 bytes are unmapped in f3mem. */
        if (r->a[0] < F3_GFX_BASE + F3_GFX_SIZE)
            wr32(m, r->a[0], 0);
        r->a[0] += 4u;
        r->d[1] = (uint16_t)(r->d[1] - 1u);      /* 0x00014C dbra */
    } while (r->d[1] != 0xFFFFu);
    /* 0x000150..0x000156 moveq/swap/subq/bne counts down from $30000 to zero. */
    wr16(m, 0x4A0000u, 0);                       /* 0x000158 clr.w */

    r->a[0] = 0x621000u;                         /* 0x00015E movea.l */
    wr16(m, r->a[0], 0xF0u);                     /* 0x000164 move.w */
    r->a[0] += 2u;
    r->d[1] = 0x800u;                            /* 0x000168 move.w */
    r->d[0] = 0;                                 /* 0x00016C moveq */
    do {
        wr16(m, r->a[0], 0);                     /* 0x00016E move.w */
        r->a[0] += 2u;
        r->d[1] = (uint16_t)(r->d[1] - 1u);      /* 0x000170 dbra */
    } while (r->d[1] != 0xFFFFu);

    /* 0x000174/0x000196 movea.l, 0x00017A/0x00019C move.w,
     * 0x00017E move.w and 0x0001A0 moveq select the two line RAM fills. */
    for (unsigned pass = 0; pass < 2; ++pass) {
        r->a[0] = 0x620000u;
        r->d[1] = 0x7FFu;
        r->d[0] = pass ? 0 : 0x040Fu;
        do {
            wr16(m, r->a[0], (uint16_t)r->d[0]); /* 0x000182/0x0001A2 move.w */
            r->a[0] += 2u;
            r->d[1] = (uint16_t)(r->d[1] - 1u);  /* 0x000184/0x0001A4 dbra */
        } while (r->d[1] != 0xFFFFu);
        /* 0x000188..0x00018E, 0x0001A8..0x0001AE delay loops as above. */
        r->d[0] = 0;
        wr16(m, 0x4A0000u, 0);                   /* 0x000190/0x0001B0 clr.w */
    }
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | 4u);  /* 0x0001AC clears X, 0x0001B0 sets Z */
    r->a[5] = 0x410000u;                         /* 0x0001B6 movea.l */
    r->a[0] = 0x0001C8u;                         /* 0x0001BC lea */
    r->pc = 0x0011E0u;                           /* 0x0001C2 jmp */
    return 0;
}

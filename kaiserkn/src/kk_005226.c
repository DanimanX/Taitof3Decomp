/* ROM 0x005226: set bit 14 on 224×3 words in four VRAM regions and set bits 2,3,13 on 224 words in one region */
#include "kk_auto.h"

int Kk_005226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a1, a2, a3, a4;
    int i;

    /* 0x005226 movem.l d0-d1/a1-a4,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] +  0u, r->d[0]);
    wr32(m, r->a[7] +  4u, r->d[1]);
    wr32(m, r->a[7] +  8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);
    wr32(m, r->a[7] + 20u, r->a[4]);

    /* 0x00522A lea.l $62b200.l,a1 */
    a1 = 0x0062B200u;
    /* 0x005230 lea.l $62b400.l,a2 */
    a2 = 0x0062B400u;
    /* 0x005236 lea.l $62b600.l,a3 */
    a3 = 0x0062B600u;
    /* 0x00523C lea.l $626000.l,a4 */
    a4 = 0x00626000u;

    /* 0x005242 move.w -$7ef8(a5),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + (uint32_t)(int32_t)0xFFFF8108u);
    /* 0x005246 adda.w d0,a1 */
    a1 += (uint32_t)(int32_t)(int16_t)d0;
    /* 0x005248 adda.w d0,a2 */
    a2 += (uint32_t)(int32_t)(int16_t)d0;
    /* 0x00524A adda.w d0,a3 */
    a3 += (uint32_t)(int32_t)(int16_t)d0;
    /* 0x00524C adda.w d0,a4 */
    a4 += (uint32_t)(int32_t)(int16_t)d0;

    /* 0x00524E move.w #$df,d0 */
    d0 = 0x000000DFu;

    /* 0x005252..0x005282 loop (dbra d0,$5252) — 224 iterations */
    for (i = 0; i < 224; i++) {
        /* 0x005252 move.w (a1),d1 */
        d1 = rd16(m, a1);
        /* 0x005254 andi.w #$3fff,d1 */
        d1 &= 0x3FFFu;
        /* 0x005258 ori.w #$4000,d1 */
        d1 |= 0x4000u;
        /* 0x00525C move.w d1,(a1)+ */
        wr16(m, a1, (uint16_t)d1);
        a1 += 2u;

        /* 0x00525E move.w (a2),d1 */
        d1 = rd16(m, a2);
        /* 0x005260 andi.w #$3fff,d1 */
        d1 &= 0x3FFFu;
        /* 0x005264 ori.w #$4000,d1 */
        d1 |= 0x4000u;
        /* 0x005268 move.w d1,(a2)+ */
        wr16(m, a2, (uint16_t)d1);
        a2 += 2u;

        /* 0x00526A move.w (a3),d1 */
        d1 = rd16(m, a3);
        /* 0x00526C andi.w #$3fff,d1 */
        d1 &= 0x3FFFu;
        /* 0x005270 ori.w #$4000,d1 */
        d1 |= 0x4000u;
        /* 0x005274 move.w d1,(a3)+ */
        wr16(m, a3, (uint16_t)d1);
        a3 += 2u;

        /* 0x005276 move.w (a4),d1 */
        d1 = rd16(m, a4);
        /* 0x005278 ori.w #$f3,d1 */
        d1 |= 0x00F3u;
        /* 0x00527C andi.w #$ff5d,d1 */
        d1 &= 0xFF5Du;
        /* 0x005280 move.w d1,(a4)+ */
        wr16(m, a4, (uint16_t)d1);
        a4 += 2u;
    }

    /* 0x005286 lea.l $626000.l,a2 */
    a2 = 0x00626000u;
    /* 0x00528C lea.l $627400.l,a3 */
    a3 = 0x00627400u;

    /* 0x005292 move.w -$7ef8(a5),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + (uint32_t)(int32_t)0xFFFF8108u);
    /* 0x005296 adda.w d0,a2 */
    a2 += (uint32_t)(int32_t)(int16_t)d0;
    /* 0x005298 adda.w d0,a3 */
    a3 += (uint32_t)(int32_t)(int16_t)d0;

    /* 0x00529A move.w #$df,d0 */
    d0 = 0x000000DFu;

    /* 0x00529E..0x0052A6 loop (dbra d0,$529e) — 224 iterations */
    for (i = 0; i < 224; i++) {
        /* 0x00529E ori.w #$c,(a2)+ */
        wr16(m, a2, (uint16_t)(rd16(m, a2) | 0x000Cu));
        a2 += 2u;
        /* 0x0052A2 ori.w #$2000,(a3)+ */
        wr16(m, a3, (uint16_t)(rd16(m, a3) | 0x2000u));
        a3 += 2u;
    }

    /* 0x0052AA movem.l (a7)+,d0-d1/a1-a4 */
    r->d[0] = rd32(m, r->a[7] +  0u);
    r->d[1] = rd32(m, r->a[7] +  4u);
    r->a[1] = rd32(m, r->a[7] +  8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;  /* 0x0052AE rts */
    return 0;
}

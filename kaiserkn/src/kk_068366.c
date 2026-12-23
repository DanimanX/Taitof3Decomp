/* ROM 0x068366: animated sprite slide-in and orbit task; sweeps X from -0x80 to +0x18 by +5.5 pixels/frame while drawing Kk_0687B4, then loops calling 0x05DE70 (slot 1, path 0x10) and Kk_0687B4 each frame. */
#include "kk_auto.h"

int Kk_068366(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00068366u: goto L_068366;
    case 0x00068392u: goto L_068392;
    case 0x000683E2u: goto L_0683E2;
    default: return -1;
    }

L_068366:
    r->d[0] = 0xFF800000u;                                         /* 0x068366 move.l #$ff800000, d0 */
    goto L_06836C;

L_068392:
    r->a[7] += 2u;                                                 /* 0x068392 addq.l #$2, a7 */
    if ((int32_t)r->d[0] >= 0x00180000) {                          /* 0x068394..0x06839C cmpi.l #$180000, d0 ; bge.b $683a0 ; bra.w $6836c */
        goto L_0683A0;
    }

L_06836C:
    r->d[0] += 0x00058000u;                                        /* 0x06836C addi.l #$58000, d0 */
    push_long(m, r, r->d[0]);                                      /* 0x068372 movem.l d0, -(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x068376 swap d0 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[0]);                      /* 0x068378 move.w d0, $677e(a5) */
    push_long(m, r, 0x00068380u);                                  /* 0x06837C jsr $687b4(pc) */
    if (Kk_0687B4(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x068380 move.w #$0, $677e(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x068386 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                      /* 0x06838A move.w #$1, -(a7) */
    push_long(m, r, 0x00068392u);                                  /* 0x06838E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0683E2:
    r->a[7] += 2u;                                                 /* 0x0683E2 addq.l #$2, a7 ; 0x0683E4 bra.w $683a0 */

L_0683A0:
    push_long(m, r, r->d[0]);                                      /* 0x0683A0 movem.l d0, -(a7) */
    r->d[0] = 0x00100001u;                                         /* 0x0683A4 move.l #$100001, d0 */
    push_long(m, r, 0x000683B0u);                                  /* 0x0683AA jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0683B0 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x0683B4 movem.l d0, -(a7) */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0683B8 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0683BC swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0683BE move.w d1, $6782(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0683C2 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x000683CAu);                                  /* 0x0683C6 jsr $687b4(pc) */
    if (Kk_0687B4(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x0683CA move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                     /* 0x0683D2 move.l #$0, $6782(a5) */
    push_word(m, r, 0x0001u);                                      /* 0x0683DA move.w #$1, -(a7) */
    push_long(m, r, 0x000683E2u);                                  /* 0x0683DE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

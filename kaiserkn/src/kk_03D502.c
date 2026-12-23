/* ROM 0x03D502: draw four edges of a w x h box at (D0.hi, D1.hi) with attr D4.b using A0 sprite cursor. */
#include "kk_auto.h"

/* ROM 0x03D534: emit horizontal box edge sprites (D0=(x,w-1), D1.w=y, D4.b=attr) advancing A0; restores D0 from D5. */
static int sKk_03D534(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[0];                                                  /* 0x03D534 move.l d0,d5 */
L_03D536:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D536 swap d0 */
    cy = (uint16_t)r->d[0] < 0x0010u;                                   /* flag before the write */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0010u)); /* 0x03D538 subi.w #$10,d0 */
    if (cy != 0) goto L_03D562;                                         /* 0x03D53C bcs $3d562 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4544u));                       /* 0x03D53E move.w $4544(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D542 move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D546 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D548 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D54C move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D550 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D554 move.w d1,$6(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D558 addi.w #$10,d0 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D55C lea $10(a0),a0 */
    goto L_03D536;                                                      /* 0x03D560 bra $3d536 */
L_03D562:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D562 addi.w #$10,d0 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4508u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x03D566 move.w ($4508,a5,d0.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D56C move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D570 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D572 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D576 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D57A andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D57E move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D582 lea $10(a0),a0 */
    r->d[0] = r->d[5];                                                  /* 0x03D586 move.l d5,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D588 rts */
}

/* ROM 0x03D58A: emit vertical box edge sprites (D0.w=x, D1=(y,h-1), D4.b=attr) advancing A0; restores D1 from D5. */
static int sKk_03D58A(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[1];                                                  /* 0x03D58A move.l d1,d5 */
L_03D58C:
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D58C swap d1 */
    cy = (uint16_t)r->d[1] < 0x0010u;                                   /* flag before the write */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0010u)); /* 0x03D58E subi.w #$10,d1 */
    if (cy != 0) goto L_03D5B8;                                         /* 0x03D592 bcs $3d5b8 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4546u));                       /* 0x03D594 move.w $4546(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D598 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D59C swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D59E andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5A2 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5A6 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5AA move.w d1,$6(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5AE addi.w #$10,d1 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5B2 lea $10(a0),a0 */
    goto L_03D58C;                                                      /* 0x03D5B6 bra $3d58c */
L_03D5B8:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5B8 addi.w #$10,d1 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x450Au + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x03D5BC move.w ($450a,a5,d1.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D5C2 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D5C6 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D5C8 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5CC move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5D0 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5D4 move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5D8 lea $10(a0),a0 */
    r->d[1] = r->d[5];                                                  /* 0x03D5DC move.l d5,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x03D5DE rts */
}

int Kk_03D502(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D502 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_03D532;                  /* 0x03D504 bmi $3d532 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x03D506 subq.w #1,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_03D532;                  /* 0x03D508 bmi $3d532 */
    push_long(m, r, r->d[5]);                                           /* 0x03D50A move.l d5,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D50C move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D50E move.w d1,-(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D510 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D512 swap d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x00FFu)); /* 0x03D514 andi.w #$ff,d4 */
    push_long(m, r, 0x0003D51Cu); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D518 jsr $3d534(pc) */
    push_long(m, r, 0x0003D520u); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D51C jsr $3d58a(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[7]))); /* 0x03D520 add.w (a7),d1 */
    push_long(m, r, 0x0003D526u); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D522 jsr $3d534(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D526 sub.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); /* 0x03D528 add.w (a7),d0 */
    push_long(m, r, 0x0003D52Eu); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D52A jsr $3d58a(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D52E sub.w (a7)+,d0 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03D530 move.l (a7)+,d5 */
L_03D532:
    r->a[7] += 4u; return 0;                                            /* 0x03D532 rts */
}

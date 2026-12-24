/* ROM 0x03D534: shared routine (was private in 5 files) */
#include "kk_auto.h"

/* ROM 0x03D534: emit horizontal box edge sprites (D0=(x,w-1), D1.w=y, D4.b=attr) advancing A0; restores D0 from D5. */
int Kk_03D534(const f3mem_t *m, f3regs_t *r)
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

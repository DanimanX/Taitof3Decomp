/* ROM 0x03D58A: shared routine (was private in 5 files) */
#include "kk_auto.h"

/* ROM 0x03D58A: emit vertical box edge sprites (D0.w=x, D1=(y,h-1), D4.b=attr) advancing A0; restores D1 from D5. */
int Kk_03D58A(const f3mem_t *m, f3regs_t *r)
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

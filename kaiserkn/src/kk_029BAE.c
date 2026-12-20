/* ROM 0x029BAE: clear globals A5-0x7EE4/-0x7EE0/-0x7EEC, clear VRAM/tile RAM via 0x0024D6, reset palette fade tasks via Kk_00276A, and yield 2 frames to 0x000A86 (later resume segments 0x029BCE..0x029C68 have no captures yet). */
#include "kk_auto.h"

/* ROM 0x001FC4/0x001FC6: fill D1 bytes (D1/2 words) at A0 with D0.w (0 for 0x001FC4). */
static void sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1, d1 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t cnt = (uint16_t)((uint16_t)d1 - 1u);                  /* 0x001FC8 subq.w #$1, d1 */

    for (;;) {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0, (a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1, $1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    r->d[1] = (d1 & 0xFFFF0000u) | cnt;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
}

/* ROM 0x0024D6: zero 0x1000 bytes at 0x610000 and fill 0x200 bytes at 0x62A000 with word 0x003F. */
static void sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    r->d[0] &= 0xFFFF0000u;                                        /* 0x001FC4 clr.w d0 */
    sKk_001FC6(m, r);

    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    sKk_001FC6(m, r);                                              /* 0x0024F8 jmp $1fc6.l */
}

int Kk_029BAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                  /* 0x029BAE moveq #$0, d0 */
    wr32(m, a5 - 0x7EE4u, 0u);                                     /* 0x029BB0 move.l d0, -$7ee4(a5) */
    wr32(m, a5 - 0x7EE0u, 0u);                                     /* 0x029BB4 move.l d0, -$7ee0(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                     /* 0x029BB8 move.l d0, -$7eec(a5) */

    push_long(m, r, 0x00029BC0u);                                  /* 0x029BBC jsr $24d6.w */
    sKk_0024D6(m, r);

    push_long(m, r, 0x00029BC6u);                                  /* 0x029BC0 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0002u);                                      /* 0x029BC6 move.w #$2, -(a7) */
    push_long(m, r, 0x00029BCEu);                                  /* 0x029BCA jsr $a86.w (yield boundary) */
    r->pc = 0x00000A86u;
    return 0;
}

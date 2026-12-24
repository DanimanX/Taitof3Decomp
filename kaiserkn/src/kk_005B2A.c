/* ROM 0x005B2A: shared routine (was private in 39 files) */
#include "kk_auto.h"

/* ROM 0x005B2A: play landing sound effect from 0x005B52 table indexed by A2+0x56. */
int Kk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t idx = rd16(m, a2 + 0x56u);                            /* 0x005B2E move.w $56(a2),d0 */
    int16_t off = (int16_t)(idx * 2u);                             /* 0x005B32 add.w d0,d0 */
    uint16_t snd = rd16(m, (uint32_t)((int32_t)0x00005B52u + (int32_t)off)); /* 0x005B34 move.w (a0,d0.w),d0 */
    uint16_t d1w;

    r->a[0] = 0x00005B52u;                                         /* 0x005B2A lea.l $5b52(pc),a0 */
    r->d[0] = set_word(r->d[0], snd);
    if ((int16_t)snd < 0) {                                        /* 0x005B38 bmi.b $5b50 */
        /* 0x005B50 */
        r->a[7] += 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a2 + 0x14u) - 6u);                    /* 0x005B3A..0x005B3E move.w $14(a2),d1 ; subq.w #$6,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u) {                                               /* 0x005B40 beq.b $5b46 */
        snd = (uint16_t)(snd + 0x00F0u);                           /* 0x005B42 addi.w #$f0,d0 */
        r->d[0] = set_word(r->d[0], snd);
    }
    push_word(m, r, snd);                                          /* 0x005B46 move.w d0,-(a7) */
    push_long(m, r, 0x00005B4Eu);                                  /* 0x005B48 jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x005B4E addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x005B50 rts */
    return 0;
}

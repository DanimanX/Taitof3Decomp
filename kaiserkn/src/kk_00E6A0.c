/* ROM 0x00E6A0: look up a sound/effect ID in table A0 by word index A2+0x56,
 * optionally offset by +0xF0 when A2+0x14 != 6, and enqueue it via 0x096D0A. */
#include "kk_auto.h"

int Kk_00E6A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    int16_t idx;
    uint16_t snd_id;
    uint16_t d1_w;

    idx = (int16_t)rd16(m, a2 + 0x56u);            /* 0x00E6A0 move.w $56(a2),d0 */
    idx = (int16_t)(idx + idx);                    /* 0x00E6A4 add.w d0,d0 */
    snd_id = rd16(m, a0 + (uint32_t)(int32_t)idx); /* 0x00E6A6 move.w (a0,d0.w),d0 */
    r->d[0] = set_word(r->d[0], snd_id);

    if ((int16_t)snd_id < 0) {                     /* 0x00E6AA bmi.b $e6c2 */
        /* 0x00E6C2 */
        r->a[7] += 4u;
        return 0;
    }

    d1_w = (uint16_t)(rd16(m, a2 + 0x14u) - 6u);   /* 0x00E6AC..0x00E6B0 */
    r->d[1] = set_word(r->d[1], d1_w);
    if (d1_w != 0u) {                              /* 0x00E6B2 beq.b $e6b8 */
        snd_id = (uint16_t)(snd_id + 0x00F0u);     /* 0x00E6B4 addi.w #$f0,d0 */
        r->d[0] = set_word(r->d[0], snd_id);
    }

    push_word(m, r, snd_id);                       /* 0x00E6B8 move.w d0,-(a7) */
    push_long(m, r, 0x0000E6C0u);                  /* 0x00E6BA jsr $96d0a.l */
    if (Kk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x00E6C0 addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x00E6C2 rts */
    return 0;
}

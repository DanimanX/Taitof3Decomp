/* ROM 0x04D340: advance particle X D2 by D0, load frame D4.w from 0x04D330[D5.w], increment D5.w, and set A6+4 to 0x04D35A when D5.w >= 6. */
#include "kk_auto.h"

int Kk_04D340(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d4w;

    r->d[2] += r->d[0];                                            /* 0x04D340 add.l d0,d2 */
    d4w = rd16(m, 0x0004D330u + (uint32_t)(int32_t)(int16_t)d5w * 2u); /* 0x04D342 move.w $4d330(pc,d5.w*2),d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d5w = (uint16_t)(d5w + 1u);                                    /* 0x04D346 addq.w #$1,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (d5w >= 6u) {                                               /* 0x04D348..0x04D34C cmpi.w #$6,d5 ; bcc.b $4d350 */
        wr32(m, r->a[6] + 4u, 0x0004D35Au);                        /* 0x04D350 move.l #$4d35a,$4(a6) */
    }
    r->a[7] += 4u;                                                 /* 0x04D34E / 0x04D358 rts */
    return 0;
}

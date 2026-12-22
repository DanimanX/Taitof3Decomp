#include "kk_auto.h"

/* ROM 0x0861B8: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0861B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000861B8u: goto L0861B8;
    case 0x000861CAu: goto L0861CA;
    default: return -1;
    }
L0861B8:
    /* 0x0861B8 lea.l $86218.l, a3 */ r->a[3] = 0x00086218u;
    /* 0x0861BE move.w #$af, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0xAFu);
L0861C2:
    /* 0x0861C2 move.w (a3), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3]));
    /* 0x0861C4 jsr $47d46.l */ push_long(m, r, 0x000861CAu); r->pc = 0x00047D46u; return 0;
L0861CA:
    /* 0x0861CA asr.w #$8, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)r->d[0] >> 0x8u);
    /* 0x0861CC move.b d0, (a0) */ wr8(m, r->a[0], (uint8_t)r->d[0]);
    /* 0x0861CE adda.w #$2, a0 */ r->a[0] = r->a[0] + (int16_t)0x2u;
    /* 0x0861D2 lsl.l #$6, d1 */ r->d[1] = (uint32_t)r->d[1] << 0x6u;
    /* 0x0861D4 swap d1 */ r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    /* 0x0861D6 eori.w #$3f, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] ^ 0x3Fu);
    /* 0x0861DA move.w d1, (a1)+ */ wr16(m, r->a[1], (uint16_t)r->d[1]); r->a[1] += 2u;
    /* 0x0861DC addq.w #$1, a3 */ r->a[3] = r->a[3] + (int16_t)0x1u;
    /* 0x0861DE dbra d7, $861c2 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L0861C2;
    /* 0x0861E2 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}

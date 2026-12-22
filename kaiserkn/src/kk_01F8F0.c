/* ROM 0x01F8F0: fighter code reached from the code before it. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01F8F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01F8F4u);                                        /* 0x01F8F0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F906;             /* 0x01F8F4..0x01F8FA btst.b #$5, $1(a2) ; beq.b $1f906 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F8FC..0x01F902 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F906:
    if (play_sound(m, r, 0xAEu, 0x01F914u) < 0) return -1;             /* 0x01F906..0x01F914 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01F91Cu);                                        /* 0x01F918 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F920u);                                        /* 0x01F91C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4B) goto L_01F930;             /* 0x01F920..0x01F924 cmpi.w #$4b, d0 ; ble.b $1f930 */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01F926..0x01F92C move.w #$28, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01F930:
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x01F930..0x01F936 move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}

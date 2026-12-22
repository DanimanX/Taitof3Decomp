/* ROM 0x01E4F0: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E4F0 (move 18), 0x01E538 (move 19). */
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

int Kk_01E4F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E538u: goto L_01E538;
    default: goto L_01E4F0;
    }
L_01E4F0:
    if (play_sound(m, r, 0xADu, 0x01E4FEu) < 0) return -1;             /* 0x01E4F0..0x01E4FE jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E510u) < 0) return -1;             /* 0x01E502..0x01E510 jsr $7c16.l, sound 0x62 */
    push_long(m, r, 0x01E51Au);                                        /* 0x01E514 jsr $76f0.l */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01E51Eu);                                        /* 0x01E51A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x28) goto L_01E52E;             /* 0x01E51E..0x01E522 cmpi.w #$28, d0 ; ble.b $1e52e */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x01E524..0x01E52A move.w #$25, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01E52E:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x01E52E..0x01E534 move.w #$1b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01E538:
    if (play_sound(m, r, 0xAEu, 0x01E546u) < 0) return -1;             /* 0x01E538..0x01E546 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E558u) < 0) return -1;             /* 0x01E54A..0x01E558 jsr $7c16.l, sound 0x63 */
    wr16(m, a2 + 0x5Au, 0x0026u);                                      /* 0x01E55C..0x01E562 move.w #$26, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}

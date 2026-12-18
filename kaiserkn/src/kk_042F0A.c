/* ROM 0x042F0A: draw character select portrait tilemap for slot -(A6+0x20) via Kk_003FBE (1P) or Kk_003F94 (2P). */
#include "kk_auto.h"

int Kk_042F0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t slot = rd16(m, a6 - 0x20u);                            /* 0x042F0A move.w -$20(a6),d6 */
    uint16_t char_id;
    uint32_t a3;

    char_id = rd16(m, a5 + 0x454Cu + (uint32_t)((int32_t)(int16_t)slot * 2)); /* 0x042F0E move.w $454c(a5,d6.w*2),d6 */
    r->d[6] = set_word(r->d[6], char_id);
    a3 = rd32(m, 0x0003F1ACu + (uint32_t)((int32_t)(int16_t)char_id * 4)); /* 0x042F14 movea.l $c296(pc,d6.w*4),a3 */
    r->a[3] = a3;

    push_word(m, r, rd16(m, a6 - 0x14u));                          /* 0x042F1A move.w -$14(a6),-(a7) */
    push_long(m, r, rd32(m, a6 - 0x18u));                          /* 0x042F1E move.l -$18(a6),-(a7) */
    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x042F22..0x042F2A cmpi.w #$1,$1ffffe.l ; beq.b $42f32 */
        /* 0x042F32 (no capture reaches it yet, not counted) */
        push_long(m, r, rd32(m, a3 + 0x14u));                      /* 0x042F32 move.l $14(a3),-(a7) */
    } else {
        push_long(m, r, rd32(m, a3 + 0x18u));                      /* 0x042F2C move.l $18(a3),-(a7) */
    }

    if (rd16(m, a6 - 0x20u) == 0u) {                               /* 0x042F36..0x042F3A tst.w -$20(a6) ; bne.b $42f42 */
        push_long(m, r, 0x00042F40u);                              /* 0x042F3C jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
    } else {
        push_long(m, r, 0x00042F46u);                              /* 0x042F42 jsr $3f94.w */
        if (Kk_003F94(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 10u;                                                /* 0x042F46 adda.l #$a,a7 */
    r->a[7] += 4u;                                                 /* 0x042F4C rts */
    return 0;
}

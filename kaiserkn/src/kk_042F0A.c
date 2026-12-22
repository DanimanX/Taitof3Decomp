/* ROM 0x042F0A: draw character select portrait tilemap for slot -(A6+0x20) via Kk_003FBE (1P) or Kk_003F94 (2P). */
#include "kk_auto.h"

static int run(const f3mem_t *m, f3regs_t *r)
{

    if (r->pc == 0x00042F32u) goto L_042F32;
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] - 0x20u));              /* 0x042F0A move.w -$20(a6),d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x042F0E move.w ($454c,a5,d6.w*2),d6 */
    r->a[3] = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x042F14 movea.l ($3f1ac,d6.w*4),a3 */
    push_word(m, r, rd16(m, r->a[6] - 0x14u));                          /* 0x042F1A move.w -$14(a6),-(a7) */
    push_long(m, r, rd32(m, r->a[6] - 0x18u));                          /* 0x042F1E move.l -$18(a6),-(a7) */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_042F32;                 /* 0x042F22 cmpi.w #$1,$1ffffe.l; 0x042F2A beq $42f32 */
    push_long(m, r, rd32(m, r->a[3] + 0x18u));                          /* 0x042F2C move.l $18(a3),-(a7) */
    goto L_042F36;                                                      /* 0x042F30 bra $42f36 */
L_042F32:
    push_long(m, r, rd32(m, r->a[3] + 0x14u));                          /* 0x042F32 move.l $14(a3),-(a7) */
L_042F36:
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042F42;                  /* 0x042F36 tst.w -$20(a6); 0x042F3A bne $42f42 */
    push_long(m, r, 0x00042F40u); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x042F3C jsr $3fbe.w */
    goto L_042F46;                                                      /* 0x042F40 bra $42f46 */
L_042F42:
    push_long(m, r, 0x00042F46u); if (Kk_003F94(m, r) < 0) return -1;   /* 0x042F42 jsr $3f94.w */
L_042F46:
    r->a[7] += 0x0000000Au;                                             /* 0x042F46 adda.l #$a,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x042F4C rts */
}

/* Region 1 only; the ROM region word 0x1FFFFE is 3, so the game never gets there: 0x042F32 is entered directly, and pc is then where the rts returned to. */
int Kk_042F0A(const f3mem_t *m, f3regs_t *r)
{
    const int direct = r->pc == 0x00042F32u;
    const int rc = run(m, r);

    if (direct && rc == 0) r->pc = rd32(m, r->a[7] - 4u);
    return rc;
}

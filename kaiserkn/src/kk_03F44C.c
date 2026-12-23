/* ROM 0x03F44C: task setup routine that yields 1 frame via 0x000A86, updates fighter state slots 0x31CC(A5) and 0x33CC(A5) via Kk_005028, conditionally spawns task 0x0E via Kk_000C4C when (A5)+0x13CB is zero, then spawns tasks 6 and 7 via 0x000C34 and returns. */
#include "kk_auto.h"

/* ROM 0x000C34: deactivate existing task slots matching arg0 via Kk_000B56, then fall through to Kk_000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fallthrough */
}

int Kk_03F44C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03F4AAu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x03F4AA rts */
        r->a[7] += 4u;
        return 0;
    }

    uint8_t b;

    switch (r->pc) {
    case 0x0003F44Cu:
        push_word(m, r, 0x0001u);                                  /* 0x03F44C move.w #$1, -(a7) */
        push_long(m, r, 0x0003F454u);                              /* 0x03F450 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    case 0x0003F454u:
        break;
    default:
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x03F454 addq.l #$2, a7 */

    r->a[0] = r->a[5] + 0x31CCu;                                   /* 0x03F456 lea.l $31cc(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);   /* 0x03F45A move.b $e8(a0), d0 */
    b = rd8(m, r->a[0] + 0xE9u);                                   /* 0x03F45E move.b $e9(a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
    r->sr = (b == 0u) ? (uint16_t)(r->sr | 0x0004u) : (uint16_t)(r->sr & ~0x0004u);
    push_long(m, r, 0x0003F468u);                                  /* 0x03F462 jsr $5028.l */
    if (Kk_005028(m, r) < 0) {
        return -1;
    }

    r->a[0] = r->a[5] + 0x33CCu;                                   /* 0x03F468 lea.l $33cc(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);   /* 0x03F46C move.b $e8(a0), d0 */
    b = rd8(m, r->a[0] + 0xE9u);                                   /* 0x03F470 move.b $e9(a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
    r->sr = (b == 0u) ? (uint16_t)(r->sr | 0x0004u) : (uint16_t)(r->sr & ~0x0004u);
    push_long(m, r, 0x0003F47Au);                                  /* 0x03F474 jsr $5028.l */
    if (Kk_005028(m, r) < 0) {
        return -1;
    }

    if (rd8(m, r->a[5] + 0x13CBu) == 0u) {                         /* 0x03F47A..0x03F47E tst.b $13cb(a5) ; bne.b $3f48a */
        push_word(m, r, 0x000Eu);                                  /* 0x03F480 move.w #$e, -(a7) */
        push_long(m, r, 0x0003F488u);                              /* 0x03F484 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x03F488 addq.l #$2, a7 */
    }

    push_long(m, r, 0x004131CCu);                                  /* 0x03F48A move.l #$4131cc, -(a7) */
    push_word(m, r, 0x0006u);                                      /* 0x03F490 move.w #$6, -(a7) */
    push_long(m, r, 0x0003F498u);                                  /* 0x03F494 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03F498 addq.l #$6, a7 */

    push_long(m, r, 0x004133CCu);                                  /* 0x03F49A move.l #$4133cc, -(a7) */
    push_word(m, r, 0x0007u);                                      /* 0x03F4A0 move.w #$7, -(a7) */
    push_long(m, r, 0x0003F4A8u);                                  /* 0x03F4A4 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03F4A8 addq.l #$6, a7 */

    r->pc = 0x0003F4AAu;                                           /* Stop before the return instruction. */
    return 0;
}

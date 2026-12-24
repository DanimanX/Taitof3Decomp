/* ROM 0x055856: task resume after jsr $b56: drop the wait word, kill/lock the
 * stage tasks (0x00505C), then spawn task 3 with entry 0x05576C and end at the rts. */
#include "kk_auto.h"

/* IDs handled by 0x00505C, in ROM order; flag 1 = jsr $b98 (lock), 0 = jsr $b56 (kill). */
static const uint8_t k505c_id[45] = {
    0x03, 0x04, 0x06, 0x07, 0x08, 0x0A, 0x0B,
    0x0C, 0x0D,
    0x0E, 0x10, 0x1D, 0x1E, 0x28, 0x29, 0x2D, 0x2E, 0x2F, 0x30,
    0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x3E, 0x4A,
    0x4E, 0x4B, 0x52, 0x53, 0x54, 0x57,
    0x58, 0x59,
    0x5A,
    0x5D, 0x5E, 0x60, 0x65, 0x6A, 0x6B, 0x6C
};

static int k505c_is_b98(int i)
{
    return (i == 7 || i == 8 || (i >= 29 && i <= 34) || i == 37);
}

/* ROM 0x00505C: for each task ID, move.w #id,-(a7) ; jsr $b56/$b98 ; addq.l #2,a7,
 * then jsr $276a ; rts.  Returns 1 if a callee yielded to 0x000A86. */
static int Kk_00505C(const f3mem_t *m, f3regs_t *r)
{
    int i;
    for (i = 0; i < 45; i++) {
        uint32_t base = 0x0000505Cu + 10u * (uint32_t)i;    /* 0x00505C..0x00521C */
        push_word(m, r, k505c_id[i]);                       /* base+0 move.w #id,-(a7) */
        push_long(m, r, base + 8u);                         /* base+4 jsr $b56.w / $b98.w */
        if (k505c_is_b98(i)) {
            if (Kk_000B98(m, r) < 0)
                return -1;                                  /* 0x000B8E yield (not counted: impossible, the calls before it would already have left) */
        } else {
            if (Kk_000B56(m, r) < 0) {
                r->pc = 0x00000A86u;                        /* 0x000B94 bra.w $a86 (not run in this copy, not counted here: validated in another file) */
                return 1;
            }
        }
        r->a[7] += 2u;                                      /* base+8 addq.l #$2,a7 */
    }
    push_long(m, r, 0x00005224u);                           /* 0x00521E jsr $276a.l */
    Kk_00276A(m, r);
    r->a[7] += 4u;                                          /* 0x005224 rts */
    return 0;
}

int Kk_055856(const f3mem_t *m, f3regs_t *r)
{
    int y;

    if (r->pc == 0x05586Eu) {                               /* 0x05586E rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    if (r->pc != 0x00055856u)
        return -1;

    r->a[7] += 2u;                                          /* 0x055856 addq.l #$2,a7 */
    push_long(m, r, 0x0005585Eu);                           /* 0x055858 jsr $505c.l */
    y = Kk_00505C(m, r);
    if (y < 0)
        return -1; /* passes on the failure of a callee */
    if (y > 0)
        return 0;                                           /* yielded inside 0x00505C */
    r->a[7] -= 4u;                                          /* 0x05585E move.l #$5576c,-(a7) */
    wr32(m, r->a[7], 0x0005576Cu);
    push_word(m, r, 0x0003u);                               /* 0x055864 move.w #$3,-(a7) */
    push_long(m, r, 0x0005586Cu);                           /* 0x055868 jsr $c56.w */
    Kk_000C56(m, r);
    r->a[7] += 6u;                                          /* 0x05586C addq.l #$6,a7 */
    r->pc = 0x0005586Eu;                                    /* 0x05586E rts (segment exit) */
    return 0;
}

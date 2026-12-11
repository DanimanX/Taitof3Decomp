/* ROM 0x0A84DA: attract-sequence timeline spawner task; clears 0x40F052..0x40F05A, reads spawn entries at 0xAA396 against frame counter 0x40F04C, spawns 0x0A856A/0x0A86F4 via 0x001638, and yields via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A84DA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w;

    push_word(m, r, 0x002Eu);                               /* 0x0A84DA move.w #$2e, -(a7) */
    push_long(m, r, 0x000A84E4u);                           /* 0x0A84DE jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A84E4 addq.l #$2, a7 */

    wr32(m, 0x0040F052u, 0u);                               /* 0x0A84E6 move.l #$0, $40f052.l */
    wr32(m, 0x0040F056u, 0u);                               /* 0x0A84F0 move.l #$0, $40f056.l */
    wr32(m, 0x0040F05Au, 0u);                               /* 0x0A84FA move.l #$0, $40f05a.l */
    r->a[2] = 0x000AA396u;                                  /* 0x0A8504 lea.l $aa396.l, a2 */

    d5w = rd16(m, r->a[2]);                                 /* 0x0A850A move.w (a2), d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (d5w == 0u) {                                        /* 0x0A850C beq.w $a8564 */
        /* 0x0A8564 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (d5w >= rd16(m, 0x0040F04Cu)) {                      /* 0x0A8510..0x0A8516 cmp.w $40f04c.l, d5 ; bcc */
        /* (no capture reaches the skip path yet, not counted) */
        goto yield;
    }

    r->a[2] += 2u;                                          /* 0x0A851A move.w (a2)+, d5 */
    d5w = rd16(m, r->a[2]);                                 /* 0x0A851C move.w (a2)+, d5 */
    r->a[2] += 2u;
    r->d[5] = set_word(r->d[5], d5w);
    if (d5w != 0u) {                                        /* 0x0A851E beq.w $a8538 */
        /* 0x0A8522..0x0A8534 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A86F4u);                       /* 0x0A8522 move.l #$a86f4, -(a7) */
        push_word(m, r, 1u);                                /* 0x0A8528 move.w #$1, -(a7) */
        push_long(m, r, 0x000A8532u);                       /* 0x0A852C jsr $1638.l */
        if (Gl_001638(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0A8532 addq.l #$6, a7 */
    } else {
        wr16(m, 0x0040F072u, rd16(m, r->a[2]));             /* 0x0A8538 move.w (a2)+, $40f072.l */
        r->a[2] += 2u;
        wr16(m, 0x0040F074u, rd16(m, r->a[2]));             /* 0x0A853E move.w (a2)+, $40f074.l */
        r->a[2] += 2u;
        push_long(m, r, 0x000A856Au);                       /* 0x0A8544 move.l #$a856a, -(a7) */
        push_word(m, r, 1u);                                /* 0x0A854A move.w #$1, -(a7) */
        push_long(m, r, 0x000A8554u);                       /* 0x0A854E jsr $1638.l */
        if (Gl_001638(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0A8554 addq.l #$6, a7 */
    }

yield:
    push_word(m, r, 1u);                                    /* 0x0A8556 move.w #$1, -(a7) */
    push_long(m, r, 0x000A8560u);                           /* 0x0A855A jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A8560u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A8560..0x0A8568 (no capture reaches it yet, not counted) */
    return -1;
}

/* partial 0x0A19D6: tick continue timer at 0x41F7DA, trigger sound/clear hooks at 0xF0/0xF1 or end-of-timer at 0x1E0, and draw via Pb_0AA012. */
#include "pb_auto.h"

/* ROM 0x0AA012: draw screen overlay for current game state (0x41F772). */
static int sPb_0AA012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0AA012 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (mode != 1u && state == 8u) {                /* 0x0AA016..0x0AA028 */
        /* 0x0AA02A..0x0AA03C (no capture reaches it yet, not counted) */
        return -1;
    }

    if (state == 0x0Cu) {                           /* 0x0AA064..0x0AA06C */
        uint16_t d1w = 0x0018u;                     /* 0x0AA910 move.w #$18,d1 */
        uint16_t d2w = 0x0050u;                     /* 0x0AA914 move.w #$50,d2 */
        uint16_t d3w = 0x012Eu;                     /* 0x0AA918 move.w #$12e,d3 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        push_word(m, r, 0u);                        /* 0x0AA91C move.w #$0,-(a7) */
        push_word(m, r, d3w);                       /* 0x0AA920 move.w d3,-(a7) */
        push_word(m, r, d2w);                       /* 0x0AA922 move.w d2,-(a7) */
        push_word(m, r, d1w);                       /* 0x0AA924 move.w d1,-(a7) */
        push_word(m, r, 0u);                        /* 0x0AA926 move.w #$0,-(a7) */
        push_long(m, r, 0x000150DAu);               /* 0x0AA92A move.l #$150da,-(a7) */
        push_long(m, r, 0x000AA936u);               /* 0x0AA930 jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                             /* 0x0AA936 lea.l $e(a7),a7 */
    } else {
        /* 0x0AA040..0x0AA09C (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AA010 rts */
    return 0;
}

int Pb_0A19D6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t timer = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);
    int rc;

    wr16(m, 0x0041F7DAu, timer);                    /* 0x0A19D6 addi.w #$1,$41f7da.l */
    if (timer == 0x00F0u) {                         /* 0x0A19DE..0x0A19E6 */
        /* 0x0A1A42..0x0A1A56 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (timer == 0x00F1u) {                         /* 0x0A19E8..0x0A19F0 */
        /* 0x0A1A58..0x0A1A5E (no capture reaches it yet, not counted) */
        return -1;
    }
    if (timer >= 0x01E0u) {                         /* 0x0A19F2..0x0A19FA */
        /* 0x0A19FC..0x0A1A32 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x000A1A40u);                   /* 0x0A1A3A jsr $aa012.l */
    rc = sPb_0AA012(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x0A1A40 rts */
    return 0;
}

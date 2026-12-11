/* ROM 0x0B5814: take the command byte at (A0), mask to 7 bits, look it up in
 * the pending-byte table at A5+0x70A2; if the slot is set, clear it and queue
 * two sprite-list commands (0x486 + slot byte, then 0x382 + slot byte) through
 * 0x0B55EA which expands them into the video window at A1+D1.w. */
#include "gl_auto.h"

/* 0x0B55EA: expand the sprite list just built at A5+0x7122 into the video
 * register window at A1+D1.w, one byte per entry, walking D1 modulo 0x400. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x7122u;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;

    r->d[0] = 0u;                                   /* 0x0B55EE moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2); /* 0x0B55F0 move.b (a2)+,d0 */
    a2 += 1u;
    /* 0x0B55F2 move.b d0,(a1,d1.w) */
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)r->d[0]);
    /* 0x0B55F6 subq.w #$1,d0 */
    d0w = (uint16_t)((r->d[0] & 0xFFu) - 1u);
    for (;;) {
        /* 0x0B55FE addq.w #$1,d1 ; 0x0B5600 andi.w #$3ff,d1 */
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;
        /* 0x0B5604 dbra d0,$b55fa */
        if (d0w == 0u) {
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2));
        a2 += 1u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[2] = a2;
    /* 0x0B5608 rts */
    r->a[7] += 4u;
}

int Gl_0B5814(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, a2;
    uint8_t slot;

    r->d[0] = 0u;                                    /* 0x0B5814 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);  /* 0x0B5816 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0x7Fu)); /* 0x0B5818 andi.b #$7f,d0 */
    d0 = r->d[0];

    a2 = a5 + 0x70A2u;                               /* 0x0B581C lea.l $70a2(a5),a2 */
    r->a[2] = a2;
    /* 0x0B5820 move.b (a2,d0.w),d2 (byte into D2's low byte only) */
    slot = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | slot;
    if (slot == 0u) {                                /* 0x0B5824 beq.b $b584a */
        r->a[7] = sp + 4u;                           /* 0x0B584A rts */
        return 0;
    }
    /* 0x0B5826 clr.b (a2,d0.w) */
    wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, 0u);

    a2 = a5 + 0x7122u;                               /* 0x0B582A lea.l $7122(a5),a2 */
    wr16(m, a2, 0x0486u);                            /* 0x0B582E move.w #$486,(a2)+ */
    a2 += 2u;
    wr8(m, a2, slot);                                /* 0x0B5832 move.b d2,(a2)+ */
    a2 += 1u;
    wr8(m, a2, 0u);                                  /* 0x0B5834 move.b #$0,(a2)+ */
    a2 += 1u;
    r->a[2] = a2;

    push_long(m, r, 0x0B583Cu);                      /* 0x0B5838 bsr.w $b55ea */
    s0B55EA(m, r);

    a2 = a5 + 0x7122u;                               /* 0x0B583C lea.l $7122(a5),a2 */
    wr16(m, a2, 0x0382u);                            /* 0x0B5840 move.w #$382,(a2)+ */
    a2 += 2u;
    wr8(m, a2, slot);                                /* 0x0B5844 move.b d2,(a2)+ */
    a2 += 1u;
    r->a[2] = a2;

    push_long(m, r, 0x0B584Au);                      /* 0x0B5846 bsr.w $b55ea */
    s0B55EA(m, r);

    r->a[7] = sp + 4u;                               /* 0x0B584A rts */
    return 0;
}

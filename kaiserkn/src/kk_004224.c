/* ROM 0x004224: task segment; pre-fight/title-screen wait task (0x004224 entry, 0x00425C input-wait loop, 0x0042A0 post-wait setup). */
#include "kk_auto.h"

int Kk_004224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    switch (r->pc) {
    case 0x004224u:
        goto L_004224;
    case 0x00425Cu:
        goto L_00425C;
    case 0x0042A0u:
        goto L_0042A0;
    default:
        return -1;
    }

L_004224:
    /* 0x004224..0x004258 (no capture reaches it yet, not counted) */
    return -1;

L_004254:
    push_word(m, r, 1u);                                           /* 0x004254 move.w #$1,-(a7) */
    push_long(m, r, 0x0000425Cu);                                  /* 0x004258 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00425C:
    r->a[7] += 2u;                                                 /* 0x00425C addq.l #$2,a7 */
    d0w = 0u;                                                      /* 0x00425E moveq #$0,d0 */
    r->d[0] = 0u;
    if (rd16(m, 0x1FFFFEu) == 2u) {                                /* 0x004260..0x004268 cmpi.w #$2,$1ffffe.l ; bne.b $427a */
        /* 0x00426A..0x004276 (no capture reaches it yet, not counted) */
        d0w |= rd16(m, a5 - 0x1E68u);                              /* 0x00426A or.w -$1e68(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E66u);                              /* 0x00426E or.w -$1e66(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E64u);                              /* 0x004272 or.w -$1e64(a5),d0 */
        d0w |= rd16(m, a5 - 0x1E62u);                              /* 0x004276 or.w -$1e62(a5),d0 */
    }
    d0w |= rd16(m, a5 - 0x1E8Cu);                                  /* 0x00427A or.w -$1e8c(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E8Au);                                  /* 0x00427E or.w -$1e8a(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E88u);                                  /* 0x004282 or.w -$1e88(a5),d0 */
    d0w |= rd16(m, a5 - 0x1E86u);                                  /* 0x004286 or.w -$1e86(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x00428A beq.b $4254 */
        goto L_004254;
    }

    /* 0x00428C..0x00429C (no capture reaches it yet, not counted) */
    return -1;

L_0042A0:
    /* 0x0042A0..0x004344 (no capture reaches it yet, not counted) */
    return -1;
}

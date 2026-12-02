/* ROM 0x00E9EE: hurry-up / Baron Von Blubba countdown timer (A5+0x1B4) and
 * per-player post-countdown timer (A5+0x1B8+4*p) when paused/inactive flags
 * are clear; triggers Line-A syscall 0xA015 when A5+0x1B4 reaches zero. */
#include "bb_auto.h"

int Bb_00E9EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t t;

    if (rd8(m, a5 + 0x6CE6u) != 0u ||          /* 0x00E9EE */
        rd8(m, a5 + 0x6CE4u) != 0u ||          /* 0x00E9F4 */
        rd8(m, a5 + 0x01F7u) != 0u ||          /* 0x00E9FA */
        rd8(m, a5 + 0x01F6u) != 0u) {          /* 0x00EA00 */
        r->a[7] += 4u;                         /* 0x00EA36 rts */
        return 0;
    }

    if (rd16(m, a5 + 0x01B4u) == 0u ||         /* 0x00EA06 */
        rd16(m, a5 + 0x00F6u) == 0x0015u) {    /* 0x00EA0E */
        /* 0x00EB6E (no capture reaches it yet, not counted) */
        uint32_t d6 = 0u;
        uint16_t d7 = 1u;

        for (;;) {
            if (rd8(m, a5 - 0x3280u + d6) == 2u &&     /* 0x00EB72 cmpi.b #2,$cd80(a5,d6.w) */
                rd16(m, a5 + 0x01B8u + d6 * 4u) != 0u && /* 0x00EB7C */
                rd8(m, a5 + 0x01F9u) == 0u) {          /* 0x00EB84 */
                uint16_t pt = (uint16_t)(rd16(m, a5 + 0x01B8u + d6 * 4u) - 1u);
                wr16(m, a5 + 0x01B8u + d6 * 4u, pt);   /* 0x00EB8A */
                if (pt == 0u)
                    return -1;                         /* 0x00EB92 jsr 0x0C9832 (untranslated) */
            }
            d6++;                                      /* 0x00EB98 */
            if (d7-- == 0u)                            /* 0x00EB9A dbra d7 */
                break;
        }
        r->d[6] = d6;
        r->d[7] = 0x0000FFFFu;
        r->a[7] += 4u;                                 /* 0x00EB9E rts */
        return 0;
    }

    if (rd8(m, a5 + 0x01F9u) != 0u ||          /* 0x00EA18 */
        (rd8(m, a5 - 0x3280u) & 0x01u) != 0u || /* 0x00EA1E */
        (rd8(m, a5 - 0x327Fu) & 0x01u) != 0u) { /* 0x00EA26 */
        r->a[7] += 4u;                         /* 0x00EA36 rts */
        return 0;
    }

    t = (uint16_t)(rd16(m, a5 + 0x01B4u) - 1u); /* 0x00EA30 subq.w #1,$1b4(a5) */
    wr16(m, a5 + 0x01B4u, t);
    if (t != 0u) {                             /* 0x00EA34 beq $ea38 */
        r->a[7] += 4u;                         /* 0x00EA36 rts */
        return 0;
    }

    /* 0x00EA38 (no capture reaches it yet, not counted; uses Line-A 0xA015) */
    return -1;
}

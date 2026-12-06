/* ROM 0x00EAF8: task body resumed after a Line-A 0xA010 yield: update the HUD
 * via 0x00EBA0, refresh the object's tile A6+4 from the table at 0x00EBAA
 * (index = bit 29 of the word at A5-0x8000) and raise it 4 px per frame.  While
 * the object is still below y = -0x40 (signed) it yields again through 0xA010;
 * once it is off the top it clears the object's visible bit, starts sound
 * 0x1E6 (unless demo/versus), bumps the effect counters A5+0x2286/+0x2284, sets
 * the mode byte A5+0x6A63, bumps the running counter A5+0x6A81 via 0x005FC6,
 * runs 0x01B8E2 (enemy sprite-tile refresh) and yields with Line-A 0xA017.
 * fixed: 0x01B8E2 movem order (d1 at the lower address); the frame was written in the wrong register order.
 */
#include "bb_auto.h"

#define BF29(m, a5) ((uint16_t)(((rd32(m, (a5) - 0x8000u) >> 2) & 1u)))

/* ROM 0x01B8E2: for each of the 16 enemy slots at A5-0x3EB8 that is active
 * (byte 0 bit 7) but not marked hidden (byte 3 bit 7), and whose hit counter
 * +0x3E is 0 with state +0x58 still before 2, set "flashing" bit 4 of +1 and
 * the sprite bank byte +0xE = 0x98. */
static void h_01B8E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d1 = r->d[1], sv_a6 = r->a[6];
    uint32_t a6 = r->a[5] - 0x3EB8u;                   /* 0x01B8E6 lea */
    uint16_t d1 = 0x000Fu;                             /* 0x01B8EA */

    r->a[7] = sp - 8u;                                 /* 0x01B8E2 movem.l d1/a6,-(a7) */
    wr32(m, r->a[7], sv_d1);
    wr32(m, r->a[7] + 4u, sv_a6);
    do {
        if ((rd8(m, a6) & 0x80u) != 0u &&             /* 0x01B8EE btst #7,(a6) */
            (rd8(m, a6 + 3u) & 0x80u) == 0u &&        /* 0x01B8F4 btst #7,$3(a6) */
            (rd16(m, a6 + 0x3Eu) != 0u ||             /* 0x01B8FC cmpi.w #0,$3e */
             ((uint16_t)(rd16(m, a6 + 0x58u) - 2u) & 0x8000u) != 0u)) { /* 0x01B904 bpl */
            wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x10u)); /* 0x01B90C bset #4 */
            wr8(m, a6 + 0x0Eu, 0x98u);                /* 0x01B912 */
        }
        a6 += 0x80u;                                   /* 0x01B918 adda.w #$80 */
    } while (--d1 != 0xFFFFu);                         /* 0x01B91C dbra */
    r->d[1] = (sv_d1 & 0xFFFF0000u) | d1;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                                 /* 0x01B924 rts */
}

int Bb_00EAF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0;

    r->a[7] += 2u;                                    /* 0x00EAF8 addq.l #2,a7 */
    push_long(m, r, 0x0000EAFEu);                     /* 0x00EAFA bsr.w 0x00EBA0 */
    if (Bb_00EBA0(m, r) < 0)
        return -1;
    d0 = BF29(m, a5);                                 /* 0x00EAFE bfextu -$8000(a5){29:1},d0 */
    r->d[0] = d0;
    wr16(m, a6 + 4u, rd16(m, 0x0000EBAAu + (uint32_t)d0 * 2u)); /* 0x00EB04 */
    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - 4u);        /* 0x00EB0C-0x00EB10 */
    wr16(m, a6 + 0x0Au, d0);                          /* 0x00EB12 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (((uint16_t)(d0 - 0xFFC0u) & 0x8000u) == 0u) { /* 0x00EB16 cmpi.w #$ffc0 ; 0x00EB1A bpl */
        /* 0x00EAF0: still below the top, yield via Line-A 0xA010 (no capture
         * reaches it yet, not counted: the loop needs one frame per pass) */
        return -1;
    }
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u));       /* 0x00EB1C bclr.b #7,(a6) */
    if (rd8(m, a5 + 0x021Cu) == 0u ||                 /* 0x00EB20-0x00EB2C */
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 + 0x20C8u, rd16(m, a5 + 0x01E6u)); /* 0x00EB2E */
        push_long(m, r, 0x0000EB3Au);                 /* 0x00EB34 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    wr16(m, a5 + 0x2286u, 4u);                        /* 0x00EB3A */
    wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x01EAu));     /* 0x00EB40 */
    wr8(m, a5 + 0x6A63u, 1u);                         /* 0x00EB46 */
    push_long(m, r, a5 + 0x6A81u);                    /* 0x00EB4C pea.l $6a81(a5) */
    push_long(m, r, 0x0000EB56u);                     /* 0x00EB50 jsr $5fc6.l */
    if (Bb_005FC6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x00EB56 adda.w #$4,a7 */
    push_long(m, r, 0x0000EB60u);                     /* 0x00EB5A jsr $1b8e2.l */
    h_01B8E2(m, r);
    push_word(m, r, 5u);                              /* 0x00EB60 move.w #5,-(a7) */
    /* 0x00EB64 dc.w $a017: Line-A delay; the capture stops here. */
    return 0;
}

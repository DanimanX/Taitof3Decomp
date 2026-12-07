/* ROM 0x0C3D28: per-frame tick of the short-lived effect object at A4. Bail out
 * (D0 = 0) unless the object is live (word A4+0x80 non-zero) and the single-bit
 * flag 12 bits into the word at [A4+0x9C]+0x20 is set; otherwise refresh its
 * animation through Ea_0BFA46 (pointer at A4+0x9C, 5, word A4+0x6A with bit 0
 * toggled), draw it via Ea_14FD1A(obj, 0, d2, d1, d0) with d0/d1 = the two
 * words of the long at A4+0x9C plus the deltas at A4+0xA0/0xA4, then count the
 * A4+0xB4 timer down and clear the A4+0xB4/0xB2 pair when it reaches zero
 * (D0 = -1 on this path). */
#include "ea_auto.h"

int Ea_0C3D28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t n;
    int run;

    /* 0x0C3D28 tst.w $80(a4) ; 0x0C3D2C beq.w 0x0C3D8C */
    run = 0;
    if (rd16(m, a4 + 0x0080u) != 0) {
        /* 0x0C3D30 bftst ([$9c,a4],$20){12:1} ; 0x0C3D3A beq.w 0x0C3D8C
         *   full ext word 0x0162: index suppressed, bd = $9c (word),
         *   pre-indexed memory indirect with od = $20 -> EA = [A4+$9c]+$20.
         *   Bit offset 12 (byte +1), width 1 -> mask 0x08 of that byte. */
        uint32_t p = rd32(m, a4 + 0x009Cu) + 0x20u;
        run = (rd8(m, p + 0x0001u) & 0x08u) != 0;
    }

    if (run) {

        /* 0x0C3D3E move.w $6a(a4),d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x006Au);

        /* 0x0C3D42 move.w d2,-(a7) ; 0x0C3D44 move.w #$5,-(a7)
         * 0x0C3D48 move.l $9c(a4),-(a7) ; 0x0C3D4C jsr 0x0BFA46 */
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, 0x0005u);
        push_long(m, r, rd32(m, a4 + 0x009Cu));
        push_long(m, r, 0x000C3D52u);
        Ea_0BFA46(m, r);

        /* 0x0C3D52 move.w (a7)+,d0 ; 0x0C3D54 move.w (a7)+,d1
         * 0x0C3D56 addq.w #$4,a7 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->a[7] += 4u;

        /* 0x0C3D58 eori.w #$1,d2 (low word only; bit 0 lives in the low word) */
        r->d[2] ^= 1u;

        a4 = r->a[4];

        /* 0x0C3D5C add.w $a0(a4),d0 ; 0x0C3D60 add.w $a4(a4),d1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)(r->d[0] + rd16(m, a4 + 0x00A0u));
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)(r->d[1] + rd16(m, a4 + 0x00A4u));

        /* 0x0C3D64 move.l a4,-(a7) ; 0x0C3D66 move.w #$0,-(a7)
         * 0x0C3D6A move.w d2,-(a7) ; 0x0C3D6C move.w d1,-(a7)
         * 0x0C3D6E move.w d0,-(a7) ; 0x0C3D70 jsr 0x14FD1A */
        push_long(m, r, a4);
        push_word(m, r, 0x0000u);
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x000C3D76u);
        if (Ea_14FD1A(m, r) != 0) return -1;

        /* 0x0C3D76 lea.l $c(a7),a7 */
        r->a[7] += 12u;

        a4 = r->a[4];

        /* 0x0C3D7A subq.w #$1,$b4(a4) ; 0x0C3D7E bgt.b 0x0C3D88 */
        n = (uint16_t)(rd16(m, a4 + 0x00B4u) - 1u);
        wr16(m, a4 + 0x00B4u, n);
        if ((int16_t)n <= 0) {
            wr16(m, a4 + 0x00B4u, 0u);              /* 0x0C3D80 clr.w $b4(a4) */
            wr16(m, a4 + 0x00B2u, 0u);              /* 0x0C3D84 clr.w $b2(a4) */
        }

        /* 0x0C3D88 moveq #$ff,d0 ; 0x0C3D8A rts */
        r->d[0] = 0xFFFFFFFFu;
    } else {
        /* 0x0C3D8C moveq #$0,d0 ; 0x0C3D8E rts */
        r->d[0] = 0u;
    }

    r->a[7] += 4u;                                  /* the rts pops the caller's PC */
    return 0;
}

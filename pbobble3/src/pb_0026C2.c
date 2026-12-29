/* ROM 0x0026C2: process one coin chute (A0=debounce state, A2=coin-per-credit
 * table, A4=partial coin counter, D1=switch bits, D2=bit index, D3=edge bits):
 * debounce switch, ring buffer coin event (0x002374), and award credits. */
#include "pb_auto.h"

/* ROM 0x002488: append byte arg (SP+4) to 128-byte ring buffer at A5-0x24B0. */
static void helper_002488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 - 0x24B0u;
    uint16_t d0 = rd16(m, a5 - 0x2430u);

    r->a[0] = a0;                               /* 0x002488 */
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0, rd8(m, sp + 4u)); /* 0x002490 */
    d0 = (uint16_t)(d0 + 1u);                   /* 0x002496 */
    if (d0 == 0x0080u) {                        /* 0x002498 */
        d0 = 0u;                                /* 0x00249E */
        r->d[0] = 0u;
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }
    if (d0 == rd16(m, a5 - 0x242Eu)) {          /* 0x0024A0 */
        r->d[0] = 0u;                           /* 0x0024A6 */
    } else {
        wr16(m, a5 - 0x2430u, d0);              /* 0x0024AA */
        r->d[0] = 1u;                           /* 0x0024AE */
    }
    r->a[7] = sp + 4u;                          /* 0x0024B0 rts */
}

/* ROM 0x002374: send 0xE4, 0xFF coin-chute event bytes to ring buffer 0x002488. */
static void helper_002374(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u; wr8(m, r->a[7], 0xE4u);      /* 0x002374 move.b #$e4,-(a7) */
    push_long(m, r, 0x0000237Cu);               /* 0x002378 bsr.w $2488 */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x00237C addq.l #2,a7 */

    r->a[7] -= 2u; wr8(m, r->a[7], 0xFFu);      /* 0x00237E move.b #$ff,-(a7) */
    push_long(m, r, 0x00002386u);               /* 0x002382 bsr.w $2488 */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x002386 addq.l #2,a7 */
    r->a[7] += 4u;                              /* 0x002388 rts */
}

/* ROM 0x0026FE: debounce coin switch bit D2 of D1 at (A0). */
static int helper_0026FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t bit = r->d[2] & 31u;

    if (((r->d[1] >> bit) & 1u) != 0u && rd8(m, a5 - 0x0697u) != 0u) { /* 0x0026FE..0x002706 */
        uint8_t cnt = (uint8_t)(rd8(m, a0) + 1u); /* 0x002708 */
        wr8(m, a0, cnt);
        if (cnt > 0x1Du) {                      /* 0x00270A..0x00270E */
            return -1;                          /* 0x2738 coin error halt (no capture reaches it yet, not counted) */
        }
    } else {
        wr8(m, a0, 0u);                         /* 0x002712 clr.b (a0) */
    }
    r->a[7] += 4u;                              /* 0x002710 / 0x002714 rts */
    return 0;
}

int Pb_0026C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t bit = r->d[2] & 31u;

    push_long(m, r, 0x000026C6u);               /* 0x0026C2 bsr.w $26fe */
    if (helper_0026FE(m, r) < 0) {
        return -1;
    }
    if (((r->d[3] >> bit) & 1u) != 0u) {        /* 0x0026C6 btst.l d2,d3; beq $26fc */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u)); /* 0x0026CA addq.b #1,1(a0) */
        push_long(m, r, 0x000026D4u);           /* 0x0026CE jsr $2374.l */
        helper_002374(m, r);
        uint16_t cnt = (uint16_t)(rd16(m, a4) + 1u); /* 0x0026D4 addq.w #1,(a4) */
        wr16(m, a4, cnt);
        uint16_t req = rd16(m, a2);             /* 0x0026D6 move.w (a2),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | req;
        if (req == cnt) {                       /* 0x0026D8 cmp.w (a4),d0; bne $26fc */
            wr16(m, a4, 0u);                    /* 0x0026DC clr.w (a4) */
            wr8(m, a5 - 0x2401u, 1u);           /* 0x0026DE move.b #1,-$2401(a5) */
            wr8(m, a5 - 0x2402u, (uint8_t)(rd8(m, a5 - 0x2402u) + 1u)); /* 0x0026E4 */
            uint16_t cr = (uint16_t)(rd16(m, a5 - 0x2420u) + rd16(m, a2 + 2u)); /* 0x0026E8..0x0026EC */
            if ((int16_t)cr > 9) {              /* 0x0026F0 cmpi.w #9,d0; ble $26f8 */
                r->d[0] = 9u;                   /* 0x0026F6 moveq #9,d0 */
                cr = 9u;
            } else {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | cr;
            }
            wr16(m, a5 - 0x2420u, cr);          /* 0x0026F8 move.w d0,-$2420(a5) */
        }
    }
    r->a[7] += 4u;                              /* 0x0026FC rts */
    return 0;
}
